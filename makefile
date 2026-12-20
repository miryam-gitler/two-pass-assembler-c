# compiler
CC = gcc
# flags
CFLAGS = -g -ansi -Wall -pedantic

# object files
OBJS = main.o pre_assembler.o firstPass.o firstPassLogic.o utils.o second_pass.o

# The executable name
TARGET = assembler

# Main target
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Object files rules
main.o: main.c globals.h pre_assembler.h firstPass.h second_pass.h utils.h main.h
	$(CC) $(CFLAGS) -c main.c -o main.o

pre_assembler.o: pre_assembler.c pre_assembler.h globals.h utils.h
	$(CC) $(CFLAGS) -c pre_assembler.c -o pre_assembler.o

firstPass.o: firstPass.c firstPass.h firstPassLogic.h utils.h
	$(CC) $(CFLAGS) -c firstPass.c -o firstPass.o

firstPassLogic.o: firstPassLogic.c firstPassLogic.h utils.h
	$(CC) $(CFLAGS) -c firstPassLogic.c -o firstPassLogic.o

utils.o: utils.c utils.h globals.h
	$(CC) $(CFLAGS) -c utils.c -o utils.o

second_pass.o: second_pass.c second_pass.h utils.h
	$(CC) $(CFLAGS) -c second_pass.c -o second_pass.o

# Clean rule
clean:
	rm -rf *.o $(TARGET)
