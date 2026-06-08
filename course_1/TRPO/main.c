#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_BOOKS 100

// Arrays to store book information (without a struct)
char titles[MAX_BOOKS][MAX_TITLE_LENGTH];
char authors[MAX_BOOKS][MAX_AUTHOR_LENGTH];
int availability[MAX_BOOKS]; // 1 - available, 0 - checked out
int num_books = 0; // Number of books in the library

// Function to add a book
void add_book() {
    if (num_books >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    printf("Enter the title of the book: ");
    fgets(titles[num_books], MAX_TITLE_LENGTH, stdin);
    titles[num_books][strcspn(titles[num_books], "\n")] = 0; // Remove newline character

    printf("Enter the author of the book: ");
    fgets(authors[num_books], MAX_AUTHOR_LENGTH, stdin);
    authors[num_books][strcspn(authors[num_books], "\n")] = 0; // Remove newline character

    availability[num_books] = 1; // Book is initially available

    printf("Book '%s' successfully added to the library.\n", titles[num_books]);
    num_books++;
}

// Function to check out a book
void checkout_book() {
    char title[MAX_TITLE_LENGTH];

    printf("Enter the title of the book you want to check out: ");
    fgets(title, MAX_TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline character

    for (int i = 0; i < num_books; i++) {
        if (strcmp(titles[i], title) == 0) {
            if (availability[i] == 1) {
                availability[i] = 0;
                printf("Book '%s' successfully checked out.\n", title);
                return;
            } else {
                printf("Book '%s' is already checked out.\n", title);
                return;
            }
        }
    }

    printf("Book '%s' not found in the library.\n", title);
}

void show_available_books() {
    printf("Available books:\n");
    if (num_books == 0) {
        printf("Library is empty.\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < num_books; i++) {
        if (availability[i] == 1) {
            printf("- '%s' - %s\n", titles[i], authors[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("All books in the library are checked out.\n");
    }
}

void return_book() {
    char title[MAX_TITLE_LENGTH];

    printf("Enter the title of the book you want to return: ");
    fgets(title, MAX_TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline character

    for (int i = 0; i < num_books; i++) {
        if (strcmp(titles[i], title) == 0) {
            if (availability[i] == 0) {
                availability[i] = 1;
                printf("Book '%s' successfully returned.\n", title);
                return;
            } else {
                printf("Book '%s' is already in the library.\n", title);
                return;
            }
        }
    }

    printf("Book '%s' not found in the library.\n", title);
}

void remove_book() {
    char title[MAX_TITLE_LENGTH];
    int i;
    int j;
    int found = 0;

    printf("Введите название книги, которую хотите удалить: ");
    fgets(title, MAX_TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Убираем символ новой строки

    // Поиск книги
    for (i = 0; i < num_books; i++) {
        if (strcmp(titles[i], title) == 0) {
            found = 1;
            break; // Нашли книгу, выходим из цикла
        }
    }

    if (!found) {
        printf("Книга '%s' не найдена в библиотеке.\n", title);
        return;
    }

    // Подтверждение удаления
    char confirmation[10];
    printf("Вы уверены, что хотите удалить книгу '%s'? (да/нет): ", title);
    fgets(confirmation, 10, stdin);
    confirmation[strcspn(confirmation, "\n")] = 0;

    if (strcmp(confirmation, "да") != 0) {
        printf("Удаление отменено.\n");
        return;
    }

// Удаление книги (сдвиг элементов массива)
    for (j = i; j < num_books - 1; j++) {
        strcpy(titles[j], titles[j + 1]);
        strcpy(authors[j], authors[j + 1]);
        availability[j] = availability[j + 1];
    }

    num_books --; // Уменьшаем количество книг

    printf("Книга '%s' успешно удалена.\n", title);
}



int main() {
    int choice;

    do {
        printf("\nMenu:\n");
        printf("1. Add a book\n");
        printf("2. Check out a book\n");
        printf("3. Show available books\n");
        printf("4. Return a book\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character after reading the number

        switch (choice) {
            case 0:
                printf("Exiting program.\n");
                break;
            case 1:
                add_book();
                break;
            case 2:
                checkout_book();
                break;
            case 3:
                show_available_books();
                break;
            case 4:
                return_book();
                break;
            case 5:
                remove_book();
                break;


            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}