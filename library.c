#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Book
struct Book {
    int id;
    char title[50];
    char author[50];
    int available; // 1 = Yes, 0 = No
};

void addBook() {
    struct Book b;
    FILE *fp = fopen("books.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);
    printf("Enter Title: ");
    scanf(" %[^\n]", b.title);
    printf("Enter Author: ");
    scanf(" %[^\n]", b.author);
    b.available = 1; // Book is available by default

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);
    printf("✅ Book added successfully!\n");
}

void viewBooks() {
    struct Book b;
    FILE *fp = fopen("books.dat", "rb");
    if (!fp) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Book Records ---\n");
    while (fread(&b, sizeof(b), 1, fp)) {
        printf("ID: %d | Title: %s | Author: %s | Available: %s\n",
               b.id, b.title, b.author, b.available ? "Yes" : "No");
    }
    fclose(fp);
}

int main() {
    int choice;
    do {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 3);

    return 0;
}
