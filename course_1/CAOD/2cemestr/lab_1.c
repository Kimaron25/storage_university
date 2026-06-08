#include <stdio.h>
#include <stdlib.h>

typedef struct Vertex {
  int data;
  struct Vertex* left;
  struct Vertex* right;
} Vertex;

typedef int (*Sum_length)(Vertex*, int);

void ObhodUp_Down(Vertex* p) {
  if (p != NULL) {
    printf("%d  ", p->data);
    ObhodUp_Down(p->left);
    ObhodUp_Down(p->right);
  }
}
void ObhodUp(Vertex* p) {
  if (p != NULL) {
    ObhodUp(p->left);
    ObhodUp(p->right);
    printf("%d  ", p->data);
  }
}
void ObhodLeftOnRight(Vertex* p) {
  if (p != NULL) {
    ObhodLeftOnRight(p->left);
    printf("%d  ", p->data);
    ObhodLeftOnRight(p->right);
  }
}

int size(Vertex* p) {
  int n;
  if (p == NULL) {
    n = 0;
  } else {
    n = 1 + size(p->left) + size(p->right);
  }
  return n;
}

int sum(Vertex* p) {
  int s;
  if (p == NULL) {
    s = 0;
  } else {
    s = p->data + sum(p->left) + sum(p->right);
  }
  return s;
}

int maximum(int a, int b) {
  if (a > b)
    return a;
  else
    return b;
}
int hight(Vertex* p) {
  int h;
  if (p == NULL) {
    h = 0;
  } else {
    h = 1 + maximum(hight(p->left), hight(p->right));
  }
  return h;
}

int Sum_length_way(Vertex* p, int L) {
  int s;
  if (p == NULL) {
    s = 0;
  } else {
    s = L + Sum_length_way(p->left, L + 1) + Sum_length_way(p->right, L + 1);
  }
  return s;
}

float avarage_height(Vertex* p) {
  float h;
  return h = (float)Sum_length_way(p, 1) / size(p);
}

int main() {
  Vertex* root;
  root = (Vertex*)malloc(sizeof(Vertex));
  root->data = 1;
  root->left = (Vertex*)malloc(sizeof(Vertex));
  root->left->data = 2;
  root->left->right = NULL;
  root->left->left = NULL;
  root->right = (Vertex*)malloc(sizeof(Vertex));
  root->right->data = 3;
  root->right->left = (Vertex*)malloc(sizeof(Vertex));
  root->right->left->data = 4;
  root->right->left->left = NULL;
  root->right->left->right = NULL;
  root->right->right = (Vertex*)malloc(sizeof(Vertex));
  root->right->right->data = 5;
  root->right->right->left = (Vertex*)malloc(sizeof(Vertex));
  root->right->right->left->data = 6;
  root->right->right->left->left = NULL;
  root->right->right->left->right = NULL;

  root->right->right->right = (Vertex*)malloc(sizeof(Vertex));
  root->right->right->right->data = 7;

  root->right->right->right->left = (Vertex*)malloc(sizeof(Vertex));
  root->right->right->right->left->data = 8;
  root->right->right->right->left->left = NULL;
  root->right->right->right->left->right = NULL;
  root->right->right->right->right = (Vertex*)malloc(sizeof(Vertex));
  root->right->right->right->right->data = 9;
  root->right->right->right->right->left = NULL;
  root->right->right->right->right->right = NULL;

  printf("   | Задания по построению двоичного дерева и обходам дерева |\n");
  printf("\nCверху вниз:   ");
  ObhodUp_Down(root);
  printf("\n");
  printf("Cлева направо: ");
  ObhodLeftOnRight(root);
  printf("\n");
  printf("Cнизу вверх:   ");
  ObhodUp(root);
  printf("\n");
  printf("\nРазмер :           %d", size(root));
  printf("\nконтрольная сумма: %d", sum(root));
  printf("\nВысота :           %d", hight(root));
  printf("\nCредняя высота:    %.2f", avarage_height(root));
  return 0;
}
