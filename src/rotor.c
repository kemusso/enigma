#include "enigma.h"
#include <stddef.h>

static const char	*g_rotor_wirings[] = {NULL, "EKMFLGDQVZNTOWYHXUSPAIBRCJ",
		"AJDKSIRUXBLHWTMCQGZNPYFVOE", "BDFHJLCPRTXVZNYEIWGAKMUSQO",
		"ESOVPZJAYQUIRHXLNFTGKDCMWB", "VZBRGITYUPSDNHLXAWMJQOFECK"};

static const int	g_rotor_notches[] = {0, 16, 4, 21, 9, 25};

static const char	*g_reflector_b = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

void	rotor_init(t_rotor *r, int rotor_id)
{
	const char	*wiring;
	int			i;

	wiring = g_rotor_wirings[rotor_id];
	i = 0;
	while (i < ALPHABET_SIZE)
	{
		r->wiring[i] = wiring[i] - 'A';
		r->wiring_inv[r->wiring[i]] = i;
		i++;
	}
	r->notch = g_rotor_notches[rotor_id];
	r->position = 0;
	r->ring_setting = 0;
}

void	reflector_init(t_reflector *ref)
{
	int	i;

	i = 0;
	while (i < ALPHABET_SIZE)
	{
		ref->wiring[i] = g_reflector_b[i] - 'A';
		i++;
	}
}

int	rotor_forward(const t_rotor *r, int input)
{
	int	shift;
	int	entered;

	shift = r->position - r->ring_setting;
	entered = (input + shift + ALPHABET_SIZE) % ALPHABET_SIZE;
	return ((r->wiring[entered] - shift + ALPHABET_SIZE) % ALPHABET_SIZE);
}

int	rotor_backward(const t_rotor *r, int input)
{
	int	shift;
	int	entered;

	shift = r->position - r->ring_setting;
	entered = (input + shift + ALPHABET_SIZE) % ALPHABET_SIZE;
	return ((r->wiring_inv[entered] - shift + ALPHABET_SIZE) % ALPHABET_SIZE);
}
