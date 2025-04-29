CC = gcc
CFLAGS = -Wall -Wextra

DIR = theoretical_study
BINDIR = bin
OBJDIR = obj

all: $(BINDIR)/tache3 $(BINDIR)/tache6 $(BINDIR)/tache9 $(BINDIR)/tache10 $(BINDIR)/tache11

clean:
	rm *.o

# Ajouter les dépendances qui manquent et modifier les noms des fichiers indiqués par tmp- 

# Dépendances pour les fichiers objets
$(OBJDIR)/tache3.o: $(DIR)/etude-empirique-de-la-main-de-J1.c $(DIR)/etude-empirique-de-la-main-de-J1.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/tache6.o: $(DIR)/tache6.c $(DIR)/tache6.h $(DIR)/etude-empirique-de-la-main-de-J1.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/etude_empirique_de_la_main_de_J2_TC9.o: $(DIR)/etude_empirique_de_la_main_de_J2_TC9.c $(DIR)/etude_empirique_de_la_main_de_J2_TC9.h $(DIR)/tache6.h $(DIR)/etude-empirique-de-la-main-de-J1.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/tache10.o: $(DIR)/etude-empirique-alternative-de-la-main-de-J2.c $(DIR)/etude-empirique-alternative-de-la-main-de-J2.h
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJDIR)/csv_generator_TC11.o: $(DIR)/csv_generator_TC11.c $(DIR)/etude_empirique_de_la_main_de_J2_TC9.h $(DIR)/etude-empirique-alternative-de-la-main-de-J2.h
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
