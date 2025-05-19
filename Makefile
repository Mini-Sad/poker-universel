CC = gcc
CFLAGS = -Wall -Wextra

DIR = theoretical_study
BINDIR = bin
OBJDIR = obj

DIRC = $(DIR)/lot_c
DIRF = $(DIR)/lot_f

all: $(BINDIR)/tache3 $(BINDIR)/tache6 $(BINDIR)/tache9 $(BINDIR)/tache10 $(BINDIR)/tache11 $(BINDIR)/tache_f8

clean:
	rm $(BINDIR)/*
	rm $(OBJDIR)/*.o

# Ajouter les dépendances qui manquent et modifier les noms des fichiers indiqués par tmp- 

# Dépendances pour les fichiers objets
$(OBJDIR)/tache3.o: $(DIRC)/tache3.c $(DIRC)/tache3.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/tache6.o: $(DIRC)/tache6.c $(DIRC)/tache6.h $(DIRC)/tache3.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/etude_empirique_de_la_main_de_J2_TC9.o: $(DIRC)/etude_empirique_de_la_main_de_J2_TC9.c $(DIRC)/etude_empirique_de_la_main_de_J2_TC9.h $(DIRC)/tache6.h $(DIRC)/tache3.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/tache10.o: $(DIRC)/tache10.c $(DIRC)/tache10.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/csv_generator_TC11.o: $(DIRC)/csv_generator_TC11.c $(DIRC)/etude_empirique_de_la_main_de_J2_TC9.h $(DIRC)/tache10.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/tache_f8.o: $(DIRF)/tache_f8.c $(DIRC)/tache6.h
	$(CC) $(CFLAGS) -o $@ -c $<

# Dépendances pour les fichiers binaires
$(BINDIR)/tache3: $(OBJDIR)/tache3.o
	$(CC) -o $@ $^

$(BINDIR)/tache6: $(OBJDIR)/tache3.o $(OBJDIR)/tache6.o
	$(CC) -o $@ $^

$(BINDIR)/etude_empirique_de_la_main_de_J2_TC9: $(OBJDIR)/tache3.o $(OBJDIR)/tache6.o $(OBJDIR)/etude_empirique_de_la_main_de_J2_TC9.o
	$(CC) -o $@ $^

$(BINDIR)/tache10: $(OBJDIR)/tache3.o $(OBJDIR)/tache6.o $(OBJDIR)/tache10.o
	$(CC) -o $@ $^

$(BINDIR)/csv_generator_TC11: $(OBJDIR)/tache3.o $(OBJDIR)/tache6.o $(OBJDIR)/etude_empirique_de_la_main_de_J2_TC9.o $(OBJDIR)/tache10.o $(OBJDIR)/csv_generator_TC11.o
	$(CC) -o $@ $^

$(BINDIR)/tache_f8: $(OBJDIR)/tache_f8.o $(OBJDIR)/tache3.o $(OBJDIR)/tache6.o
	$(CC) -o $@ $^
