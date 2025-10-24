NAME = fractol

#Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBS = -lm -lX11 -lXext
RM = rm -f

# Directories
SRCDIR = ./src/
OBJDIR = ./obj/
LIBFT = ./Libft_Complete/libft.a
MLX = ./minilibx-linux/libmlx.a

# Sourerce files
SRC =  ./src/fractol.c \
	   ./src/utils00.c \
	   ./src/utils01.c \
	   ./src/colours.c \
	   ./src/events.c \
	   ./src/init.c \
	   ./src/render.c \


# Object files

OBJS = $(SRC:$(SRCDIR)%.c=$(OBJDIR)%.o)

# Build rules

all: $(NAME) $(LIBFT) $(MLX)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(OBJS) $(MLX) $(LIBFT) $(LIBS) -o $(NAME)

$(LIBFT):
	@$(MAKE) -C Libft_Complete

$(MLX):
	@$(MAKE) -C minilibx-linux

# Compile source files to object files

$(OBJDIR)%.o:	$(SRCDIR)%.c
	@mkdir -p $(OBJDIR)
	@$(CC) $(CFLAGS) -c $< -o $@

# Clean rules

clean:
	@$(RM) -r $(OBJS)
	@$(MAKE) -C ./Libft_Complete clean
	@$(MAKE) -C ./minilibx-linux clean

fclean:	clean
	@$(RM) $(NAME)
	@$(RM) $(MLX)
	@$(RM) $(LIBFT)

re:	fclean all

.PHONY: all clean fclean re