#include <stdio.h>
#include <string.h>
 #define N 1000
#define M 100

int main() {
    char input[N];
    char prefix[N];
    char words[M][N];
    int word_count = 0;

    printf("INPUT WORDS: ");
    fgets(input, sizeof(input), stdin);

    input[strlen(input) - 1] = '\0';

    printf("Input prefix: ");
    fgets(prefix, sizeof(prefix), stdin);

    prefix[strlen(prefix) - 1] = '\0';

    char *start = input;
    char *comma;
    while ((comma = strchr(start, ',')) != NULL) {
        strncpy(words[word_count], start, comma - start);
        words[word_count][comma - start] = '\0'; 
        word_count++;
        start = comma + 1; 
    }

    strcpy(words[word_count], start);
    word_count++;

    printf("Word with prefix \"%s\":\n", prefix);
    for (int i = 0; i < word_count; i++) {
        if (strncmp(words[i], prefix, strlen(prefix)) == 0) {
            printf("%s\n", words[i]);
        }
    }

    return 0;
}




// #include <stdio.h>
// #include <string.h>

// #define N 1000
// #define M 100

// int main() {
//     char input[N];
//     char words[M][N];  
//     int word_count[M] = {0};    
//     int unique_words = 0;               

//     printf("Input Text: ");
//     gets(input);

//     char *start = input;
//     char *delimiter;
//     while ((delimiter = strchr(start, ' ')) != NULL || (delimiter = strchr(start, ',')) != NULL) {
//         int length = delimiter - start;
//         if (length > 0) {

//             strncpy(words[unique_words], start, length);
//             words[unique_words][length] = '\0';
            
//             int found = 0;
//             for (int i = 0; i < unique_words; i++) {
//                 if (strcmp(words[i], words[unique_words]) == 0) {
//                     word_count[i]++;
//                     found = 1;
//                     break;
//                 }
//             }

//             if (!found) {
//                 word_count[unique_words] = 1;
//                 unique_words++;
//             }
//         }
//         start = delimiter + 1;
//     }

//     if (strlen(start) > 0) {
//         strcpy(words[unique_words], start);
//         int found = 0;
//         for (int i = 0; i < unique_words; i++) {
//             if (strcmp(words[i], start) == 0) {
//                 word_count[i]++;
//                 found = 1;
//                 break;
//             }
//         }
//         if (!found) {
//             word_count[unique_words] = 1;
//             unique_words++;
//         }
//     }

//     printf("Number of repetitions:\n");
//     for (int i = 0; i < unique_words; i++) {
//         printf("%s: %d\n", words[i], word_count[i]);
//     }

//     return 0;
// }






// #include <stdio.h>
// #include <string.h>

// #define MAX_LENGTH 1000
// #define MAX_NAMES 100

// int main() {
//     char input[MAX_LENGTH];
//     char names[MAX_NAMES][MAX_LENGTH];
//     int name_count = 0;

//     printf("Input Surname: ");
//     gets(input);

//     char *start = input;
//     char *comma;
//     while ((comma = strchr(start, ',')) != NULL) {
//         strncpy(names[name_count], start, comma - start);
//         names[name_count][comma - start] = '\0'; 
//         name_count++;
//         start = comma + 1; 
//     }

//     strcpy(names[name_count], start);
//     name_count++;

//     for (int i = 0; i < name_count - 1; i++) {
//         for (int j = i + 1; j < name_count; j++) {
//             if (strcmp(names[i], names[j]) > 0) {
//                 char temp[MAX_LENGTH];
//                 strcpy(temp, names[i]);
//                 strcpy(names[i], names[j]);
//                 strcpy(names[j], temp);
//             }
//         }
//     }

//     printf("Sorted surnames:\n");
//     for (int i = 0; i < name_count; i++) {
//         printf("%s\n", names[i]);
//     }

//     return 0;
// }