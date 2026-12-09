# College Library Management System

A beginner-friendly, menu-driven C mini project for managing a college library.
It is divided into four modules for a four-member team.

## Features

- Add, display, search and update books
- Register, display and search students
- Issue books and return borrowed books
- Check available book copies
- Calculate overdue fines (default: Rs. 5 per late day)
- Display transaction history
- Generate a simple library report
- Save books, students and transactions in text files
- Load saved records when the program starts

## Project modules

| File | Responsibility |
|---|---|
| `main.c` | Main menu and program control |
| `book.c` | Module 1: book management |
| `student.c` | Module 2: student management |
| `circulation.c` | Module 3: book issue and return |
| `reports.c` | Module 4: fine display and reports |
| `config.c` | Shared fine setting |
| `common.h` | Structures, shared variables and function declarations |

## Requirements

- GCC compiler, or Dev-C++ / Code::Blocks
- A terminal or console

## Compile using GCC

Open a terminal in this project folder and run:

```bash
gcc -std=c99 -Wall -Wextra main.c book.c student.c circulation.c reports.c config.c -o library
```

Run on Linux/macOS:

```bash
./library
```

Run on Windows:

```text
library.exe
```

## Run using Dev-C++

1. Create a new C project.
2. Add all `.c` files: `main.c`, `book.c`, `student.c`, `circulation.c`, `reports.c`, and `config.c`.
3. Keep `common.h` in the same project folder.
4. Compile and run the project.

Do not compile only `main.c`; all six C source files are required.

## Data files

The program creates these files in its working directory:

- `books.txt`
- `students.txt`
- `transactions.txt`

They store records so the program can load them the next time it starts.
Keep these files in the same folder from which you run the program. Do not manually edit them while the program is running.

## Suggested demonstration

1. Add a book with ID `101`, title `CProgramming`, author `DennisRitchie`, quantity `5`.
2. Register a student with ID `1001`, name `Arun`, department `CSE`.
3. Issue book `101` to student `1001`.
4. Display books to see the available quantity decrease.
5. Return book `101` and enter `3` late days.
6. The fine is `3 × Rs. 5 = Rs. 15`.
7. Display transactions and generate the report.

For this beginner version, book titles, author names, student names and departments must be entered as one word (no spaces).

## C concepts demonstrated

- **Arrays:** arrays of books, students and transactions
- **Functions:** separate functions for each operation
- **Pointers:** pointers to `Book`, `Student` and `Transaction` records
- **Structures:** `Book`, `Student` and `Transaction`
- **Union:** `BookIdentifier` stores either an ISBN or an accession number
- **File handling:** `fopen`, `fscanf`, `fprintf` and `fclose`
- **Storage classes:** `auto`, `register`, `static` and `extern`

## Team contribution

- Member 1: Book management (`book.c`)
- Member 2: Student management (`student.c`)
- Member 3: Issue and return (`circulation.c`)
- Member 4: Reports (`reports.c`)

Each member should understand, test and explain their own module. Upload each member's work from their own GitHub account as required by the assignment.

## Limitations

This is an educational mini project, not production library software. It uses simple text files and one-word text fields. It does not include passwords, user roles, automatic calendar-based due dates, or protection against simultaneous users.
