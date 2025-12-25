#include <stdio.h>
struct spis {
    char data[80];
    spis* next;
} *head, * p;
int main() {
    int flag;
    head = new spis; head->next = NULL;
    do {
        p = new spis;
        scanf("%s", p->data);
        p->next = head->next;
        head->next = p;
        printf("добавить еще элемент? 1/0 ");   
        scanf("%d", &flag);
    } while (flag);
    for (p = head->next; p; p = p->next)
        printf("%s\n", p->data);
}
