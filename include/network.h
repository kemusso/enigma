#ifndef NETWORK_H
# define NETWORK_H

# include "common.h"

typedef struct s_net_msg
{
	char	username[MAX_USERNAME_LEN];
	char	message[MAX_MSG_LEN];
}	t_net_msg;

int		net_init_sender(void);
int		net_init_receiver(void);
int		net_send(int sockfd, const char *user, const char *msg);
int		net_receive(int sockfd, t_net_msg *msg);

#endif
