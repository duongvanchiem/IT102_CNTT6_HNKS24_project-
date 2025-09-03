#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    int id;
    char name[100];
    char author[100];
    int price;
    char category[100];
} Book;

void printMenu() {
    printf("\n================= BOOK MANAGEMENT SYSTEM =================\n");
    printf("1. Display Books\n");
    printf("2. Add Book\n");1
    printf("4. Delete Book\n");
    printf("5. Search Book by Name\n");
    printf("6. Sort Books by Price\n");
    printf("7. Save and Exit\n");
    printf("==========================================================\n");
    printf("Enter your choice: ");
}

void displayBooks(Book books[], int bookCount) {
    system("cls"); 
    printf("\n--------------------------------- BOOK LIST ---------------------------------\n");

    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }

    printf("+----+-------------------------------+----------------------+---------+----------------------+\n");
    printf("| ID | Name                          | Author               | Price   | Category             |\n");
    printf("+----+-------------------------------+----------------------+---------+----------------------+\n");

    for (int i = 0; i < bookCount; i++) {
        printf("| %-2d | %-29s | %-20s | %-7d | %-20s |\n",
               books[i].id, books[i].name, books[i].author, books[i].price, books[i].category);
    }

    printf("+----+-------------------------------+----------------------+---------+----------------------+\n");
}

void addBook(Book books[], int *bookCount) {
    if (*bookCount >= MAX_BOOKS) {
        printf("Book storage is full.\n");
        return;
    }

    Book newBook;
    newBook.id = *bookCount + 1;

    printf("Enter book name: ");
    fgets(newBook.name, sizeof(newBook.name), stdin);
    newBook.name[strcspn(newBook.name, "\n")] = '\0';

    printf("Enter author name: ");
    fgets(newBook.author, sizeof(newBook.author), stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';

    printf("Enter book price: ");
    scanf("%d", &newBook.price);
    getchar();

    printf("Enter book category: ");
    fgets(newBook.category, sizeof(newBook.category), stdin);
    newBook.category[strcspn(newBook.category, "\n")] = '\0';

    books[(*bookCount)++] = newBook;
    printf("\n✅ Book added successfully!\n");
}

void updateBook(Book books[], int bookCount) {
    int id;
    printf("Enter book ID to update: ");
    scanf("%d", &id);
    getchar();

    if (id <= 0 || id > bookCount) {
        printf("❌ Invalid book ID.\n");
        return;
    }

    Book *book = &books[id - 1];

    printf("Enter new book name (current: %s): ", book->name);
    fgets(book->name, sizeof(book->name), stdin);
    book->name[strcspn(book->name, "\n")] = '\0';

    printf("Enter new author name (current: %s): ", book->author);
    fgets(book->author, sizeof(book->author), stdin);
    book->author[strcspn(book->author, "\n")] = '\0';

    printf("Enter new price (current: %d): ", book->price);
    scanf("%d", &book->price);
    getchar();

    printf("Enter new category (current: %s): ", book->category);
    fgets(book->category, sizeof(book->category), stdin);
    book->category[strcspn(book->category, "\n")] = '\0';

    printf("\n✅ Book updated successfully!\n");
}

void deleteBook(Book books[], int *bookCount) {
    int id;
    printf("Enter book ID to delete: ");
    scanf("%d", &id);
    getchar();

    if (id <= 0 || id > *bookCount) {
        printf("❌ Invalid book ID.\n");
        return;
    }

    for (int i = id - 1; i < *bookCount - 1; i++) {
        books[i] = books[i + 1];
        books[i].id = i + 1;
    }

    (*bookCount)--;
    printf("\n✅ Book deleted successfully!\n");
}

void searchBookByName(Book books[], int bookCount) {
    char name[100];
    printf("Enter book name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        if (strstr(books[i].name, name) != NULL) {
            printf("\nFound book:\n");
            printf("ID: %d\n", books[i].id);
            printf("Name: %s\n", books[i].name);
            printf("Author: %s\n", books[i].author);
            printf("Price: %d\n", books[i].price);
            printf("Category: %s\n", books[i].category);
            found = 1;
        }
    }
    if (!found) {
        printf("❌ No books found with the name \"%s\".\n", name);
    }
}

void sortBooksByPrice(Book books[], int bookCount) {
    int choice;
    printf("1. Sort ascending\n");
    printf("2. Sort descending\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();

    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if ((choice == 1 && books[j].price > books[j + 1].price) ||
                (choice == 2 && books[j].price < books[j + 1].price)) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\n✅ Books sorted successfully!\n");
}

void saveData(Book books[], int bookCount, const char* filename) {
    FILE *file = fopen(filename, "wb");
    if (file != NULL) {
        fwrite(&bookCount, sizeof(int), 1, file);
        fwrite(books, sizeof(Book), bookCount, file);
        fclose(file);
        printf("✅ Books saved successfully!\n");
    } else {
        printf("❌ Error saving books!\n");
    }
}

void loadData(Book books[], int *bookCount, const char* filename) {
    FILE *file = fopen(filename, "rb");
    if (file != NULL) {
        fread(bookCount, sizeof(int), 1, file);
        fread(books, sizeof(Book), *bookCount, file);
        fclose(file);
    } else {
        *bookCount = 0;
    }
}

int main() {
    Book books[MAX_BOOKS];
    int bookCount = 0;
    int choice;
    const char* filename = "books.dat";

    loadData(books, &bookCount, filename);

    do {
        printMenu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                displayBooks(books, bookCount);
                break;
            case 2:
                addBook(books, &bookCount);
                displayBooks(books, bookCount);
                break;
            case 3:
                updateBook(books, bookCount);
                displayBooks(books, bookCount);
                break;
            case 4:
                deleteBook(books, &bookCount);
                displayBooks(books, bookCount);
                break;
            case 5:
                searchBookByName(books, bookCount);
                break;
            case 6:
                sortBooksByPrice(books, bookCount);
                displayBooks(books, bookCount);
                break;
            case 7:
                saveData(books, bookCount, filename);
                printf("Exiting program...\n");
                break;
            default:
                printf("❌ Invalid choice!\n");
        }
        printf("\nPress Enter to continue...");
        getchar();
        system("cls");
    } while (choice != 7);

    return 0;
}
