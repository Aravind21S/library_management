#include <stdio.h>
#include "common.h"

void displayTransactions(void)
{
    int i;

    if (transactionCount == 0) {
        printf("No transactions recorded.\n");
        return;
    }

    printf("\n--- TRANSACTION HISTORY ---\n");
    for (i = 0; i < transactionCount; i++) {
        printf("Student ID: %d | Book ID: %d | Status: %s | Late days: %d | Fine: Rs. %d\n",
               transactions[i].studentID,
               transactions[i].bookID,
               transactions[i].active ? "Issued" : "Returned",
               transactions[i].lateDays,
               calculateFine(transactions[i].lateDays));
    }
}

void generateReport(void)
{
  int i;
    int availableCopies = 0;
    int currentlyIssued = 0;

    for (i = 0; i < bookCount; i++)
        availableCopies += books[i].quantity;

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].active == 1)
            currentlyIssued++;
    }

    printf("\n========== LIBRARY REPORT ==========\n");
    printf("Different book titles: %d\n", bookCount);
    printf("Registered students: %d\n", studentCount);
    printf("Available book copies: %d\n", availableCopies);
    printf("Currently issued books: %d\n", currentlyIssued);
    printf("Total transactions: %d\n", transactionCount);
    printf("Fine per late day: Rs. %d\n", finePerDay);
    printf("====================================\n");
}
