#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10   // Size of hash table

// Book structure
struct Book {
    int bookID;
    char title[50];
    char author[50];
    int issued;   // 0 = available, 1 = issued
    struct Book *next;
};

struct Book *hashTable[SIZE];

// Hash function
int hashFunction(int bookID) {
    return bookID % SIZE;
}

// Create a new book node
struct Book* createBook(int id, char title[], char author[]) {
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    newBook->bookID = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->issued = 0;
    newBook->next = NULL;
    return newBook;
}

// Add book
void addBook() {
    int id;
    char title[50], author[50];

    printf("Enter Book ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter Title: ");
   scanf("%s", title);

    printf("Enter Author: ");
    scanf("%s",author);

    int index = hashFunction(id);
    struct Book *newBook = createBook(id, title, author);

    newBook->next = hashTable[index];
    hashTable[index] = newBook;

    printf("Book added successfully!\n");
}

// Display books
void displayBooks() {
    int i;
    struct Book *temp;

    for (i = 0; i < SIZE; i++) {
        temp = hashTable[i];
        if (temp != NULL) {
            printf("\nIndex %d:\n", i);
            while (temp != NULL) {
                printf("ID: %d | Title: %s | Author: %s | Status: %s\n",
                       temp->bookID,
                       temp->title,
                       temp->author,
                       temp->issued ? "Issued" : "Available");
                temp = temp->next;
            }
        }
    }
}

// Search book
void searchBook() {
    int id;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    int index = hashFunction(id);
    struct Book *temp = hashTable[index];

    while (temp != NULL) {
        if (temp->bookID == id) {
            printf("Book Found!\n");
            printf("Title: %s\nAuthor: %s\nStatus: %s\n",
                   temp->title,
                   temp->author,
                   temp->issued ? "Issued" : "Available");
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Delete book
void deleteBook() {
    int id;
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    int index = hashFunction(id);
    struct Book *temp = hashTable[index];
    struct Book *prev = NULL;

    while (temp != NULL) {
        if (temp->bookID == id) {
            if (prev == NULL)
                hashTable[index] = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            printf("Book deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Issue book
void issueBook() {
    int id;
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    int index = hashFunction(id);
    struct Book *temp = hashTable[index];

    while (temp != NULL) {
        if (temp->bookID == id) {
            if (temp->issued == 0) {
                temp->issued = 1;
                printf("Book issued successfully!\n");
            } else {
                printf("Book already issued!\n");
            }
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Return book
void returnBook() {
    int id;
    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    int index = hashFunction(id);
    struct Book *temp = hashTable[index];

    while (temp != NULL) {
        if (temp->bookID == id) {
            if (temp->issued == 1) {
                temp->issued = 0;
                printf("Book returned successfully!\n");
            } else {
                printf("Book was not issued!\n");
            }
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Main function
int main() {
    int choice, i;

    for (i = 0; i < SIZE; i++)
        hashTable[i] = NULL;

    do {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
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
            case 7: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
