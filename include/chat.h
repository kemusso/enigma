#ifndef CHAT_H
# define CHAT_H

# include <pthread.h>
# include "enigma.h"
# include "network.h"

typedef struct s_app
{
	char			username[MAX_USERNAME_LEN];
	t_enigma_conf	conf;
	int				send_fd;
	int				recv_fd;
	pthread_t		tid;
}	t_app;

typedef struct s_recv_args
{
	int				recv_fd;
	t_enigma_conf	conf;
	char			my_username[MAX_USERNAME_LEN];
}	t_recv_args;

extern volatile int	g_running;

int		parse_rotors(const char *str, int ids[3]);
int		parse_args(int argc, char *argv[], t_app *app);
void	print_usage(const char *prog);
void	print_settings(t_app *app);
void	*recv_thread(void *arg);

#endif
