#include <stdio.h>
#include <string.h>
#include "common.h"

static void saveBooks(void)
{
    FILE *fp = fopen("books.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save books.txt\n");
        return;
    }

    for (i = 0; i < bookCount; i++) {
        /* The title and author are single words in this beginner version. */
        fprintf(fp, "%d %49s %49s %d %d ",
                books[i].id, books[i].title, books[i].author,
                books[i].quantity, books[i].identifierType);

        if (books[i].identifierType == 1)
            fprintf(fp, "%19s\n", books[i].identifier.isbn);
        else
            fprintf(fp, "%d\n", books[i].identifier.accessionNo);
    }
    fclose(fp);
}

void loadBooks(void)
{
    FILE *fp = fopen("books.txt", "r");
    Book b;

    if (fp == NULL) return;

    while (bookCount < MAX_BOOKS &&
           fscanf(fp, "%d %49s %49s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.identifierType) == 5) {
        if (b.identifierType == 1) {
            if (fscanf(fp, "%19s", b.identifier.isbn) != 1) break;
        } else {
            if (fscanf(fp, "%d", &b.identifier.accessionNo) != 1) break;
        }
        books[bookCount++] = b;
    }
    fclose(fp);
}

int findBookIndex(int bookID)
{
    register int i;
    for (i = 0; i < bookCount; i++) {
        if (books[i].id == bookID) return i;
    }
    return -1;
}

void addBook(void)
{
    Book *b;
    int type;

    if (bookCount >= MAX_BOOKS) {
        printf("Book storage is full.\n");
        return;
    }

    b = &books[bookCount];

    printf("Enter book ID: ");
    if (scanf("%d", &b->id) != 1) return;

    if (findBookIndex(b->id) != -1) {
        printf("That book ID already exists.\n");
        return;
    }

    printf("Enter title (one word): ");
    scanf("%49s", b->title);
    printf("Enter author (one word): ");
    scanf("%49s", b->author);
    printf("Enter quantity: ");
    if (scanf("%d", &b->quantity) != 1 || b->quantity < 0) {
        printf("Invalid quantity.\n");
        return;
    }

    printf("Identifier type (1 = ISBN, 2 = accession number): ");
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2)) {
        printf("Invalid identifier type.\n");
        return;
    }
    b->identifierType = type;

    if (type == 1) {
        printf("Enter ISBN (no spaces): ");
        scanf("%19s", b->identifier.isbn);
    } else {
        printf("Enter accession number: ");
        if (scanf("%d", &b->identifier.accessionNo) != 1) return;
    }

    bookCount++;
    saveBooks();
    printf("Book added successfully.\n");
}

void displayBooks(void)
{
    int i;
    if (bookCount == 0) {
        printf("No books have been added yet.\n");
        return;
    }

    printf("\n--- BOOK LIST ---\n");
    for (i = 0; i < bookCount; i++) {
        printf("ID: %d | Title: %s | Author: %s | Available copies: %d\n",
               books[i].id, books[i].title, books[i].author,
               books[i].quantity);
    }
}

void searchBook(void)
{
    int id, index;
    printf("Enter book ID: ");
    if (scanf("%d", &id) != 1) return;

    index = findBookIndex(id);
    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Book found: %s by %s | Available copies: %d\n",
           books[index].title, books[index].author,
           books[index].quantity);
}

void updateBook(void)
{
    int id, index, quantity;
    printf("Enter book ID: ");
    if (scanf("%d", &id) != 1) return;

    index = findBookIndex(id);
    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Enter new total available quantity: ");
    if (scanf("%d", &quantity) != 1 || quantity < 0) {
        printf("Invalid quantity.\n");
        return;
    }

    books[index].quantity = quantity;
    saveBooks();
    printf("Book quantity updated.\n");
}
