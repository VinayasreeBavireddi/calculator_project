CC = gcc

CFLAGS = -Wall -Wextra

TARGET = calculator

all: $(TARGET)

$(TARGET): main.o calculator.o
	$(CC) main.o calculator.o -o $(TARGET) -lm

main.o: main.c calculator.h
	$(CC) $(CFLAGS) -c main.c

calculator.o: calculator.c calculator.h
	$(CC) $(CFLAGS) -c calculator.c

clean:
	rm -f *.o $(TARGET)
