#ifndef ENIGMA_H
# define ENIGMA_H

# include "common.h"

typedef struct s_rotor
{
	int	wiring[ALPHABET_SIZE];
	int	wiring_inv[ALPHABET_SIZE];
	int	notch;
	int	position;
	int	ring_setting;
}	t_rotor;

typedef struct s_reflector
{
	int	wiring[ALPHABET_SIZE];
}	t_reflector;

typedef struct s_plugboard
{
	int	mapping[ALPHABET_SIZE];
}	t_plugboard;

typedef struct s_enigma
{
	t_rotor		rotors[3];
	t_reflector	reflector;
	t_plugboard	plugboard;
}	t_enigma;

typedef struct s_enigma_conf
{
	int		rotor_ids[3];
	char	positions[4];
	char	ring_settings[4];
	char	plug_pairs[128];
}	t_enigma_conf;

void	rotor_init(t_rotor *r, int rotor_id);
void	reflector_init(t_reflector *ref);
int		rotor_forward(const t_rotor *r, int input);
int		rotor_backward(const t_rotor *r, int input);
void	plugboard_init(t_plugboard *pb);
void	plugboard_set_pair(t_plugboard *pb, char a, char b);
void	parse_plug_pairs(t_plugboard *pb, const char *pairs);
void	enigma_init(t_enigma *e, t_enigma_conf *conf);
void	enigma_set_positions(t_enigma *e, const char *pos);
void	step_rotors(t_enigma *e);
char	enigma_process_char(t_enigma *e, char c);
void	enigma_process_string(t_enigma *e, char *in, char *out);

#endif
