#include <stdio.h>

#define MAX_SIZE 100

// Проверка, является ли цифрой (0-9)
int is_valid_char(char c) {
    return (c <= '9');
}

// Функция удаления дубликатов и сортировки множества
void process_set(char *set, int *size) {
    int freq[256] = {0}; 
    char temp[MAX_SIZE];
    int index = 0;

    for (int i = 0; i < *size; i++) {
        if (is_valid_char(set[i]) && !freq[(unsigned char)set[i]]) {
            freq[(unsigned char)set[i]] = 1;
            temp[index++] = set[i];
        }
    }

    *size = index;

    //Сортировка
    for (int i = 0; i < *size; i++) {
        for (int j = i + 1; j < *size; j++) {
            if (temp[i] > temp[j]) {
                char t = temp[i];
                temp[i] = temp[j];
                temp[j] = t;
            }
        }
    }

    for (int i = 0; i < *size; i++) {
        set[i] = temp[i];
    }
}

void input_set(char *set, int *size) {
    char buffer[MAX_SIZE];
    fgets(buffer, MAX_SIZE, stdin);

    int index = 0, i = 0;
    while (buffer[i] != '\0' && buffer[i] != '\n' && index < MAX_SIZE) {
        if (is_valid_char(buffer[i])) {
            set[index++] = buffer[i];
        }
        i++;
    }
    *size = index;
    process_set(set, size);
}

// Функция отображения множества
void print_set(char *set, int size) {
    printf("{");
    for (int i = 0; i < size; i++) {
        printf("%c", set[i]);
        if (i < size - 1) printf(", ");
    }
    printf("}");
}

// Функция объединения A ∪ B
void union_sets(char *A, int sizeA, char *B, int sizeB, char *result, int *sizeR) {
    int index = 0;

    // Копируем A в результат
    for (int i = 0; i < sizeA; i++) {
        result[index++] = A[i];
    }

    // Добавляем элементы B, которых нет в A
    for (int i = 0; i < sizeB; i++) {
        int found = 0;
        for (int j = 0; j < sizeA; j++) {
            if (B[i] == A[j]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            result[index++] = B[i];
        }
    }

    *sizeR = index;
    process_set(result, sizeR);
}

// Функция пересечения A ∩ B
void intersection_sets(char *A, int sizeA, char *B, int sizeB, char *result, int *sizeR) {
    *sizeR = 0;
    for (int i = 0; i < sizeA; i++) {
        for (int j = 0; j < sizeB; j++) {
            if (A[i] == B[j]) {
                result[*sizeR] = A[i];
                (*sizeR)++;
                break;
            }
        }
    }
}

// Функция разности A \ B
void difference_sets(char *A, int sizeA, char *B, int sizeB, char *result, int *sizeR) {
    *sizeR = 0;
    for (int i = 0; i < sizeA; i++) {
        int found = 0;
        for (int j = 0; j < sizeB; j++) {
            if (A[i] == B[j]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            result[*sizeR] = A[i];
            (*sizeR)++;
        }
    }
}

// Функция симметрической разности A Δ B
void symmetric_difference(char *A, int sizeA, char *B, int sizeB, char *result, int *sizeR) {
    char temp_union[MAX_SIZE], temp_intersection[MAX_SIZE];
    int size_union = 0, size_intersection = 0;

    union_sets(A, sizeA, B, sizeB, temp_union, &size_union);
    intersection_sets(A, sizeA, B, sizeB, temp_intersection, &size_intersection);
    difference_sets(temp_union, size_union, temp_intersection, size_intersection, result, sizeR);
}


// Функция проверки A ⊆ B
int is_subset(char *A, int sizeA, char *B, int sizeB) {
    for (int i = 0; i < sizeA; i++) {
        int found = 0;
        for (int j = 0; j < sizeB; j++) {
            if (A[i] == B[j]) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;
    }
    return 1;
}

int main() {
    char A[MAX_SIZE], B[MAX_SIZE], result[MAX_SIZE];
    int sizeA, sizeB, sizeR;
    char choice;

    while (1) {
        printf("Введите множество A (цифры через пробел): ");
        input_set(A, &sizeA);
        printf("Введите множество B: ");
        input_set(B, &sizeB);

        while (1) {
            printf("\nМножество A: "); print_set(A, sizeA);
            printf("\nМножество B: "); print_set(B, sizeB);

            printf("\nВыберите операцию:\n");
            printf("1. A ⊆ B\n2. B ⊆ A\n3. A ∪ B\n4. A ∩ B\n5. A \\ B\n6. B \\ A\n7. A Δ B\n8. Выход\n\nВаш выбор: ");

            scanf(" %c", &choice);

            if (choice == '8') return 0;

            printf("Результат: ");
            switch (choice) {
                case '1': printf(is_subset(A, sizeA, B, sizeB) ? "Да" : "Нет"); break;
                case '2': printf(is_subset(B, sizeB, A, sizeA) ? "Да" : "Нет"); break;
                case '3': union_sets(A, sizeA, B, sizeB, result, &sizeR); print_set(result, sizeR); break;
                case '4': intersection_sets(A, sizeA, B, sizeB, result, &sizeR); print_set(result, sizeR); break;
                case '5': difference_sets(A, sizeA, B, sizeB, result, &sizeR); print_set(result, sizeR); break;
                case '6': difference_sets(B, sizeB, A, sizeA, result, &sizeR); print_set(result, sizeR); break;
                case '7': symmetric_difference(A, sizeA, B, sizeB, result, &sizeR); print_set(result, sizeR); break;
                default: printf("Неверный выбор.");
            }
            printf("\n");
        }
    }
    return 0;
}
