CC = gcc
CFLAGS = -Ilib/glad/include
LDFLAGS = -lglfw -ldl -lGL

SRC = src/main.c lib/glad/src/glad.c
TARGET = out/exec

all: 
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf $(TARGET)
