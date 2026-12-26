# Library Management System in C

A menu-driven terminal application developed in C to manage library books, student borrowing records, returns, and overdue fines using singly linked lists and persistent file handling.

## Overview

The application provides a simple way for a librarian to add and manage book copies, issue books to students, track loan deadlines, and process returns. Each physical copy receives a unique topic-based book ID. Student IDs and names are validated using previously saved borrowing records.

The project follows a modular programming approach, with major functions implemented in separate C source files.

## Features

- Select a book topic and enter book name, author and number of copies.
- Generate unique book IDs for individual copies automatically.
- Insert books at the end of a singly linked list.
- Display book details and availability in tabular format.
- Validate existing student IDs against their stored names.
- Search for books using book ID or book name and author.
- Allow students to borrow multiple books in one session.
- Automatically generate receiving, due and return dates and times.
- Set a loan period of seven days and calculate overdue fines.
- Display student records in descending order of receiving date and time.
- Modify and delete available books.
- Automatically save changes to book and student records.
- Display Main Menu and Exit options after each completed operation.

## System Block Diagram

```mermaid
flowchart TD
    U["Librarian / Student"] --> UI["Terminal interface and main menu"]
    UI --> BM["Book management<br/>Add, display, search, modify, delete"]
    UI --> LM["Loan management<br/>Validate student, issue, return"]
    UI --> SR["Student record display<br/>Filter and sort by receiving date"]
    BM <--> BL["Book linked list<br/>BOOK structure"]
    LM <--> BL
    LM <--> SL["Student loan linked list<br/>ST structure"]
    SR --> SL
    LM --> DT["Date/time and fine calculation"]
    SR --> DT
    BL <--> FM["File handling<br/>save_data and load_data"]
    SL <--> FM
    FM <--> BF[("books.dat")]
    FM <--> SF[("students.dat")]
```

The main menu delegates operations to separate functions. Two linked lists manage the book catalogue and student loan records in memory. File-handling functions store updated records and restore them when the program starts.

## Project Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Load saved books and student records"]
    B --> C["Display main menu"]
    C --> D{"Select operation"}

    D -->|1| E["Select topic, title, author and copies<br/>Generate IDs and add books"]
    D -->|2| F["Display book catalogue"]
    D -->|3| G["Enter student ID and name"]
    D -->|4| H["Filter and sort student records<br/>Newest receiving date first"]
    D -->|5| I["Delete available book"]
    D -->|6| J["Modify available book"]
    D -->|7| K["Return book and calculate fine"]
    D -->|8| Z["Release allocated memory"]
    D -->|Invalid choice| C

    G --> L{"New ID or matching<br/>existing ID and name?"}
    L -->|No| M["Display invalid name / access denied"]
    L -->|Yes| N["Search book by ID or name and author"]
    N --> O{"Book available?"}
    O -->|Yes| P["Create loan record<br/>Mark book issued"]
    O -->|No| Q["Display book unavailable"]

    E --> AE["Automatically save updated records"]
    AE --> EB{"Add another book?"}
    EB -->|Yes| E
    EB -->|No| T

    P --> PS["Automatically save updated records"]
    PS --> PB{"Take another book?"}
    Q --> PB
    PB -->|Yes| N
    PB -->|No| T

    I --> S["Save data after successful changes"]
    J --> S
    K --> S
    S --> T["Display operation result"]
    F --> T
    H --> T
    M --> T

    T --> V{"Main Menu or Exit?"}
    V -->|Main Menu| C
    V -->|Exit| Z
    Z --> W([End])
