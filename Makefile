TARGET = laba3.exe
OBJECTS = main.o queue.o sort.o input.o file.o queue_utils.o

.PHONY: all clean

all: $(TARGET)

clean:
	-del /Q $(TARGET) *.o

main.o: main.c queue.h sort.h input.h file.h queue_utils.h
	gcc -c -o main.o main.c

queue.o: queue.c queue.h
	gcc -c -o queue.o queue.c

queue_utils.o: queue_utils.c queue_utils.h queue.h
	gcc -c -o queue_utils.o queue_utils.c

sort.o: sort.c sort.h queue.h
	gcc -c -o sort.o sort.c

input.o: input.c input.h
	gcc -c -o input.o input.c

file.o: file.c file.h queue.h input.h
	gcc -c -o file.o file.c

$(TARGET): $(OBJECTS)
	gcc -o $(TARGET) $(OBJECTS)