CC       := gcc
CFLAGS   := -Wall -Wextra -DDEBUG -I. $(addprefix -I,$(wildcard */include))
OBJDIR   := objs
TARGET   := main

SRC      := $(filter-out examples%, $(wildcard */src/*.c) main.c)
OBJ      := $(patsubst %.c,$(OBJDIR)/%.o,$(SRC))

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

$(OBJDIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re
