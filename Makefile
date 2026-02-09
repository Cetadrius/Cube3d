# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tdaniel- <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/01 03:07:29 by tdaniel-          #+#    #+#              #
#    Updated: 2025/05/06 10:39:54 by tdaniel-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#*********************************************#
#****              sources                ****#
#*********************************************#

SRCS	=  sources/init_and_cleanup/cleanup_utils.c \
			sources/init_and_cleanup/init_structs.c \
			sources/init_and_cleanup/init_structs_2.c \
			sources/main.c \
			sources/parsing/parse_elements.c \
			sources/parsing/parse_map_normalize.c \
			sources/parsing/parse_map_utils.c \
			sources/parsing/parse_map.c \
			sources/parsing/parse_textures_rgb.c \
			sources/parsing/parse_textures_utils.c \
			sources/parsing/parse_textures.c \
			sources/parsing/parsing_and_validation.c \
			sources/parsing/parse_map_validate.c \
			sources/core/start_mlx_and_textures.c \
			sources/core/game_render.c \
			sources/core/input.c \
			sources/core/update_player.c \
			sources/raycast/raycast.c \
			sources/raycast/raycast_textures.c \
			sources/raycast/raycast_utils.c \
			sources/bonus/minimap.c \
			sources/bonus/minimap_utils.c \
			sources/bonus/door.c \
			sources/parsing/read_map_file.c

#*********************************************#
#****       Libft and Mlx                 ****#
#*********************************************#

LIBFT = ./libs/libft/libft.a
MINILIBX = ./libs/minilibx-linux/libmlx_Linux.a
MLXFLAGS = -L ./libs/minilibx-linux -lm -lmlx -Ilmlx -lXext -lX11

#*********************************************#
#****       Compiler ands flags           ****#
#*********************************************#

CC = cc

CFLAGS = -Wall -Wextra -Werror

#***********************************************#
#***  Remove, lib_name, substitute .c for .o ***#
#***********************************************#

RM = rm --force

NAME = cub3D

OBJS = ${SRCS:.c=.o}

#*********************************************#
#****      Compile .c files to .o         ****#
#*********************************************#
#***  For any .c file create a .o file    ****#
#***        -c - compile only             ****#
#***     $< input   ---  $@ output        ****#
#*********************************************#

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

#*********************************************#
#****  		Targets                    ***#
#*********************************************#
#************    ansi colors   ***************#
#****** 033: ascii escape in octal 033 *******#
#******    [1;35m: ansi color code     *******#
#******        1: text bold            *******#
#******      ;35: color purple         *******#
#*********************************************#

all: $(NAME)
	
$(NAME): $(OBJS) $(LIBFT) $(MINILIBX)
	$(CC) $(OBJS) $(LIBFT) $(MLXFLAGS) -o $(NAME)
	@echo "\033[1;35m************************************************************\033[0m"
	@echo "\033[1;36m  >>>>>>> The library was successfully built <<<<<<<<\033[0m"
	@echo "\033[1;35m************************************************************\033[0m"

$(LIBFT):
	$(MAKE) -C ./libs/libft/

$(MINILIBX):
	$(MAKE) -C ./libs/minilibx-linux

clean:
	$(RM) $(OBJS)
	$(MAKE) -C ./libs/libft clean
	@echo "\033[1;35m**************************************************************\033[0m"
	@echo "\033[1;36m  >>>>>>> Objects were successfully removed <<<<<<<<\033[0m"
	@echo "\033[1;35m**************************************************************\033[0m"

bonus: $(OBJS) $(LIBFT) $(MINILIBX)
	$(CC) $(OBJS) $(LIBFT) $(MLXFLAGS) -o $(NAME)
	@echo "\033[1;35m************************************************************\033[0m"
	@echo "\033[1;36m  >>>> The library with bonus was successfully built <<<<<<<\033[0m"
	@echo "\033[1;35m************************************************************\033[0m"

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C ./libs/libft fclean
	@echo "\033[1;35m*****************************************************\033[0m"
	@echo "\033[1;36m  >>>>>>> Library successfully removed <<<<<<<<\033[0m"
	@echo "\033[1;35m*****************************************************\033[0m"

re: fclean all
	@echo "\033[1;35m***********************************************\033[0m"
	@echo "\033[1;36m  >>>>>>> Re-do successful <<<<<<<<\033[0m"
	@echo "\033[1;35m***********************************************\033[0m"

#*********************************************#
#**************    ar flags    ***************#
#****  r replaces or adds object files *******#
#****  c creates lib if it doesn't exist  ****#
#****     s flag creates an index      *******#
#*********************************************#
#*********************************************#
#****               Help target            ***#
#*********************************************#

help:
	@echo "\033[1;35m************************************************************************\033[0m"
	@echo "\033[1;35m >>>>>>> Available targets: <<<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  all      - Build the library <<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  clean    - Remove object files <<<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  fclean   - Remove object files and the library <<<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  re       - Rebuild the library <<<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  norm     - Run norm on proj and depedencies <<<<<<<<\033[0m"
	@echo "\033[1;33m >>>>>>>  help     - See all targets <<<<<<<<\033[0m"
	@echo "\033[1;35m************************************************************************\033[0m"

#*********************************************#
#****               Norm target            ***#
#*********************************************#

norm:
	norminette src/ libs/libft/
	@echo "\033[1;35m************************************************************\033[0m"
	@echo "\033[1;36m>>>>>>> Norminette success <<<<<<<<\033[0m"
	@echo "\033[1;35m************************************************************\033[0m"
	
#*********************************************#
#****                val target            ***#
#*********************************************#

val:
	valgrind --leak-check=full --show-leak-kinds=all ./cub3D
	@echo "\033[1;35m************************************************************\033[0m"
	@echo "\033[1;36m>>>>>>> Valgrind success <<<<<<<<\033[0m"
	@echo "\033[1;35m************************************************************\033[0m"	
	
#*********************************************#
#****    not file names just actions       ***#
#*********************************************#

.PHONY: all clean fclean re help norm bonus

#*********************************************#
#*********************************************#
#*********************************************#
