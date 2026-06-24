CC = cc
CFLAGS = -g -Wall -Werror -Wextra -I$(INCS_DIR) -pthread
NAME = philo

SRC_DIR     = ./srcs
OBJS_DIR    = ./objs
INCS_DIR    = ./includes

CORE_DIR    = core
PHILO_DIR   = philo

CORE_FILES  = clean.c init.c main.c monitor.c printer.c time_utils.c utils.c
PHILO_FILES = actions.c core.c init.c utils.c

SRCS = $(addprefix $(SRC_DIR)/$(CORE_DIR)/, $(CORE_FILES)) \
       $(addprefix $(SRC_DIR)/$(PHILO_DIR)/, $(PHILO_FILES))

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJS_DIR)/%.o)

INCS = $(INCS_DIR)/philosophers.h

$(OBJS_DIR)/%.o: $(SRC_DIR)/%.c $(INCS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(NAME): Done!"

$(OBJS_DIR):
	@mkdir -p $(OBJS_DIR)

clean: 
	@rm -rf $(OBJS_DIR)
	@echo "Objects deleted."

fclean: clean
	@rm -f $(NAME)
	@echo "$(NAME) deleted."

re: fclean all

.PHONY: all clean fclean re