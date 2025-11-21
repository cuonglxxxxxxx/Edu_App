all: run

run: src/server.c
	gcc -pthread -o server src/server.c -L/usr/local/mysql/lib -lmysqlclient
clean: 
	rm -f server
