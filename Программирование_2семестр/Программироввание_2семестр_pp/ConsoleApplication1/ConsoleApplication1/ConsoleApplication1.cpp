//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//
//struct Student {
//    char lastname[80];
//    int grades[4];
//    Student* next;
//} *head, * p, * tail, * t1, * t2;
//
//int main() {
//    int n;
//
//    printf("Сколько студентов? ");
//    scanf("%d", &n);
//
//    head = tail = new Student;
//    tail->next = NULL;
//
//    for (int i = 0; i < n; i++) {
//        p = new Student;
//        printf("\nФамилия студента %d: ", i + 1);
//        scanf("%s", p->lastname);
//        printf("Введите 4 оценки: ");
//        for (int j = 0; j < 4; j++) {
//            scanf("%d", &p->grades[j]);
//        }
//        p->next = NULL;
//        tail->next = p;
//        tail = p;
//    }
//
//    int flag;
//    do {
//        flag = 0;
//        for (p = head; p->next && p->next->next; p = p->next) {
//            t1 = p->next;
//            t2 = t1->next;
//            if (strcmp(t1->lastname, t2->lastname) > 0) {
//                p->next = t2;
//                t1->next = t2->next;
//                t2->next = t1;
//                flag = 1;
//            }
//        }
//    } while (flag);
//
//    printf("\nОтсортированный список:\n");
//    for (p = head->next; p; p = p->next) {
//        printf("%s: ", p->lastname);
//        for (int i = 0; i < 4; i++) {
//            printf("%d ", p->grades[i]);
//        }
//        printf("\n");
//    }
//
//    while (head) {
//        p = head;
//        head = head->next;
//        free(p);
//    }
//
//    return 0;
//}











//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//
//struct Student {
//    char lastname[80];
//    int grades[4];
//    struct Student* next;
//    struct Student* prev;
//} *head, * p, * tail, * t1, * t2;
//
//int hasBadGrade(struct Student* s) {
//    for (int i = 0; i < 4; i++) {
//        if (s->grades[i] < 3) return 1;
//    }
//    return 0;
//}
//
//int main() {
//    int n;
//
//    printf("Сколько студентов? ");
//    scanf("%d", &n);
//
//    head = tail = new Student;
//    tail->next = NULL;
//    tail->prev = NULL;
//
//    for (int i = 0; i < n; i++) {
//        p = new Student;
//        printf("\nФамилия студента %d: ", i + 1);
//        scanf("%s", p->lastname);
//        printf("Введите 4 оценки: ");
//        for (int j = 0; j < 4; j++) {
//            scanf("%d", &p->grades[j]);
//        }
//        p->next = NULL;
//        p->prev = tail;
//        tail->next = p;
//        tail = p;
//    }
//
//    printf("\nСписок ДО удаления:\n");
//    for (p = head->next; p; p = p->next) {
//        printf("%s: ", p->lastname);
//        for (int i = 0; i < 4; i++) {
//            printf("%d ", p->grades[i]);
//        }
//        printf("\n");
//    }
//
//    for (p = head->next; p; ) {
//        if (hasBadGrade(p)) {
//            if (p->prev) p->prev->next = p->next;
//            if (p->next) p->next->prev = p->prev;
//
//            t1 = p;
//            p = p->next;
//            free(t1);
//        }
//        else {
//            p = p->next;
//        }
//    }
//
//    printf("\nСписок ПОСЛЕ удаления неудовлетворительных:\n");
//    for (p = head->next; p; p = p->next) {
//        printf("%s: ", p->lastname);
//        for (int i = 0; i < 4; i++) 
//        {
//            printf("%d ", p->grades[i]);
//        }
//        printf("\n");
//    }
//
//    while (head) {
//        p = head;
//        head = head->next;
//        free(p);
//    }
//
//    return 0;
//}



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char lastname[80];
    int grades[4];
    struct Student* left, * right;
};

struct Student* insert(struct Student* root, struct Student* s) {
    if (!root) return s;
    if (strcmp(s->lastname, root->lastname) < 0)
        root->left = insert(root->left, s);
    else
        root->right = insert(root->right, s);
    return root;
}

void printAsc(struct Student* root) {
    if (root) {
        printAsc(root->left);
        printf("%s: %d %d %d %d\n", root->lastname, root->grades[0], root->grades[1], root->grades[2], root->grades[3]);
        printAsc(root->right);
    }
}

void printDesc(struct Student* root) {
    if (root) {
        printDesc(root->right);
        printf("%s: %d %d %d %d\n", root->lastname, root->grades[0], root->grades[1], root->grades[2], root->grades[3]);
        printDesc(root->left);
    }
}

struct Student* search(struct Student* root, const char* name) {
    if (!root || strcmp(root->lastname, name) == 0) return root;
    return strcmp(name, root->lastname) < 0 ? search(root->left, name) : search(root->right, name);
}

void clear(struct Student* root) {
    if (root) {
        clear(root->left);
        clear(root->right);
        free(root);
    }
}

int main() {
    int n;
    printf("Сколько студентов? "); scanf("%d", &n);

    struct Student* root = NULL;
    for (int i = 0; i < n; i++) {
        struct Student* s = new Student;
        printf("Фамилия: "); scanf("%s", s->lastname);
        printf("4 оценки: "); for (int j = 0; j < 4; j++) scanf("%d", &s->grades[j]);
        s->left = s->right = NULL;
        root = insert(root, s);
    }

    printf("\nПо возрастанию:\n"); printAsc(root);
    printf("\nПо убыванию:\n"); printDesc(root);

    char name[80];
    printf("\nНайти фамилию: "); scanf("%s", name);
    struct Student* found = search(root, name);
    if (found) {
        printf("Найден: %s — оценки: %d %d %d %d\n", found->lastname,
            found->grades[0], found->grades[1], found->grades[2], found->grades[3]);
    }
    else {
        printf("Не найден.\n");
    }

    clear(root);
    return 0;
}
