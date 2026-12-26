# Library Management System in C

A beginner-friendly linked list project: each function is in a separate C file.

## Compile and run (Linux / WSL)

Open the extracted folder in VS Code. Open its terminal, enter WSL if using
PowerShell, then run:

    make
    ./library

Or compile all C files with:

    gcc -Wall -Wextra -std=c11 *.c -o library
    ./library

The executable is named library, not outfile.

## Main menu

1. Select topic first, enter title and author, enter copies, and add each copy at the end of the linked list with its own ID.
2. Display books and topic-based unique IDs.
3. Issue books by ID or exact book name and author; enter student details once.
4. Display records by student ID (0 = all).
5. Save data.
6. Delete an available book.
7. Modify an available book's name and author.
8. Return a book.
9. Save and exit.

## Source files

| File | Function |
|---|---|
| header.h | Structures, constants, extern declarations and function prototypes |
| main.c | main: menu and shared variables |
| add_end.c | add_end: insert at the end |
| generate_book_id.c | generate_book_id: topic prefix and counter |
| display_books.c | display_books: list books |
| find_book.c | find_book: search by ID |
| take_book.c | take_book: issue books |
| return_book.c | return_book: return books |
| display_records.c | display_records: student loan history |
| delete_book.c | delete_book: remove an available book |
| modify_book.c | modify_book: update title and author |
| save_data.c | save_data: store records and ID counters |
| load_data.c | load_data: reconstruct linked lists |
| print_date.c | print_date: format local date and time |
| calculate_fine.c | calculate_fine: compute overdue fine |
| free_data.c | free_data: release linked list memory |
| Makefile | Compile and link all source files |

## Design notes

- Uses direct bounded scanf inputs (no read_int or read_text functions).
- Date and time are displayed in book and student record tables, not as standalone prompts.
- Adding books prints a success message without automatically displaying the table.
- Text input accepts spaces; strings longer than 49 characters are truncated. Enter one response per line.

- Prefixes: C, EMB, PY, ECE and OTH.
- Loan period: seven 24-hour days.
- Fine: Rs.5 per started overdue day. Pending overdue fines are displayed in
  student records; final fines are stored on return.
- Student ID is entered manually (positive integer); this is not secure authentication.
- Exact case-sensitive matching is used for book names, authors and IDs.
- Book name/author may be modified, but the topic and original ID remain fixed.
- Display tables shorten long titles and names; stored data retains full text.
- books.dat and students.dat are generated when saving or exiting.
- Do not mix data files from different builds or machines: the binary format
  depends on the compiler/system. Save regularly; this educational program
  does not implement transactional file recovery.
- make clean deletes only object files and the executable, not saved records.
