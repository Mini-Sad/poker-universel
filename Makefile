CC = gcc -Wall -Wextra -std=c99

SRCDIR = src
OBJDIR = obj
BINDIR = bin

all: $(BINDIR)/poker-universel

$(BINDIR)/poker-universel: 

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) -c -o $@ $^

clean:
	rm $(OBJDIR)/*.o
	rm $(BINDIR)/poker-universel