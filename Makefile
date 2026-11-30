all: crashTech

crashTech: main.c csv.c year_data.c age_data.c *.h
	gcc -Wall -Wextra -o crashTech main.c csv.c year_data.c age_data.c

clean:
	rm -f crashTech
