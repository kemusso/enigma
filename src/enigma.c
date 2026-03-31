#include "enigma.h"
#include <ctype.h>

void	enigma_init(t_enigma *e, t_enigma_conf *conf)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		rotor_init(&e->rotors[i], conf->rotor_ids[i]);
		e->rotors[i].position = conf->positions[i] - 'A';
		e->rotors[i].ring_setting = conf->ring_settings[i] - 'A';
		i++;
	}
	reflector_init(&e->reflector);
	plugboard_init(&e->plugboard);
	parse_plug_pairs(&e->plugboard, conf->plug_pairs);
}

void	enigma_set_positions(t_enigma *e, const char *pos)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		e->rotors[i].position = pos[i] - 'A';
		i++;
	}
}

void	step_rotors(t_enigma *e)
{
	int	mid_notch;
	int	right_notch;

	mid_notch = (e->rotors[1].position == e->rotors[1].notch);
	right_notch = (e->rotors[2].position == e->rotors[2].notch);
	if (mid_notch)
		e->rotors[0].position = (e->rotors[0].position + 1) % 26;
	if (right_notch || mid_notch)
		e->rotors[1].position = (e->rotors[1].position + 1) % 26;
	e->rotors[2].position = (e->rotors[2].position + 1) % 26;
}

char	enigma_process_char(t_enigma *e, char c)
{
	int	val;

	if (!isalpha(c))
		return (c);
	val = toupper(c) - 'A';
	step_rotors(e);
	val = e->plugboard.mapping[val];
	val = rotor_forward(&e->rotors[2], val);
	val = rotor_forward(&e->rotors[1], val);
	val = rotor_forward(&e->rotors[0], val);
	val = e->reflector.wiring[val];
	val = rotor_backward(&e->rotors[0], val);
	val = rotor_backward(&e->rotors[1], val);
	val = rotor_backward(&e->rotors[2], val);
	val = e->plugboard.mapping[val];
	return ('A' + val);
}

void	enigma_process_string(t_enigma *e, char *in, char *out)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (in[i])
	{
		if (isalpha(in[i]))
			out[j++] = enigma_process_char(e, in[i]);
		i++;
	}
	out[j] = '\0';
}
