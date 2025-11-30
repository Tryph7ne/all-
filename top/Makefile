##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

CC	=	gcc

CFLAGS	=	-lncurses -g3 -lm

SRC	=	main.c	\
		src/first_line.c	\
		src/second_line.c	\
		src/third_line.c	\
		src/pid.c

OBJ	=	$(SRC:.c=.o)

NAME	=	my_top

all:	$(NAME)

$(NAME):	$(OBJ)
	@echo "Linking and Compiling ..."
	@$(CC) -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	@rm -f $(OBJ)
	@rm -f *#
	@rm -f *~
	@rm -f include/*~
	@rm -f include/*#
	@rm -f src/*~
	@rm -f src/*#
	@rm -f coding-style-reports.log
	@rm -f *.gcno
	@rm -f *.gcda
	@rm -f *.gcno
	@rm -f *.gcna

fclean:	clean
	@echo "Cleaning ..."
	@rm -f $(NAME)

re:	fclean all
