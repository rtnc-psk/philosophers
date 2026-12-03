NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -I $(INC_DIR)
RM			= rm -rf

SRC_DIR		= srcs
OBJ_DIR		= builds
INC_DIR		= includes

SRC_FILES	= main.c \
			  parse.c \
			  init.c \
			  routine.c \
			  actions.c \
			  monitor.c \
			  utils.c \
			  cleanup.c

SRCS		= $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS		= $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))
HEADERS		= $(INC_DIR)/philo.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
