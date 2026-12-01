##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## .
##

SRC =	main.c \
		program_files/program_clean.c \
		program_files/program_events.c \
		program_files/program_init.c \
		program_files/program_run.c \
		program_files/program_movement.c \
		program_files/program_loader.c \
		program_files/program_list.c \
		program_files/program_quadrants.c \
		program_files/program_collision.c \
		program_files/program_collision_man.c \
		program_files/program_nodes.c \
		program_files/program_nodes_init.c \
		program_files/program_draw.c \

OBJ = $(SRC:.c=.o)

NAME = my_radar

ARGS1 = -lcsfml-window -lcsfml-graphics -lcsfml-system -lcsfml-audio -lm

all:	$(NAME)

$(NAME):
	clang -o $(NAME) $(SRC) $(ARGS1) -I../include/ -L../lib/my -lmy
	mv $(NAME) ../

debug:
	epiclang -o $(NAME) $(SRC) $(ARGS1) -I../include/ -L../lib/my -lmy -g3
	mv $(NAME) ../

fclean:
	find -name '*~' -delete -o -name '#*#' -delete
	cd ../ && rm -f $(NAME)

clean:
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all
