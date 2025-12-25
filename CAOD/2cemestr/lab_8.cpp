
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Vertex {
  int data;
  int value;
  struct Vertex* left;
  struct Vertex* right;
} Vertex;

typedef struct inf {
  int size;
  int sum;
  int hight;
  double avarage_height;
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
    "|     ДОП     |     %-6d  |      %-10d   |    %-2d    |         %.2lf         |\n",
    A[0].size, A[0].sum, A[0].hight, A[0].avarage_height
    );
  printf(
    "|_________________________________________________________________________________|\n"
    );
}
// clang-format on

void ObhodUp_Down(Vertex* p) {
  if (p != NULL) {
    printf("%d  ", p->value);
    ObhodUp_Down(p->left);
    ObhodUp_Down(p->right);
  }
}
void ObhodUp(Vertex* p) {
  if (p != NULL) {
    ObhodUp(p->left);
    ObhodUp(p->right);
    printf("%d  ", p->value);
  }
}
void ObhodLeftOnRight(Vertex* p) {
  if (p != NULL) {
    ObhodLeftOnRight(p->left);
    printf("%d  ", p->value);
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

int sum(Vertex* p) {
  int s;
  if (p == NULL) {
    s = 0;
  } else {
    s = p->value + sum(p->left) + sum(p->right);
  }
  return s;
}

// Рекурсивная функция для подсчёта взвешенной высоты
void compute_weighted_height(Vertex* p, int* W, int level, double* weighted_sum,
                             double* total_weight) {
  if (p == NULL) return;

  *weighted_sum += W[p->data] * level;  // W_i * h_i
  *total_weight += W[p->data];          // суммируем веса

  compute_weighted_height(p->left, W, level + 1, weighted_sum, total_weight);
  compute_weighted_height(p->right, W, level + 1, weighted_sum, total_weight);
}

// Основная функция вычисления средневзвешенной высоты
double average_weighted_height(Vertex* root, int* W) {
  double weighted_sum = 0;
  double total_weight = 0;

  compute_weighted_height(root, W, 1, &weighted_sum, &total_weight);

  if (total_weight == 0) return 0;  // защита от деления на ноль
  return weighted_sum / total_weight;
}

void weighted_height(Vertex* p, int* W, int curr_level, float* num,
                     float* denom) {
  if (p == NULL) return;
  *num += W[p->data] *
          curr_level;    // учитываем вес текущей вершины и ее уровень/высоту
  *denom += W[p->data];  // общий вес
  weighted_height(p->left, W, curr_level + 1, num, denom);
  weighted_height(p->right, W, curr_level + 1, num, denom);
}

float calculate_weighted_height(Vertex* root, int* weights, int level) {
  if (root == NULL) return 0;

  // Предполагаем, что root->data содержит ИНДЕКС вершины в массиве weights
  float current = weights[root->data] * level;
  float left = calculate_weighted_height(root->left, weights, level + 1);
  float right = calculate_weighted_height(root->right, weights, level + 1);

  return current + left + right;
}

float total_weight(Vertex* root, int* weights) {
  if (root == NULL) return 0;
  return weights[root->data] + total_weight(root->left, weights) +
         total_weight(root->right, weights);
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

void add_int_tree_rec(int D, int k, Vertex*& p) {
  if (p == NULL) {
    p = (Vertex*)malloc(sizeof(Vertex));
    p->data = D;
    p->value = k;
    p->left = NULL;
    p->right = NULL;
  } else if (D <= p->data) {
    add_int_tree_rec(D, k, p->left);
  } else if (D >= p->data) {
    add_int_tree_rec(D, k, p->right);
  } else {
    // printf("Вершина %d уже есть в дереве", D);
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

void FillRand1_100(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = rand() % 100 + 1;
  }
}

void FillRand(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = rand() % 100 + 1;
  }
}

void AW_array(int** AW, int* W, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      AW[i][j] = AW[i][j - 1] + W[j];
    }
  }
}

void AP_AR(int** AW, int** AP, int** AR, int n) {
  for (int i = 0; i < n - 1; i++) {
    int j = i + 1;
    AP[i][j] = AW[i][j];
    AR[i][j] = j;
  }
  for (int h = 2; h < n; h++) {
    for (int i = 0; i < n - h; i++) {
      int j = i + h;
      int m = AR[i][j - 1];
      int min = AP[i][m - 1] + AP[m][j];
      for (int k = m + 1; k <= AR[i + 1][j]; k++) {
        int x = AP[i][k - 1] + AP[k][j];
        if (x < min) {
          m = k;
          min = x;
        }
      }
      AP[i][j] = min + AW[i][j];
      AR[i][j] = m;
    }
  }
}

void CreateTree(int L, int R, int* V, int** AR, Vertex** root) {
  if (L < R) {
    int k = AR[L][R];
    add_int_tree_rec(k, V[k], *root);  // <-- вместо V[k], вставляем индекс
    CreateTree(L, k - 1, V, AR, root);
    CreateTree(k, R, V, AR, root);
  }
}

void PrintMatrix(int** AW, int n) {
  printf("Матрица AW:\n");
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (j >= i) {
        printf("%6d ", AW[i][j]);  // выводим только有意义ные элементы
      } else {
        printf("%6s ", "-");  // для нижней треугольной части ставим прочерк
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  Vertex* root = NULL;
  inf* array = (inf*)malloc(sizeof(inf));
  int* V = (int*)malloc(101 * sizeof(int));
  int* W = (int*)malloc(101 * sizeof(int));
  int** AW = (int**)calloc(101, sizeof(int*));
  int** AP = (int**)calloc(101, sizeof(int*));
  int** AR = (int**)calloc(101, sizeof(int*));
  for (int i = 0; i < 101; i++) {
    AP[i] = (int*)calloc(101, sizeof(int));
    AW[i] = (int*)calloc(101, sizeof(int));
    AR[i] = (int*)calloc(101, sizeof(int));
  }

  FillRand1_100(W, 101);
  AW_array(AW, W, 101);
  AP_AR(AW, AP, AR, 101);

  FillRand(V, 101);
  QuickSort(V, 0, 101);

  CreateTree(0, 100, V, AR, &root);
  ObhodLeftOnRight(root);

  printf("\n");
  double h_sred = average_weighted_height(root, W);
  printf("\nСредневзвешенная высота (по дереву): %.6lf\n", h_sred);
  printf("AP/AW (из матриц): \t\t     %.6lf\n",
         (double)AP[0][100] / (double)AW[0][100]);

  array[0] = {size(root), sum(root), hight(root), h_sred};

  table_inf(array);
  free(V);
  free(AW);
  free(W);
  free(array);
  free(root);
  free(AP);
  free(AR);

  return 0;
}
