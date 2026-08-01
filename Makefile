CC = gcc
LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm -luser32 -lkernel32
SOURCES = src/main.c src/entities.c src/utils.c
I = headers
TARGET = game.exe

build: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) -o $@ $^ -I$(I) $(LDFLAGS)

clean:
	del /Q $(TARGET)