NAME = ./app

CC = gcc
CFLAGS = -Wall -Wextra -Iincl -Iincl/block -g #-Werror
RM = rm -rf

SRC = src/main.c src/heap.c src/list.c src/malloc.c src/block/block.c \
		src/block/coalesce.c src/block/resize.c

OBJ_FOLDER = objs
OBJ = $(SRC:%.c=$(OBJ_FOLDER)/%.o)


$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_FOLDER)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJ)

fclean: clean
	@$(RM) $(NAME) $(OBJ_FOLDER)


re: fclean all

.PHONY: all clean fclean re
	
