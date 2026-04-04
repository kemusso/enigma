#include "network.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int	net_init_sender(void)
{
	int	sockfd;

	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0)
		return (-1);
	return (sockfd);
}

static int	net_join_multicast(int sockfd)
{
	struct ip_mreq	mreq;

	mreq.imr_multiaddr.s_addr = inet_addr(MULTICAST_ADDR);
	mreq.imr_interface.s_addr = htonl(INADDR_ANY);
	if (setsockopt(sockfd, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq,
			sizeof(mreq)) < 0)
		return (-1);
	return (0);
}

int	net_init_receiver(void)
{
	int					sockfd;
	int					reuse;
	struct sockaddr_in	addr;

	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0)
		return (-1);
	reuse = 1;
	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
	{
		close(sockfd);
		return (-1);
	}
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(UDP_PORT);
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
	{
		close(sockfd);
		return (-1);
	}
	if (net_join_multicast(sockfd) < 0)
	{
		close(sockfd);
		return (-1);
	}
	return (sockfd);
}

int	net_send(int sockfd, const char *user, const char *msg)
{
	char				buf[MAX_MSG_LEN + MAX_USERNAME_LEN + 2];
	int					len;
	struct sockaddr_in	dest;
	ssize_t				sent;

	len = snprintf(buf, sizeof(buf), "%s%c%s", user, MSG_SEPARATOR, msg);
	memset(&dest, 0, sizeof(dest));
	dest.sin_family = AF_INET;
	dest.sin_port = htons(UDP_PORT);
	dest.sin_addr.s_addr = inet_addr(MULTICAST_ADDR);
	sent = sendto(sockfd, buf, len, 0, (struct sockaddr *)&dest, sizeof(dest));
	if (sent < 0)
		return (-1);
	return ((int)sent);
}

int	net_receive(int sockfd, t_net_msg *msg)
{
	char				buf[MAX_MSG_LEN + MAX_USERNAME_LEN + 2];
	struct sockaddr_in	src;
	socklen_t			srclen;
	ssize_t				n;
	char				*sep;

	srclen = sizeof(src);
	n = recvfrom(sockfd, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&src,
			&srclen);
	if (n < 0)
		return (-1);
	buf[n] = '\0';
	sep = strchr(buf, MSG_SEPARATOR);
	if (!sep)
	{
		strncpy(msg->username, "???", MAX_USERNAME_LEN - 1);
		strncpy(msg->message, buf, MAX_MSG_LEN - 1);
		return ((int)n);
	}
	*sep = '\0';
	strncpy(msg->username, buf, MAX_USERNAME_LEN - 1);
	strncpy(msg->message, sep + 1, MAX_MSG_LEN - 1);
	return ((int)n);
}
