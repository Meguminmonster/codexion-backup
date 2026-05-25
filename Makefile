# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:      :+:    :+:       #
#    By: jpedra-v <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+   +#+    +#+             #
#    Created: 2026/05/22 12:40:00 by jpedra-v          #+#    #+#              #
#    Updated: 2026/05/22 12:40:00 by jpedra-v         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = codexion
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -pthread

SRCS        = coders/main.c \
              coders/coder.c \
              coders/dongle.c \
              coders/init.c \
              coders/init_alloc.c \
              coders/init_parse.c \
              coders/logger.c \
              coders/monitor.c \
              coders/scheduler_edf.c \
              coders/scheduler_fifo.c \
              coders/utils.c

OBJS        = $(SRCS:.c=.o)
HEADER      = codexion.h

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
