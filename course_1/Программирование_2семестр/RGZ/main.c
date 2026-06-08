#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"
#include "function.c"

//Меню
int main() {
    int choice;
    do {
        printf("\n1. Создание списка\n2. Просмотр\n3. Добавление\n4. Поиск и изменение\n5. Удаление\n8. Выход\nВаш выбор: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                freeList(); 
                head = NULL;
                printf("Список очищен и готов к созданию новых записей.\n");
                break;
            case 2: 
                displayList(); 
                break;
            case 3: 
                addStudent(); 
                break;
            case 4: 
                find(); 
                break;
            case 5: 
                delete_3(); 
                break;
            case 8:
                freeList(); 
                printf("Память освобождена. Выход.\n");
                break;
            default: 
                printf("Неверный выбор.\n");
        }
    } while (choice != 8);

    return 0;
}

