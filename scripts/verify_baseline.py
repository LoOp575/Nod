#!/usr/bin/env python3
"""Read-only verifier for the Nod source baseline stored in Git objects."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path, PurePosixPath


ROOT = Path(__file__).resolve().parents[1]
MANIFEST_PATH = ROOT / "archive" / "MANIFEST.json"
BASELINE_PATH = ROOT / "archive" / "BASELINE.json"
SUMS_PATH = ROOT / "archive" / "SHA256SUMS"
HEX_40 = re.compile(r"^[0-9a-f]{40}$")
HEX_64 = re.compile(r"^[0-9a-f]{64}$")


class VerificationError(Exception):
    """Raised when an integrity invariant fails."""


def run_git(*args: str) -> str:
    result = subprocess.run(
        ["git", *args],
        cwd=ROOT,
        check=False,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    if result.returncode != 0:
        detail = result.stderr.strip() or result.stdout.strip()
        raise VerificationError(f"git {' '.join(args)} failed: {detail}")
    return result.stdout.strip()


def read_git_blob(commit: str, path: str) -> bytes:
    result = subprocess.run(
        ["git", "cat-file", "blob", f"{commit}:{path}"],
        cwd=ROOT,
        check=False,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    if result.returncode != 0:
        detail = result.stderr.decode("utf-8", errors="replace").strip()
        raise VerificationError(f"cannot read baseline blob {path}: {detail}")
    return result.stdout


def load_json(path: Path) -> dict:
    try:
        with path.open("r", encoding="utf-8") as handle:
            value = json.load(handle)
    except (OSError, json.JSONDecodeError) as exc:
        raise VerificationError(f"cannot read {path.relative_to(ROOT)}: {exc}") from exc
    if not isinstance(value, dict):
        raise VerificationError(f"{path.relative_to(ROOT)} must contain a JSON object")
    return value


def validate_manifest_path(raw_path: object) -> str:
    if not isinstance(raw_path, str) or not raw_path:
        raise VerificationError("manifest contains an empty or non-string path")
    posix_path = PurePosixPath(raw_path)
    if posix_path.is_absolute() or ".." in posix_path.parts or "." in posix_path.parts:
        raise VerificationError(f"unsafe manifest path: {raw_path!r}")
    if "\\" in raw_path or "\\x00" in raw_path:
        raise VerificationError(f"non-portable manifest path: {raw_path!r}")
    if posix_path.as_posix() != raw_path:
        raise VerificationError(f"manifest path is not normalized: {raw_path!r}")
    return raw_path


def verify() -> int:
    manifest = load_json(MANIFEST_PATH)
    baseline = load_json(BASELINE_PATH)

    if manifest.get("schema_version") != 1:
        raise VerificationError("unsupported manifest schema_version")
    if manifest.get("hash_algorithm") != "SHA-256":
        raise VerificationError("manifest hash_algorithm must be SHA-256")

    baseline_info = manifest.get("baseline")
    if not isinstance(baseline_info, dict):
        raise VerificationError("manifest.baseline must be an object")

    commit = baseline_info.get("commit")
    if not isinstance(commit, str) or not HEX_40.fullmatch(commit):
        raise VerificationError("baseline commit must be a 40-character lowercase Git SHA")

    if baseline.get("repository") != manifest.get("repository"):
        raise VerificationError("repository identity differs between baseline and manifest")
    if baseline.get("baseline_commit") != commit:
        raise VerificationError("baseline commit differs between BASELINE.json and MANIFEST.json")
    if baseline.get("baseline_branch") != baseline_info.get("branch"):
        raise VerificationError("baseline branch differs between BASELINE.json and MANIFEST.json")

    files = manifest.get("files")
    if not isinstance(files, list) or not files:
        raise VerificationError("manifest.files must be a non-empty array")
    if manifest.get("file_count") != len(files):
        raise VerificationError("manifest.file_count does not match manifest.files")

    run_git("cat-file", "-e", f"{commit}^{{commit}}")
    run_git("merge-base", "--is-ancestor", commit, "HEAD")

    seen = set()
    paths = []
    expected_sums = []

    # The manifest must cover the complete baseline tree, not merely a
    # self-selected subset of files. This prevents omitted files from passing.
    baseline_tree_paths = run_git(
        "ls-tree", "-r", "--name-only", commit
    ).splitlines()
    if baseline_tree_paths != sorted(baseline_tree_paths):
        raise VerificationError("baseline Git tree listing is not sorted")
    for entry in files:
        if not isinstance(entry, dict):
            raise VerificationError("each manifest file entry must be an object")
        rel = validate_manifest_path(entry.get("path"))
        if rel in seen:
            raise VerificationError(f"duplicate manifest path: {rel}")
        seen.add(rel)
        paths.append(rel)

        expected_size = entry.get("size")
        expected_sha = entry.get("sha256")
        expected_blob = entry.get("git_blob_sha")
        expected_mode = entry.get("mode")
        if not isinstance(expected_size, int) or expected_size < 0:
            raise VerificationError(f"invalid size for {rel}")
        if not isinstance(expected_sha, str) or not HEX_64.fullmatch(expected_sha):
            raise VerificationError(f"invalid SHA-256 for {rel}")
        if not isinstance(expected_blob, str) or not HEX_40.fullmatch(expected_blob):
            raise VerificationError(f"invalid Git blob SHA for {rel}")
        if expected_mode not in ("100644", "100755"):
            raise VerificationError(f"unsupported Git file mode for {rel}")

        baseline_data = read_git_blob(commit, rel)
        if len(baseline_data) != expected_size:
            raise VerificationError(
                f"baseline blob size mismatch for {rel}: "
                f"expected {expected_size}, got {len(baseline_data)}"
            )
        actual_sha = hashlib.sha256(baseline_data).hexdigest()
        if actual_sha != expected_sha:
            raise VerificationError(
                f"baseline blob SHA-256 mismatch for {rel}: "
                f"expected {expected_sha}, got {actual_sha}"
            )

        tree_entry = run_git("ls-tree", commit, "--", rel)
        fields = tree_entry.split(None, 3)
        if len(fields) != 4:
            raise VerificationError(f"baseline tree entry missing or malformed: {rel}")
        mode, object_type, baseline_blob, baseline_path = fields
        if (object_type != "blob" or baseline_blob != expected_blob
                or mode != expected_mode or baseline_path != rel):
            raise VerificationError(f"baseline Git object or mode mismatch for {rel}")

        expected_sums.append(f"{expected_sha}  {rel}")

    if paths != sorted(paths):
        raise VerificationError("manifest paths must be sorted for deterministic output")
    if paths != baseline_tree_paths:
        missing = sorted(set(baseline_tree_paths) - set(paths))
        extra = sorted(set(paths) - set(baseline_tree_paths))
        raise VerificationError(
            "manifest does not cover the exact baseline tree "
            f"(missing={missing}, extra={extra})"
        )
    try:
        actual_sums = SUMS_PATH.read_text(encoding="utf-8").splitlines()
    except OSError as exc:
        raise VerificationError(f"cannot read archive/SHA256SUMS: {exc}") from exc
    if actual_sums != expected_sums:
        raise VerificationError("archive/SHA256SUMS does not exactly match MANIFEST.json")

    if baseline_info.get("branch") != "archive":
        raise VerificationError("baseline branch must be named archive")

    print(f"PASS: {len(files)} baseline Git blobs verified")
    print("PASS: SHA-256 digests and byte sizes match baseline objects")
    print(f"PASS: Git blob IDs and file modes match baseline {commit}")
    print("PASS: baseline commit is an ancestor of current HEAD")
    print("PASS: SHA256SUMS matches manifest")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--require-archive-ref",
        action="store_true",
        help="require refs/remotes/origin/archive to point at the pinned baseline commit",
    )
    args = parser.parse_args()

    try:
        result = verify()
        if args.require_archive_ref:
            commit = load_json(MANIFEST_PATH)["baseline"]["commit"]
            ref = run_git("rev-parse", "--verify", "refs/remotes/origin/archive")
            if ref != commit:
                raise VerificationError(
                    f"origin/archive points to {ref}, expected immutable baseline {commit}"
                )
            print("PASS: origin/archive points to the pinned baseline")
        return result
    except VerificationError as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
