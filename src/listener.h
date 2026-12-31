#ifndef NOD_LISTENER_H
#define NOD_LISTENER_H

/*
 * Local controller listener for development and protocol testing.
 * It binds only to IPv4 loopback (127.0.0.1), never to a public interface.
 */

int nod_tcp_listen_loopback(const char *service, int backlog);
int nod_tcp_accept_one(int listen_fd);

#endif
