# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dvidal <dvidal@student.42lisboa.com>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/16 14:11:40 by dvidal            #+#    #+#              #
#    Updated: 2025/09/17 17:01:21 by dvidal           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


SERVER := server
CLIENT := client
SRC := utils.c server.c client.c 

LIBFT = ./libft/libft.a
PRINTF = ./printf/libftprintf.a

CC= cc
CC_FLAGS= -Wall -Wextra -Werror

all: $(PRINTF) $(LIBFT) $(CLIENT) $(SERVER)

$(CLIENT):
	$(CC)  $(CC_FLAGS) client.c -L./libft -lft -Lprintf -lftprintf -o $(CLIENT)

$(SERVER):
	$(CC)  $(CC_FLAGS) server.c -L./libft -lft -Lprintf -lftprintf -o $(SERVER)

$(LIBFT):
	$(MAKE) -C ./libft

$(PRINTF):
	$(MAKE) -C ./printf

clean:
	$(MAKE) -C ./libft clean
	$(MAKE) -C ./printf clean

fclean:
	rm -f $(CLIENT) $(SERVER) 
	$(MAKE) -C ./libft fclean
	$(MAKE) -C ./printf fclean


re: fclean all