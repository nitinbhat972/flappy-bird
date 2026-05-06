SRC := src/main.c src/bird.c src/game.c src/pipe.c src/ground.c
CC := cc
OUT := build/flappy
LD := -lraylib -lm

all: $(OUT)

build: $(OUT)

$(OUT): $(SRC)
	@mkdir -p build
	$(CC) -o $(OUT) $(SRC) $(LD)

run: build
	./$(OUT)

clean:
	rm -f $(OUT)

help:
	@echo "Available targets:"
	@echo "  make build  - Build the game"
	@echo "  make run    - Build and run"
	@echo "  make clean  - Remove binaries"

.PHONY: all build run clean help
