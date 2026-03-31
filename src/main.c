#include "chat.h"
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

volatile int	g_running = 1;

static void	handle_signal(int sig)
{
	(void)sig;
	g_running = 0;
}

static void	init_app(t_app *app)
{
	memset(app, 0, sizeof(*app));
	memcpy(app->conf.positions, "AAA", 4);
	memcpy(app->conf.ring_settings, "AAA", 4);
	app->conf.rotor_ids[0] = 1;
	app->conf.rotor_ids[1] = 2;
	app->conf.rotor_ids[2] = 3;
}

static void	send_loop(t_app *app)
{
	char		input[MAX_MSG_LEN];
	char		cipher[MAX_MSG_LEN];
	t_enigma	enc;
	size_t		len;

	while (g_running)
	{
		printf("> ");
		fflush(stdout);
		if (!fgets(input, sizeof(input), stdin))
			break ;
		len = strlen(input);
		if (len > 0 && input[len - 1] == '\n')
			input[len - 1] = '\0';
		if (input[0] == '\0')
			continue ;
		enigma_init(&enc, &app->conf);
		enigma_process_string(&enc, input, cipher);
		printf("\033[A\033[K[%s] %s -> %s\n", app->username, input, cipher);
		net_send(app->send_fd, app->username, cipher);
	}
}

int	main(int argc, char *argv[])
{
	t_app		app;
	t_recv_args	ra;

	init_app(&app);
	if (parse_args(argc, argv, &app) < 0)
		return (1);
	print_settings(&app);
	app.send_fd = net_init_sender();
	app.recv_fd = net_init_receiver();
	if (app.send_fd < 0 || app.recv_fd < 0)
		return (1);
	signal(SIGINT, handle_signal);
	ra.recv_fd = app.recv_fd;
	ra.conf = app.conf;
	memcpy(ra.my_username, app.username, MAX_USERNAME_LEN);
	if (pthread_create(&app.tid, NULL, recv_thread, &ra))
		return (1);
	send_loop(&app);
	g_running = 0;
	pthread_join(app.tid, NULL);
	close(app.send_fd);
	close(app.recv_fd);
	return (0);
}
