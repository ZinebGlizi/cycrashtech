CC = gcc
CFLAGS = -Wall -Wextra

all: FORCE
	$(CC) $(CFLAGS) -o cycrashtech main.c csv.c year_data.c age_data.c crash_data.c

FORCE:

clean:
	rm -f cycrashtech
