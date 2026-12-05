all:
	gcc -Wall main.c match.c -o matches_db

clean:
	rm -f matches_db
