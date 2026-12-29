CC      = gcc
CFLAGS  = -std=c23 -Wall -Wextra -O2 -Isrc
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC     = src/main.c src/calc.c src/storage.c src/ui.c
TARGET  = gpa_calc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	@cp /run/user/1000/.mutter-Xwaylandauth* ~/.Xauthority 2>/dev/null || true
	./$(TARGET)

clean:
	rm -f $(TARGET)