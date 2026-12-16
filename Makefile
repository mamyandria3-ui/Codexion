CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I./includes
NAME = codexion
SOURCES = srcs/main.c \
		  srcs/parsing.c \
		  srcs/utils.c \
		  srcs/heap_utils.c \
		  srcs/dongle.c \
		  srcs/init.c \
		  srcs/cleanup.c \
		  srcs/time_utils.c \
		  srcs/scheduler.c \
		  srcs/heap.c \
		  srcs/log.c \
		  srcs/coder.c \
		  srcs/monitor.c

OBJS = $(SOURCES:.c=.o)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c includes/codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
