#include "chat.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int	parse_one_rotor(const char *tok)
{
	if (tok[0] >= '1' && tok[0] <= '5' && tok[1] == '\0')
		return (tok[0] - '0');
	if (strcmp(tok, "I") == 0)
		return (1);
	if (strcmp(tok, "II") == 0)
		return (2);
	if (strcmp(tok, "III") == 0)
		return (3);
	if (strcmp(tok, "IV") == 0)
		return (4);
	if (strcmp(tok, "V") == 0)
		return (5);
	return (-1);
}

int	parse_rotors(const char *str, int ids[3])
{
	char	buf[64];
	char	*tok;
	int		i;

	strncpy(buf, str, 63);
	buf[63] = '\0';
	tok = strtok(buf, " ");
	i = 0;
	while (i < 3 && tok)
	{
		ids[i] = parse_one_rotor(tok);
		if (ids[i] < 0)
			return (-1);
		tok = strtok(NULL, " ");
		i++;
	}
	return (0);
}

static int	handle_opt_pos(int opt, t_enigma_conf *conf)
{
	char	*dst;
	int		i;

	if (strlen(optarg) != 3)
		return (-1);
	if (opt == 's')
		dst = conf->positions;
	else
		dst = conf->ring_settings;
	i = 0;
	while (i < 3)
	{
		dst[i] = toupper(optarg[i]);
		i++;
	}
	return (0);
}

static int	handle_opt(int opt, t_app *app)
{
	if (opt == 'u')
		strncpy(app->username, optarg, MAX_USERNAME_LEN - 1);
	else if (opt == 'r')
		return (parse_rotors(optarg, app->conf.rotor_ids));
	else if (opt == 's' || opt == 'g')
		return (handle_opt_pos(opt, &app->conf));
	else if (opt == 'p')
		strncpy(app->conf.plug_pairs, optarg, 127);
	else
		return (-1);
	return (0);
}

int	parse_args(int argc, char *argv[], t_app *app)
{
	int	opt;

	opt = getopt(argc, argv, "u:r:s:g:p:h");
	while (opt != -1)
	{
		if (opt == 'h')
		{
			print_usage(argv[0]);
			return (-1);
		}
		if (handle_opt(opt, app) < 0)
		{
			print_usage(argv[0]);
			return (-1);
		}
		opt = getopt(argc, argv, "u:r:s:g:p:h");
	}
	if (app->username[0] == '\0')
	{
		fprintf(stderr, "Error: Username required (-u)\n");
		return (-1);
	}
	return (0);
}
