GCC=gcc
LIB=includes

all: program run

program: ./main.c ./$(LIB)/socket_utils.c ./$(LIB)/commands/command_handler.c ./$(LIB)/data_structs/hash_table.c ./$(LIB)/data_structs/linked_list.c ./$(LIB)/logs_handler.c
	$(GCC) $^ -o $@

test: ./testing.c ./$(LIB)/socket_utils.c ./$(LIB)/commands/command_handler.c ./$(LIB)/data_structs/hash_table.c ./$(LIB)/data_structs/linked_list.c
	@$(GCC) -g -O0 $^ -o program
	./program

run: ./program
	./$^

clean: ./program
	rm $^