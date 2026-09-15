APPS = ./apps
BIN = ./bin
INCLUDE = ./include
OBJ = ./obj
SRC = ./src

UTL = /utils
FUN = /functionalities
REG = /reg
HDR = /header
FIL = /filter
STK = /stack


all:
	gcc -c $(SRC)$(UTL).c  -I $(INCLUDE)/ -o $(OBJ)$(UTL).o
	gcc -c $(SRC)$(FUN).c  -I $(INCLUDE)/ -o $(OBJ)$(FUN).o
	gcc -c $(SRC)$(REG).c  -I $(INCLUDE)/ -o $(OBJ)$(REG).o
	gcc -c $(SRC)$(HDR).c  -I $(INCLUDE)/ -o $(OBJ)$(HDR).o
	gcc -c $(SRC)$(FIL).c  -I $(INCLUDE)/ -o $(OBJ)$(FIL).o
	gcc -c $(SRC)$(STK).c  -I $(INCLUDE)/ -o $(OBJ)$(STK).o
	gcc $(APPS)/main.c $(OBJ)$(UTL).o $(OBJ)$(FUN).o $(OBJ)$(REG).o $(OBJ)$(HDR).o $(OBJ)$(FIL).o $(OBJ)$(STK).o -I $(INCLUDE) -o $(BIN)/run.exe -lm


run:
	$(BIN)/run.exe


val:
	gcc -c $(SRC)$(UTL).c  -I $(INCLUDE)/ -o $(OBJ)$(UTL).o
	gcc -c $(SRC)$(FUN).c  -I $(INCLUDE)/ -o $(OBJ)$(FUN).o
	gcc -c $(SRC)$(REG).c  -I $(INCLUDE)/ -o $(OBJ)$(REG).o
	gcc -c $(SRC)$(HDR).c  -I $(INCLUDE)/ -o $(OBJ)$(HDR).o
	gcc -c $(SRC)$(FIL).c  -I $(INCLUDE)/ -o $(OBJ)$(FIL).o
	gcc -c $(SRC)$(STK).c  -I $(INCLUDE)/ -o $(OBJ)$(STK).o
	gcc -g -O0 $(APPS)/main.c $(OBJ)$(UTL).o $(OBJ)$(FUN).o $(OBJ)$(REG).o $(OBJ)$(HDR).o $(OBJ)$(FIL).o $(OBJ)$(STK).o -I $(INCLUDE) -o $(BIN)/run.exe -lm

run_val:
	valgrind -s --log-file="val_report.txt" --leak-check=full --show-leak-kinds=all --track-origins=yes bin/run.exe

clean:
	rm $(OBJ)/*.o
	rm $(BIN)/*.exe