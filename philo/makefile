# Compiler
CC = cc

# Compiler flags
CFLAGS = -Wall -Wextra -Werror -g -pthread

# Executable Name
NAME = philo

# Source Files
FILES = main.c philo_actions.c utils.c

# Object Files
OBJS = $(FILES:.c=.o)

# Headers
HEADERS = philo.h

# Default target
all: $(NAME)

# Build executable
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# Compile object files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean object files
clean:
	rm -f $(OBJS)

# Remove executables and object files
fclean: clean
	rm -f $(NAME)

# Rebuild everything
re: fclean all

# Phony targets
.PHONY: all clean fclean re
