#include "chat.h"
#include <stdio.h>
#include <string.h>
#include <sys/select.h>

static int	wait_for_data(int fd)
{
	fd_set			fds;
	struct timeval	tv;

	FD_ZERO(&fds);
	FD_SET(fd, &fds);
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	return (select(fd + 1, &fds, NULL, NULL, &tv));
}

void	*recv_thread(void *arg)
{
	t_recv_args	*ra;
	t_net_msg	msg;
	t_enigma	dec;
	char		plain[MAX_MSG_LEN];

	ra = (t_recv_args *)arg;
	while (g_running)
	{
		if (wait_for_data(ra->recv_fd) <= 0)
			continue ;
		if (net_receive(ra->recv_fd, &msg) < 0)
			continue ;
		if (strcmp(msg.username, ra->my_username) == 0)
			continue ;
		enigma_init(&dec, &ra->conf);
		enigma_process_string(&dec, msg.message, plain);
		printf("\r\033[K[%s] %s\n> ", msg.username, plain);
		fflush(stdout);
	}
	return (NULL);
}
