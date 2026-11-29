all: crashTech

crashTech: main.c csv_reader.c year_data.c *.h
	gcc -Wall -Wextra -o crashTech main.c csv_reader.c year_data.c

clean:
	rm -f crashTech
