#première cible
all: exec

main.o : main.c annee_data.h age_data.h crash_data.h vide_buffer.h
	@gcc -c main.c -o main.o

affichage_crash.o : affichage_crash.c crash_data.h vide_buffer.h
	@gcc -c affichage_crash.c -o affichage_crash.o

crash_data.o : crash_data.c crash_data.h vide_buffer.h
	@gcc -c crash_data.c -o crash_data.o

annee_data.o : annee_data.c annee_data.h vide_buffer.h
	@gcc -c annee_data.c -o annee_data.o

age_data.o : age_data.c age_data.h vide_buffer.h
	@gcc -c age_data.c -o age_data.o

vide_buffer.o : vide_buffer.c vide_buffer.h
	@gcc -c vide_buffer.c -o vide_buffer.o

exec : main.o affichage_crash.o crash_data.o annee_data.o age_data.o vide_buffer.o
	@gcc main.o affichage_crash.o crash_data.o annee_data.o age_data.o vide_buffer.o -o exec -lm

#effacer les fichiers de compilation
clean :
	@rm -f *.o
	@rm -f exec
