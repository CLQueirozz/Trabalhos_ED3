APPS = ./apps
BIN = ./bin
INCLUDE = ./include
SRC_FUNC = ./src_func
SRC_UTILS = ./src_utils

all:
	gcc -o programaTrab $(APPS)/main.c $(SRC_FUNC)/*.c $(SRC_UTILS)/*.c -I $(INCLUDE) -lm

run:
	./programaTrab

val:
	gcc -g -O0 -o programaTrab $(APPS)/main.c $(SRC_FUNC)/*.c $(SRC_UTILS)/*.c -I $(INCLUDE) -lm

run_val:
	valgrind -s --log-file="val_report.txt" --leak-check=full --show-leak-kinds=all --track-origins=yes ./programaTrab

clean:
	rm -f programaTrab val_report.txt