NAME				=	famine

COMPILER			=	cc

FLAGS				=	-Wall -Wextra -Werror -I. -c $(OBFUSC_FLAG)

ifdef DEBUG
FLAGS		+= -DDEBUG -g3
endif

ifdef OBFUSCATION
FLAGS		+=
endif

OBJECT_DIR	=	.objects

SOURCES		=	$(shell find ./ -name "*.c" 2>/dev/null)
#OBJECTS		=	$(shell find ./.objects -name "*.o" 2>/dev/null)
OBJECTS		=	$(patsubst %.c,$(OBJECT_DIR)/%.o,$(SOURCES))

all: $(NAME)

$(OBJECT_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "\x1b[0;32m[+] Compiling %s\x1b[0m\n" $@
	@$(COMPILER) $(FLAGS) $< -o $@

$(NAME): $(OBJECTS)
	@printf "\x1b[0;32m[+] Linking %s\x1b[0m\n" $@
	@$(COMPILER) $^ -o $@

clean:
	@printf "\x1b[0;31m[+] Removing %s\x1b[0m\n" $(NAME)
	@rm -f $(OBJECTS)

fclean: clean
	@printf "\x1b[0;31m[+] Removing %s\x1b[0m\n" $(OBJECTS)
	@rm -f $(NAME)

re: fclean $(NAME)