```

## Main Menu

```text
+--------------------------------------+
|       LIBRARY MANAGEMENT SYSTEM      |
+--------------------------------------+
| 1. Add Books                         |
| 2. Display Books                     |
| 3. Take Book (Student Login)         |
| 4. Display Student Records           |
| 5. Delete Book                       |
| 6. Modify Book Details               |
| 7. Return Book                       |
| 8. Exit                              |
+--------------------------------------+
Enter your choice:
```

After completing an operation:

```text
+----------------------+
| 1. Main Menu         |
| 2. Exit              |
+----------------------+
Enter your choice:
```

## Working Principle

### 1. Book management

The librarian selects a topic and enters the title, author, and number of copies. Each physical copy is inserted as a separate linked list node with its own book ID and availability status.

Example ID scheme:

| Topic | Example IDs |
| --- | --- |
| C Programming | C001, C002 |
| Embedded Systems | EMB001, EMB002 |
| Python | PY001, PY002 |
| Electronics | ECE001, ECE002 |
| Others | OTH001, OTH002 |

### 2. Student validation and issuing

If a student ID already exists in the borrowing records, the entered name must match the stored name. A new ID is associated with a name when the student successfully borrows the first book. The student can search by book ID or by book name and author.

### 3. Return date and fine calculation

The receiving date and time are generated from the system clock. The due date is seven 24-hour days after issue. An overdue fine of Rs. 5 is charged for each started overdue day.

| Time after issue | Fine |
| --- | ---: |
| Within 7 days | Rs. 0 |
| After 8 days | Rs. 5 |
| After 10 days | Rs. 15 |

### 4. Date-wise student records

Enter a student ID to filter records or enter 0 to display all records. A temporary array of student record pointers is sorted using bubble sort in descending order of receiving timestamp. The original linked list is not rearranged.

Illustrative output:

| Si.No | Receiving Date | Student ID | Student Name | Book ID | Book Name | Due Date | Return Date | Fine |
| ---: | --- | ---: | --- | --- | --- | --- | --- | ---: |
| 1 | 26-12-2026 03:15 PM | 1001 | Arun | C002 | ANSI C | 02-01-2027 03:15 PM | Not Returned | Rs. 0 |
| 2 | 26-12-2026 09:21 AM | 1002 | Guru | EMB009 | Embedded Systems | 02-01-2027 09:21 AM | 26-12-2026 09:40 AM | Rs. 0 |

### 5. Automatic storage

- `books.dat` stores book details and ID counters.
- `students.dat` stores borrowing records.
- Successful add, issue, return, delete and modify operations save updated data automatically.
- No manual Save Data option is required.
- Existing records are loaded automatically at startup.

## Project Structure

```text
Library_Management_System/
├── header.h
├── main.c
├── add_end.c
├── generate_book_id.c
├── display_books.c
├── find_book.c
├── take_book.c
├── return_book.c
├── display_records.c
├── delete_book.c
├── modify_book.c
├── save_data.c
├── load_data.c
├── print_date.c
├── calculate_fine.c
├── free_data.c
├── Makefile
└── README.md
```

| File | Purpose |
| --- | --- |
| `header.h` | Structures, constants and function declarations |
| `main.c` | Main menu and operation handling |
| `add_end.c` | Insert book copies at the end of the linked list |
| `generate_book_id.c` | Generate unique topic-based book IDs |
| `display_books.c` | Display catalogue |
| `find_book.c` | Search by book ID |
| `take_book.c` | Student validation and book issuing |
| `return_book.c` | Book return and fine calculation |
| `display_records.c` | Filter and sort student records |
| `delete_book.c` | Delete available books |
| `modify_book.c` | Modify book title and author |
| `save_data.c` | Store records and ID counters |
| `load_data.c` | Restore stored data |
| `print_date.c` | Format recorded dates and times |
| `calculate_fine.c` | Calculate overdue fines |
| `free_data.c` | Release allocated memory |
| `Makefile` | Compile and link source files |

## Technologies and Concepts Used

- C programming (C11)
- Structures and typedef
- Singly linked lists
- Pointers and dynamic memory allocation
- String handling and input validation
- Bubble sort
- Binary file handling
- Date and time functions
- Modular programming
- GCC, GNU Make, Linux / WSL and Visual Studio Code

## Compilation and Execution

### Requirements

GCC compiler, GNU Make, and Linux or Windows Subsystem for Linux (WSL).

Open the project directory in a terminal and compile:

```bash
make
```

Run the executable:

```bash
./library
```

Alternatively, compile without Make:

```bash
gcc -Wall -Wextra -std=c11 *.c -o library
./library
```

If WSL displays a different time zone, run using Indian Standard Time:

```bash
TZ=Asia/Kolkata ./library
```

Remove compiled files while retaining stored data:

```bash
make clean
```

## Limitations and Future Enhancements

- Student validation checks ID and name, not passwords.
- Name matching is case-sensitive.
- Binary storage is intended for a compatible system. Keep backups.
- Future enhancements: separate student registration, secure login, database integration, CSV export, and a graphical interface.

## Learning Outcomes

This project demonstrates practical implementation of data structures, modular C programming, linked list operations, persistent storage, and date-based sorting.

## Developed By

**Hariharan T**  
B.E. Electronics and Communication Engineering
