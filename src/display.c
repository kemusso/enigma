#include "chat.h"
#include <stdio.h>
#include <string.h>

void	print_usage(const char *prog)
{
	printf("Usage: %s [options]\n", prog);
	printf("  -u NAME    Username (required)\n");
	printf("  -r \"I II III\"  Rotor IDs (1-5)\n");
	printf("  -s POS     Positions (3 chars, default: AAA)\n");
	printf("  -g RING    Ring settings (3 chars, default: AAA)\n");
	printf("  -p PAIRS   Plugboard pairs (e.g. \"AB CD\")\n");
	printf("  -h         Show this help\n");
}

void	print_settings(t_app *app)
{
	char	*pp;

	pp = app->conf.plug_pairs;
	printf("=== Enigma Chat ===\n");
	printf("User: %s\n", app->username);
	printf("Rotors: %d %d %d\n", app->conf.rotor_ids[0], app->conf.rotor_ids[1],
		app->conf.rotor_ids[2]);
	printf("Positions: %s\n", app->conf.positions);
	printf("Ring: %s\n", app->conf.ring_settings);
	if (strlen(pp) > 0)
		printf("Plugboard: %s\n", pp);
	else
		printf("Plugboard: (none)\n");
	printf("Port: %d\n", UDP_PORT);
	printf("===================\n");
	printf("Type a message and press Enter. Ctrl+C to quit.\n\n");
}
