#include<stdio.h>
#include "common.h"

/* Shared arrays and counters */
Book books[MAX_BOOKS];
Student students[MAX_STUDENTS];
Transaction transactions[MAX_TRANSACTIONS];

int bookCount = 0;
int studentCount = 0;
int transactionCount = 0;

static void showMenu(void)
{
    printf("\n====================================\n");
    printf("     COLLEGE LIBRARY MANAGEMENT\n");
    printf("====================================\n");
    printf("1. Add book\n");
    printf("2. Display books\n");
    printf("3. Search book\n");
    printf("4. Update book quantity\n");
    printf("5. Register student\n");
    printf("6. Display students\n");
    printf("7. Search student\n");
    printf("8. Issue book\n");
    printf("9. Return book\n");
    printf("10. Display transactions\n");
    printf("11. Generate library report\n");
    printf("0. Exit\n");
    printf("------------------------------------\n");
}

int main(void)
{
    int choice;

    /* Load saved records whenever the application starts. */
    loadBooks();
    loadStudents();
    loadTransactions();

    do {
        showMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Please enter a number.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: updateBook(); break;
            case 5: addStudent(); break;
            case 6: displayStudents(); break;
            case 7: searchStudent(); break;
            case 8: issueBook(); break;
            case 9: returnBook(); break;
            case 10: displayTransactions(); break;
            case 11: generateReport(); break;
            case 0: printf("Thank you for using the Library Management System.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
