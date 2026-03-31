#include "enigma.h"
#include <ctype.h>

void	plugboard_init(t_plugboard *pb)
{
	int	i;

	i = 0;
	while (i < ALPHABET_SIZE)
	{
		pb->mapping[i] = i;
		i++;
	}
}

void	plugboard_set_pair(t_plugboard *pb, char a, char b)
{
	int	ia;
	int	ib;

	ia = toupper(a) - 'A';
	ib = toupper(b) - 'A';
	pb->mapping[ia] = ib;
	pb->mapping[ib] = ia;
}

void	parse_plug_pairs(t_plugboard *pb, const char *pairs)
{
	const char	*p;

	if (!pairs || !pairs[0])
		return ;
	p = pairs;
	while (*p)
	{
		while (*p == ' ')
			p++;
		if (p[0] && p[1])
		{
			plugboard_set_pair(pb, p[0], p[1]);
			p += 2;
		}
		else
			break ;
	}
}
