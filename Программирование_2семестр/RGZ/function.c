#include <stdio.h>
#define SUBJECTS 4

//Структура двухсвязанного списка
typedef struct {
    char subject[30];
    int grade;
} Grade;

typedef struct Student {
    char lastName[30];
    char firstName[30];
    char patronymic[30];
    Grade grades[SUBJECTS];
    struct Student* next;
    struct Student* prev;
} Student;

Student* head = NULL;

//Добавление студента
void addStudent() {
    Student* newStudent = (Student*)malloc(sizeof(Student));

    printf("Фамилия: "); 
    scanf("%s", newStudent->lastName);
    printf("Имя: "); 
    scanf("%s", newStudent->firstName);
    printf("Отчество: "); 
    scanf("%s", newStudent->patronymic);

    for (int i = 0; i < SUBJECTS; i++) {
        printf("Предмет %d: ", i+1);
        scanf("%s", newStudent->grades[i].subject);
        printf("Оценка: ");
        scanf("%d", &newStudent->grades[i].grade);
    }

    newStudent->prev = NULL;
    newStudent->next = head;

    if (head != NULL)
        head->prev = newStudent;

    head = newStudent;
}

//Отображение списка
void displayList() {
    Student* dis = head;
    while (dis != NULL) {
        printf("%s %s %s\n", dis->lastName, dis->firstName, dis->patronymic);
        for (int i = 0; i < SUBJECTS; i++){
            printf("%s: %d\n", dis->grades[i].subject, dis->grades[i].grade);
        }
        printf("--------\n");
        dis = dis->next;
    }
}

//Удаление студентов с оценками ниже 3-ки
void delete_3() {
    Student* b = head;
    while (b != NULL) {
        int badCount = 0;
        for (int i = 0; i < SUBJECTS; i++) {
            if (b->grades[i].grade < 3){
                badCount++;
            }
        }
        if (badCount >= 3) {
            Student* toDelete = b;
            if (toDelete->prev){
                toDelete->prev->next = toDelete->next;
            }
            else
                head = toDelete->next;
            if (toDelete->next){
                toDelete->next->prev = toDelete->prev;
            }
            b = toDelete->next;
            free(toDelete);
        } else {
            b = b->next;
        }
    }
}


//Поиск студента и изменение оценки
void find() {
    char searchSurname[30];
    printf("Введите фамилию: ");
    scanf("%s", searchSurname);

    Student* current = head;
    while (current != NULL) {
        if (strcmp(current->lastName, searchSurname) == 0) {
            printf("Найден: %s %s %s\n", current->lastName, current->firstName, current->patronymic);
            for (int i = 0; i < SUBJECTS; i++) {
                printf("%s: %d -> ", current->grades[i].subject, current->grades[i].grade);
                scanf("%d", &current->grades[i].grade);
            }
            return;
        }
        current = current->next;
    }
    printf("Студент не найден.\n");
}

//Очистка
void freeList() {
    Student* current = head;
    while (current != NULL) {
        Student* t = current;
        current = current->next;
        free(t);
    }
    head = NULL;
}