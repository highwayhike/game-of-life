CC=gcc
CFLAGS=-g -Wall
SOURCE=main.c
DESTINATION=main

$(DESTINATION) $(SOURCE):
	$(CC) $(SOURCE) -o $(DESTINATION) $(CFLAGS)

run:
	./$(DESTINATION) $()

clean:
	rm $(DESTINATION)
