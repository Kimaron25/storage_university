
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

typedef struct inf {
  int size;
  int sum;
  int hight;
  float avarage_height;
} inf;

typedef int (*Sum_length)(Vertex*, int);

// clang-format off
void table_inf(inf* A){
  printf(
    " _________________________________________________________________________________\n"
    "|   n = 100   |   Размер    | Контрольная сумма |  Высота  |    Средняя высота    |\n"
    "|_____________|_____________|___________________|__________|______________________|\n"
  );
  printf(
    "|    ИСДП     |     %-6d  |      %-10d   |    %-2d    |         %.2f         |\n",
    A[0].size, A[0].sum, A[0].hight, A[0].avarage_height
    );
  for(int i = 1; i<3; i++){
    printf(
    "|    СДП %-3d  |     %-6d  |      %-10d   |    %-2d    |         %.2f         |\n",
        i,A[i].size, A[i].sum, A[i].hight, A[i].avarage_height
    );

  }
  printf(
    "|_________________________________________________________________________________|\n"
    );
}
// clang-format on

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
void add_in_tree(int D, Vertex** Root) {
  Vertex** p = Root;
  while (*p != NULL) {
    if (D < (*p)->data) {
      p = &((*p)->left);
    }

    else if (D > (*p)->data) {
      p = &((*p)->right);
    }

    else {
      return;
    }
  }
  if (*p == NULL) {
    (*p) = (Vertex*)malloc(sizeof(Vertex));
    (*p)->data = D;
    (*p)->left = NULL;
    (*p)->right = NULL;
  }
}

void add_int_tree_rec(int D, Vertex*& p) {
  if (p == NULL) {
    p = (Vertex*)malloc(sizeof(Vertex));
    p->data = D;
    p->left = NULL;
    p->right = NULL;
  } else if (D < p->data) {
    add_int_tree_rec(D, p->left);
  } else if (D > p->data) {
    add_int_tree_rec(D, p->right);
  } else {
    printf("Вершина %d уже есть в дереве", D);
  }
}

int QuickSort(int a[], int l, int r) {
  int i = l, j = r;
  int x = a[l];

  while (i <= j) {
    while (a[i] < x) {
      i++;
    }
    while (a[j] > x) {
      j--;
    }
    if (i <= j) {
      int temp = a[i];
      a[i] = a[j];
      a[j] = temp;
      i++;
      j--;
    }
  }

  if (l < j) QuickSort(a, l, j);
  if (i < r) QuickSort(a, i, r);

  return 0;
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

void del_ver(int D, Vertex** Root) {
  Vertex** p = Root;
  Vertex *r, *S;
  while (*p != NULL) {
    if (D < (*p)->data) {
      p = &((*p)->left);
    } else if (D > ((*p)->data)) {
      p = &((*p)->right);
    } else {
      // printf("Данные есть в вершине");
      break;
    }
  }
  if (*p != NULL) {
    Vertex* q = *p;
    if (q->left == NULL) {
      *p = q->right;
    } else if (q->right == NULL) {
      *p = q->left;
    } else {
      r = q->left;
      S = q;
      if (r->right == NULL) {
        r->right = q->right;
        *p = r;
      } else {
        while (r->right != NULL) {
          S = r;
          r = r->right;
        }
        S->right = r->left;
        r->left = q->left;
        r->right = q->right;
        *p = r;
      }
    }

    free(q);
  }
}

int main() {
  srand(time(NULL));

  Vertex** array_roots = (Vertex**)malloc(3 * sizeof(Vertex*));
  for (int i = 0; i < 3; i++) {
    array_roots[i] = NULL;
  }
  inf* array = (inf*)malloc(3 * sizeof(inf));
  int* A = (int*)malloc(10 * sizeof(int));

  FillInc(A, 10);

  for (int i = 0; i < 10; i++) {
    add_in_tree(A[i], &array_roots[2]);
  }
  for (int i = 0; i < 10; i++) {
    add_int_tree_rec(A[i], array_roots[1]);
  }
  QuickSort(A, 0, 9);
  array_roots[0] = ISDP(A, 0, 9);

  // printf("Добавление вершин рукурсивно :\n");
  // ObhodLeftOnRight(array_roots[1]);
  printf("\n\n\n");
  printf("Добавление вершин с двойной косвенностью :\n");
  // ObhodLeftOnRight(array_roots[2]);
  printf("\n\n\n");
  // del_ver(10, &array_roots[2]);
  // ObhodLeftOnRight(array_roots[2]);
  int D;
  while (array_roots[2] != NULL) {
    ObhodLeftOnRight(array_roots[2]);
    printf("\n");
    scanf("%d", &D);
    del_ver(D, &array_roots[2]);
  }

  // for (int i = 0; i < 3; i++) {
  //   array[i] = {size(array_roots[i]), sum(array_roots[i]),
  //               hight(array_roots[i]), avarage_height(array_roots[i])};
  // }

  // table_inf(array);

  return 0;
}
