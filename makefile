GCC=gcc
LIB=includes

all: compile

compile: ./main.c ./$(LIB)/socket_utils.c ./$(LIB)/commands/command_handler.c ./$(LIB)/data_structs/hash_table.c ./$(LIB)/data_structs/linked_list.c ./$(LIB)/logs_handler.c
	$(GCC) -g -fsanitize=address $^ -o program

test: ./testing.c ./$(LIB)/socket_utils.c ./$(LIB)/commands/command_handler.c ./$(LIB)/data_structs/hash_table.c ./$(LIB)/data_structs/linked_list.c
	@$(GCC) -g -O0 $^ -o program
	./program

run: ./program
	./$^

clean: ./program
	rm $^