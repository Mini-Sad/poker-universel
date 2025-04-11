CC = gcc -Wall -Wextra -std=c99

SRCDIR = src
EXPDIR = research_XX/experiments
OBJDIR = obj
BINDIR = bin
INCDIR = include

all: $(BINDIR)/poker-universel

clean:
	rm $(OBJDIR)/*.o
	rm $(BINDIR)/poker-universel
	rm $(BINDIR)/experiments

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(INCDIR)/%.h
	$(CC) -o $@ -c $<

$(OBJDIR)/main.o: $(SRCDIR)/main.c $(INCDIR)/board.h $(INCDIR)/player.h $(INCDIR)/card.h $(INCDIR)/interface.h
	$(CC) -o $@ -c $<

$(BINDIR)/poker-universel: $(OBJDIR)/main.o $(OBJDIR)/board.o $(OBJDIR)/player.o $(OBJDIR)/interface.o $(OBJDIR)/card.o 
	$(CC) -g -o $@ $^

# --- Experiment files (in EXPDIR) ---
$(OBJDIR)/run_experiments.o: $(EXPDIR)/run_experiments.c
	$(CC) -o $@ -c $<

$(OBJDIR)/antimirroir.o: $(EXPDIR)/antimirroir.c
	$(CC) -o $@ -c $<

$(OBJDIR)/aggressive.o: $(EXPDIR)/aggressive.c
	$(CC) -o $@ -c $<

$(BINDIR)/experiments: $(OBJDIR)/run_experiments.o $(OBJDIR)/board.o $(OBJDIR)/player.o $(OBJDIR)/card.o $(OBJDIR)/antimirroir.o $(OBJDIR)/aggressive.o
	$(CC) -g -o $@ $^

