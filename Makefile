CC = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJ = main.o add_end.o generate_book_id.o display_books.o find_book.o \
      take_book.o return_book.o display_records.o delete_book.o modify_book.o \
      save_data.o load_data.o print_date.o \
      calculate_fine.o free_data.o

library: $(OBJ)
	$(CC) $(OBJ) -o library

%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJ) library
