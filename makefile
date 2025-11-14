OBJ = $(patsubst %.c, %.o, $(wildcard *.c))

calc.exe: $(OBJ)
	gcc -g -o inverted_search.exe $(OBJ)

clean:
	rm *.exe *.o
