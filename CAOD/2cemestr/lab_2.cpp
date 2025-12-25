
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

void Poisk_ver(Vertex* p, int X) {
  while (p != NULL) {
    if (X < p->data) {
      p = p->left;
    } else if (X > p->data) {
      p = p->right;
    } else {
      break;
    }
  }
  if (p != NULL) {
    printf("Вершина найдена по адресу p: %p", (void*)p);
  } else {
    printf("Вершины нет");
  }
}

Vertex* ISDP(int* A, int L, int R) {
  if (L > R)
    return NULL;
  else {
    double m;
    m = ceil(L + R) / 2;
    Vertex* p = (Vertex*)malloc(sizeof(Vertex));
    p->data = A[(int)m];
    p->left = ISDP(A, L, (int)m - 1);
    p->right = ISDP(A, (int)m + 1, R);
    return p;
  }
}
void add_in_tree(int* D, Vertex* Root) {
  Vertex** p = &Root;
  while (*p != NULL) {
    if (*D < (*p)->data)
      p = &((*p)->left);
    else if (*D > (*p)->data)
      p = &((*p)->right);
    else {
      break;
    }
  }
  if (*p == NULL) {
    (*p) = (Vertex*)malloc(sizeof(Vertex));
    (*p)->data = *D;
    (*p)->left = NULL;
    (*p)->right = NULL;
  }
}

void FillInc(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = i + 1;
  }
}

void PrintMath(int A[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", A[i]);
  }
  printf("\n");
}

void FillRand(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = rand();
  }
}

// void print_tree(Vertex* root, int level, int is_left, int* left_profile,
//                 int* right_profile, int depth) {
//   if (root == NULL) return;

//   // Рекурсивно обрабатываем правого потомка
//   print_tree(root->right, level + 1, 0, left_profile, right_profile, depth);

//   // Выводим отступы и узел
//   for (int i = 0; i < level - 1; i++) {
//     if (left_profile[i] && right_profile[i]) {
//       printf("    ");
//     } else if (left_profile[i]) {
//       printf("│   ");
//     } else if (right_profile[i]) {
//       printf("    ");
//     } else {
//       printf("    ");
//     }
//   }

//   if (level > 0) {
//     if (is_left) {
//       printf("└── ");
//     } else {
//       printf("┌── ");
//     }
//   }

//   printf("%d\n", root->data);

//   // Обновляем профили для связей
//   if (level < depth) {
//     if (is_left) {
//       left_profile[level] = 1;
//     } else {
//       right_profile[level] = 1;
//     }
//   }

//   // Рекурсивно обрабатываем левого потомка
//   print_tree(root->left, level + 1, 1, left_profile, right_profile, depth);
// }

// // НОВАЯ ФУНКЦИЯ: Графическое отображение дерева
// void display_tree(Vertex* root) {
//   if (root == NULL) {
//     printf("Дерево пусто!\n");
//     return;
//   }

//   int tree_depth = hight(root);
//   int* left_profile = (int*)calloc(tree_depth, sizeof(int));
//   int* right_profile = (int*)calloc(tree_depth, sizeof(int));

//   printf("\n════════════════════════════════════════\n");
//   printf("        ГРАФИЧЕСКОЕ ОТОБРАЖЕНИЕ ДЕРЕВА\n");
//   printf("════════════════════════════════════════\n\n");

//   print_tree(root, 0, 0, left_profile, right_profile, tree_depth);

//   printf("\n════════════════════════════════════════\n");

//   free(left_profile);
//   free(right_profile);
// }

int main() {
  srand(time(NULL));
  int* A = (int*)malloc(100 * sizeof(int));
  FillInc(A, 100);
  // PrintMath(A, 100);
  Vertex* root = ISDP(A, 0, 99);
  printf("Cлева направо: \n");
  ObhodLeftOnRight(root);
  // printf("\nИдеально сбалансированное дерево:\n");
  // display_tree(root);
  // printf("   | Задания по построению двоичного дерева и обходам дерева
  // |\n"); printf("\nCверху вниз:   "); Obhod1(root); printf("\n");
  // printf("Cлева направо: ");
  // Obhod3(root);
  // printf("\n");
  // printf("Cнизу вверх:   ");
  // Obhod2(root);
  // printf("\n");
  printf("\n");
  printf("\nРазмер :           %d", size(root));
  printf("\nконтрольная сумма: %d", sum(root));
  printf("\nВысота :           %d", hight(root));
  printf("\nCредняя высота:    %.2f", avarage_height(root));

  // printf("\n Вершина 9 : ");
  // Poisk_ver(root, 9);
  return 0;
}
