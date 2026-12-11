all: cycrashtech

cycrashtech: main.c csv.c year_data.c age_data.c crash_data.c *.h
	gcc -Wall -Wextra -o cycrashtech main.c csv.c year_data.c age_data.c crash_data.c

clean:
	rm -f cycrashtech
