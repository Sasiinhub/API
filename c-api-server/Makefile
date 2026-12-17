CC = gcc
CFLAGS = -Wall -Wextra -O2

all: server

server: src/main.c src/http.c src/router.c
	$(CC) $(CFLAGS) src/main.c src/http.c src/router.c -o server

clean:
	rm -f server








#CC = gcc
#CFLAGS = -Wall -Wextra -O2

#all: server

#server: src/main.c src/http.c
#	$(CC) $(CFLAGS) src/main.c src/http.c -o server

#clean:
#	rm -f server

