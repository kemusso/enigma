NAME = enigma
CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c src/args.c src/display.c src/recv.c \
      src/enigma.c src/rotor.c src/plugboard.c src/network.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -lpthread

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
