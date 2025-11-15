#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
};

void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void issueBook();
void returnBook();

int main() {
    int choice;
    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Issue Book\n");
        printf("6. Return Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addBook() {
    struct Book b;
    FILE *fp = fopen("library.txt", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar();

    printf("Enter Title: ");
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = 0;

    printf("Enter Author: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("✅ Book added successfully!\n");
}

void displayBooks() {
    struct Book b;
    FILE *fp = fopen("library.txt", "rb");
    if (!fp) {
        printf("No books found!\n");
        return;
    }

    printf("\n%-10s %-30s %-20s %-10s\n", "Book ID", "Title", "Author", "Qty");
    printf("-------------------------------------------------------------\n");

    while (fread(&b, sizeof(b), 1, fp)) {
        printf("%-10d %-30s %-20s %-10d\n",
               b.id, b.title, b.author, b.quantity);
    }
    fclose(fp);
}

void searchBook() {
    struct Book b;
    int id, found = 0;

    FILE *fp = fopen("library.txt", "rb");
    if (!fp) {
        printf("No books found!
