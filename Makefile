CC = gcc -Wall -Wextra -std=c99

SRCDIR = src
OBJDIR = obj
BINDIR = bin
INCDIR = include

all: $(BINDIR)/poker-universel

clean:
	rm $(OBJDIR)/*.o
	rm $(BINDIR)/poker-universel

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(INCDIR)/%.h
	$(CC) -o $@ -c $<

$(OBJDIR)/board.o: $(INCDIR)/player.h $(INCDIR)/card.h
$(OBJDIR)/player.o: $(INCDIR)/card.h
$(OBJDIR)/interface.o: $(INCDIR)/board.h $(INCDIR)/player.h $(INCDIR)/card.h

$(OBJDIR)/main.o: $(SRCDIR)/main.c $(INCDIR)/board.h $(INCDIR)/player.h $(INCDIR)/card.h $(INCDIR)/interface.h
	$(CC) -o $@ -c $<

$(BINDIR)/poker-universel: $(OBJDIR)/main.o $(OBJDIR)/board.o $(OBJDIR)/player.o $(OBJDIR)/interface.o $(OBJDIR)/card.o 
	$(CC) -g -o $@ $^
