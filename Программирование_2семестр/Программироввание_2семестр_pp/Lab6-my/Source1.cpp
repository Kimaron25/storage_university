#include <iostream>
using namespace std;

struct spis {
    char data[80];
    spis* next;
};

int main() {
    int flag;
    spis* head = new spis;
    spis* p;
    head->next = nullptr;

    do {
        p = new spis;
        cin >> p->data;
        p->next = head->next;
        head->next = p;
        cout << "добавить еще элемент? 1/0 ";
        cin >> flag;
    } while (flag);

    for (p = head->next; p; p = p->next)
        cout << p->data << endl;

    return 0;
}
