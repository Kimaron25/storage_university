#include <stdio.h>
#include <string.h>

int main() {
    FILE* f1;
    int i, j = 0, n = 0;
    char st[80], m[200][40];
    FILE* M;
    M=fopen("krutoy_file.txt","w");


    f1 = fopen("a.txt", "r");
    if (!f1) {
        printf("Не удалось открыть файл.\n");
        return 1;
    }

    while (fgets(st, sizeof(st), f1)) {
        for (i = 0; i < (int)strlen(st); i++) {
            if (st[i] == '\r') st[i] = '\n';
        }

        for (i = 0; i < (int)strlen(st); i++) {
            if (st[i] != ' ' && st[i] != '\n')
                m[n][j++] = st[i];
            if ((st[i + 1] == ' ' || st[i + 1] == '\n' || st[i + 1] == '\0') && st[i] != ' ') {
                m[n][j] = 0; 
                n++;
                j = 0;
            }
        }
    }
    fclose(f1);

    printf("Слова до сортировки:\n");
    for (i = 0; i < n; i++) {
        printf("%s\n", m[i]);
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(m[i], m[j]) > 0) {
                char temp[400];
                strcpy(temp, m[i]);
                strcpy(m[i], m[j]);
                strcpy(m[j], temp);
            }
        }
    }

    printf("\nСлова после сортировки:\n");
    for (i = 0; i < n; i++) {
        puts(m[i]);
    }

    for(int i=0;i<n;i++){
        fprintf(M,"%s\n",m[i]);
    }
    fclose(M);


    return 0;
}