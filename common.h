#ifndef COMMON_H
#define COMMON_H

#define MAX_BOOKS 100
#define MAX_STUDENTS 100
#define MAX_TRANSACTIONS 500

typedef union {
    char isbn[20];
    int accessionNo;
} BookIdentifier;

typedef struct {
    int id;
    char title[50];
    char author[50];
    int quantity;
    int identifierType; /* 1 = ISBN, 2 = accession number */
    BookIdentifier identifier;
} Book;

typedef struct {
    int id;
    char name[50];
    char department[40];
} Student;

typedef struct {
    int studentID;
    int bookID;
    int lateDays;
    int active; /* 1 = currently issued, 0 = returned */
} Transaction;

/* Shared data, defined once in main.c */
extern Book books[MAX_BOOKS];
extern Student students[MAX_STUDENTS];
extern Transaction transactions[MAX_TRANSACTIONS];

extern int bookCount;
extern int studentCount;
extern int transactionCount;
extern int finePerDay;

/* Book module */
void loadBooks(void);
void addBook(void);
void displayBooks(void);
void searchBook(void);
void updateBook(void);
int findBookIndex(int bookID);

/* Student module */
void loadStudents(void);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
int findStudentIndex(int studentID);

/* Issue and return module */
void loadTransactions(void);
void issueBook(void);
void returnBook(void);
int calculateFine(int lateDays);

/* Reports module */
void displayTransactions(void);
void generateReport(void);

#endif
