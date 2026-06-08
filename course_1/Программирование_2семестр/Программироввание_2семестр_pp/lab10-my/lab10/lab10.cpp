#include <stdio.h>
#include <string.h>
int main() {
    FILE* f1;
    int i, j = 0, n = 0; char st[80], m[200][40];
    f1 = fopen("a.txt", "r");
    while (fgets(st, 80, f1)) {
        for (i = 0; i < strlen(st); i++) {
            if (st[i] != ' ' && st[i] != '\n')  m[n][j++] = st[i];
            if ((st[i + 1] == ' ' || st[i + 1] == '\n') && st[i] != ' ') { m[n][j] = 0; n++; j = 0; }
        }
    }
    fclose(f1);
    for (i = 0; i < n; i++) puts(m[i]);
}

