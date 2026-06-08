#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 500
#define MAX_WORD_LENGTH 50

int main() {
    char input_string[MAX_LENGTH];
    char prefix[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i = 0, j = 0;

    printf("Введите слова, разделенные запятой: ");
    fgets(input_string, sizeof(input_string), stdin);

    printf("Введите приставку: ");
    fgets(prefix, sizeof(prefix), stdin);

    // Удаление символа новой строки из приставки
    prefix[strcspn(prefix, "\n")] = '\0';

    // Обработка строки и вывод слов с заданной приставкой
    printf("Слова с приставкой '%s':\n", prefix);
    
    while (1) {
        // Сбрасываем индекс для нового слова
        j = 0; 
        // Считываем слово до запятой или конца строки
        while (input_string[i] != ',' && input_string[i] != '\0' ) {
            word[j] = input_string[i];
            j++;
            i++;
        }
        word[j] = '\0'; // Завершаем строку

        // Если слово не пустое и начинается с заданной приставки, выводим его
        if (j > 0 && strncmp(word, prefix, strlen(prefix)) == 0) {
            printf("%s\n", word);
        }

        // Если достигнут конец строки, выходим из цикла
        if (input_string[i] == '\0' && input_string[i] == '\n') {
            break;
        }
        // Пропускаем запятую
        i++;
    }

    return 0;
}







// #include <stdio.h>
// #include <string.h>

// #define N 500
// #define M 100
// #define Length 50

// int main() {
//     char input_string[N];//Вводимый массив
//     char words[M][Length]; //Количество уникальный слов , без повторений/Длина каждого слова
//     int count[M] = {0}; //Количество повторений
//     int unic_words = 0;
//     int i = 0;
//     int j = 0;

//     printf("Введите слова, разделенные запятой: ");
//     fgets(input_string, sizeof(input_string), stdin);

//     input_string[strcspn(input_string, "\n")] = '\0'; //Замена табуляции на закрывающий терминант
 
//     while (1) {
//         int j = 0;
//         while (input_string[i] != ',' && input_string[i] != '\0') {
//             if (input_string[i] != ' ') { 
//                 words[unic_words][j] = input_string[i];
//             }
//             j++;
//             i++;
//         }
//         words[unic_words][j] = '\0'; // Завершаем строку

//         if (j > 0) {
//             int found = 0;
//             for (int k = 0; k < unic_words; k++) {
//                 if (strcmp(words[k], words[unic_words]) == 0) {
//                     count[k]++;
//                     found = 1;
//                     break;
//                 }
//             }

//             if (!found) {              // Если слово не найдено, добавляем его в массив
//                 count[unic_words] = 1;
//                 unic_words++;
//             }
//         }
//         if (input_string[i] == '\0') {
//         break;
//         }
//         i++;
//     }

//     // Вывод результатов
//     printf("Количество повторений каждого слова:\n");
//     for (int k = 0; k < unic_words; k++) {
//         printf("%s: %d\n", words[k], count[k]);
//     }

//     return 0;

// } 





#include <stdio.h>
#include <string.h>

#define L 1000
#define M 100

int main() {
    char input[L];
    char names[M][L];
    int name_count = 0;
    int i = 0, j = 0, k = 0;

    printf("Введите фамилии, разделенные запятой: ");
    fgets(input,sizeof(input),stdin);

    while (input[i] != '\0') {
        if (input[i] == ',') {
            names[name_count][j] = '\0'; 
            name_count++;
            j = 0;
        } 
        else {
            names[name_count][j++] = input[i]; 
        }
        i++;
    }

    names[name_count][j] = '\0';
    name_count++;

    for (i = 0; i < name_count - 1; i++) {              // Сортировка 
        for (j = i + 1; j < name_count; j++) {
            if (strcmp(names[i], names[j]) > 0) {       // Меняем местами, если они не в порядке Алфавита
                char temp[L];
                strcpy(temp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], temp);
            }
        }
    }

    printf("Отсортированные фамилии:\n");
    for (i = 0; i < name_count; i++) {
        printf("%s\n", names[i]);
    }

    return 0;
}

























