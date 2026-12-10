
#include <stdio.h>
#include "common.h"

static void saveTransactions(void)
{
    FILE *fp = fopen("transactions.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save transactions.txt\n");
        return;
    }

    for (i = 0; i < transactionCount; i++) {
        fprintf(fp, "%d %d %d %d\n",
                transactions[i].studentID,
                transactions[i].bookID,
                transactions[i].lateDays,
                transactions[i].active);
    }
    fclose(fp);
}

void loadTransactions(void)
{
    FILE *fp = fopen("transactions.txt", "r");
    Transaction t;

    if (fp == NULL) return;

    while (transactionCount < MAX_TRANSACTIONS &&
           fscanf(fp, "%d %d %d %d",
                  &t.studentID, &t.bookID,
                  &t.lateDays, &t.active) == 4) {
        transactions[transactionCount++] = t;
    }
    fclose(fp);
}

void issueBook(void)
{
    int studentID, bookID;
    int studentIndex, bookIndex;
    Transaction *t;

    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction storage is full.\n");
        return;
    }

    printf("Enter student ID: ");
    if (scanf("%d", &studentID) != 1) return;
    studentIndex = findStudentIndex(studentID);

    if (studentIndex == -1) {
        printf("Student is not registered. Register the student first.\n");
        return;
    }

    printf("Enter book ID: ");
    if (scanf("%d", &bookID) != 1) return;
    bookIndex = findBookIndex(bookID);

    if (bookIndex == -1) {
        printf("Book not found.\n");
        return;
    }
    if (books[bookIndex].quantity <= 0) {
        printf("No copies of this book are currently available.\n");
        return;
    }

    books[bookIndex].quantity--;

    t = &transactions[transactionCount];
    t->studentID = studentID;
    t->bookID = bookID;
    t->lateDays = 0;
    t->active = 1;
    transactionCount++;

    /* Save the updated book stock and transaction list. */
    {
        FILE *fp = fopen("books.txt", "w");
        int i;
        if (fp != NULL) {
            for (i = 0; i < bookCount; i++) {
                fprintf(fp, "%d %s %s %d %d ",
                        books[i].id, books[i].title, books[i].author,
                        books[i].quantity, books[i].identifierType);
                if (books[i].identifierType == 1)
                    fprintf(fp, "%s\n", books[i].identifier.isbn);
                else
                    fprintf(fp, "%d\n", books[i].identifier.accessionNo);
            }
            fclose(fp);
        }
    }
    saveTransactions();
    printf("Book issued successfully. Available copies: %d\n",
           books[bookIndex].quantity);
}

void returnBook(void)
{
    int studentID, bookID, i, bookIndex, lateDays;

    printf("Enter student ID: ");
    if (scanf("%d", &studentID) != 1) return;
    printf("Enter book ID: ");
    if (scanf("%d", &bookID) != 1) return;

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].studentID == studentID &&
            transactions[i].bookID == bookID &&
            transactions[i].active == 1) {

            printf("Enter number of late days (0 if returned on time): ");
            if (scanf("%d", &lateDays) != 1 || lateDays < 0) {
                printf("Invalid number of days.\n");
                return;
            }

            bookIndex = findBookIndex(bookID);
            if (bookIndex == -1) {
                printf("Book record is missing. Please contact the administrator.\n");
                return;
            }

            transactions[i].lateDays = lateDays;
            transactions[i].active = 0;
            books[bookIndex].quantity++;

            {
                FILE *fp = fopen("books.txt", "w");
                int j;
                if (fp != NULL) {
                    for (j = 0; j < bookCount; j++) {
                        fprintf(fp, "%d %s %s %d %d ",
                                books[j].id, books[j].title, books[j].author,
                                books[j].quantity, books[j].identifierType);
                        if (books[j].identifierType == 1)
                            fprintf(fp, "%s\n", books[j].identifier.isbn);
                        else
                            fprintf(fp, "%d\n", books[j].identifier.accessionNo);
                    }
                    fclose(fp);
                }
            }

            saveTransactions();
            printf("Book returned successfully.\n");
            printf("Fine amount: Rs. %d\n", calculateFine(lateDays));
            return;
        }
    }

    printf("No active issue record found for that student and book.\n");
}

int calculateFine(int lateDays)
{
    static int calculationCount = 0;
    auto int fine = lateDays * finePerDay;

    calculationCount++;
    return fine;
}
