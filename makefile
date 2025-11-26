CC = gcc
CFLAGS = -Wall -Wextra -Wno-format-truncation -Iinclude

COMMON_SRCS = src/compte.c src/fichier.c src/transaction.c src/queue.c
BIN_MAIN = bin/prog.exe
BIN_CONSULTATION = bin/consultation.exe
BIN_PERFORMANCE = bin/performance.exe

all: $(BIN_MAIN) $(BIN_CONSULTATION) $(BIN_PERFORMANCE)

$(BIN_MAIN):
	$(CC) src/main.c $(COMMON_SRCS) $(CFLAGS) -o $(BIN_MAIN)

$(BIN_CONSULTATION):
	$(CC) src/main_consultation.c $(COMMON_SRCS) $(CFLAGS) -o $(BIN_CONSULTATION)

$(BIN_PERFORMANCE):
	$(CC) src/main_performance.c $(COMMON_SRCS) $(CFLAGS) -o $(BIN_PERFORMANCE)

run: $(BIN_MAIN)
	./$(BIN_MAIN)

run_consultation: $(BIN_CONSULTATION)
	./$(BIN_CONSULTATION)

run_performance: $(BIN_PERFORMANCE)
	./$(BIN_PERFORMANCE)

clean:
	rm -f $(BIN_MAIN) $(BIN_CONSULTATION) $(BIN_PERFORMANCE)
