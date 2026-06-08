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

typedef struct Vi_Wi {
  int Vi;
  int Wi;
} Vi_Wi;

typedef int (*Sum_length)(Vertex*, int);

void table_inf(inf* A) {
  printf(
      " _______________________________________________________________________"
      "__________\n"
      "|   n = 100   |   Размер    | Контрольная сумма |  Высота  |    Средняя "
      "высота    |\n"
      "|_____________|_____________|___________________|__________|____________"
      "__________|\n");
  printf(
      "|     ДОП     |     %-6d  |      %-10d   |    %-2d    |         %.2lf   "
      "      |\n",
      A[0].size, A[0].sum, A[0].hight, A[0].avarage_height);
  printf(
      "|     А1      |     %-6d  |      %-10d   |    %-2d    |         %.2lf   "
      "      |\n",
      A[1].size, A[1].sum, A[1].hight, A[1].avarage_height);
  printf(
      "|     А2      |     %-6d  |      %-10d   |    %-2d    |         %.2lf   "
      "      |\n",
      A[2].size, A[2].sum, A[2].hight, A[2].avarage_height);
  printf(
      "|_______________________________________________________________________"
      "__________|\n");
}

void ObhodUp_DownDOP(Vertex* p) {
  if (p != NULL) {
    printf("%d  ", p->value);
    ObhodUp_DownDOP(p->left);
    ObhodUp_DownDOP(p->right);
  }
}
void ObhodUpDOP(Vertex* p) {
  if (p != NULL) {
    ObhodUpDOP(p->left);
    ObhodUpDOP(p->right);
    printf("%d  ", p->value);
  }
}
void ObhodLeftOnRightDOP(Vertex* p) {
  if (p != NULL) {
    ObhodLeftOnRightDOP(p->left);
    printf("%d  ", p->value);
    ObhodLeftOnRightDOP(p->right);
  }
}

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

int sumDOP(Vertex* p) {
  int s;
  if (p == NULL) {
    s = 0;
  } else {
    s = p->value + sumDOP(p->left) + sumDOP(p->right);
  }
  return s;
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

void compute_weighted_height(Vertex* p, int* W, int level, double* weighted_sum,
                             double* total_weight) {
  if (p == NULL) return;

  *weighted_sum += W[p->data] * level;
  *total_weight += W[p->data];

  compute_weighted_height(p->left, W, level + 1, weighted_sum, total_weight);
  compute_weighted_height(p->right, W, level + 1, weighted_sum, total_weight);
}

double average_weighted_height(Vertex* root, int* W) {
  double weighted_sum = 0;
  double total_weight = 0;

  compute_weighted_height(root, W, 1, &weighted_sum, &total_weight);

  if (total_weight == 0) return 0;
  return weighted_sum / total_weight;
}

void weighted_height(Vertex* p, int* W, int curr_level, float* num,
                     float* denom) {
  if (p == NULL) return;
  *num += W[p->data] * curr_level;
  *denom += W[p->data];
  weighted_height(p->left, W, curr_level + 1, num, denom);
  weighted_height(p->right, W, curr_level + 1, num, denom);
}

float calculate_weighted_height(Vertex* root, int* weights, int level) {
  if (root == NULL) return 0;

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

void add_int_tree_rec(int D, int k, Vertex** p) {
  if (*p == NULL) {
    *p = (Vertex*)malloc(sizeof(Vertex));
    (*p)->data = D;
    (*p)->value = k;
    (*p)->left = NULL;
    (*p)->right = NULL;
  } else if (D <= (*p)->data) {
    add_int_tree_rec(D, k, &((*p)->left));
  } else if (D >= (*p)->data) {
    add_int_tree_rec(D, k, &((*p)->right));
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

int QuickSort_dec(int* a, int* b, int l, int r) {
  int i = l, j = r;
  int x = a[l];

  while (i <= j) {
    while (a[i] > x) {
      i++;
    }
    while (a[j] < x) {
      j--;
    }
    if (i <= j) {
      int temp1 = a[i];
      int temp2 = b[i];
      a[i] = a[j];
      b[i] = b[j];
      a[j] = temp1;
      b[j] = temp2;
      i++;
      j--;
    }
  }

  if (l < j) QuickSort_dec(a, b, l, j);
  if (i < r) QuickSort_dec(a, b, i, r);

  return 0;
}

int QuickSort_inc(int* a, int* b, int l, int r) {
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
      int temp1 = a[i];
      int temp2 = b[i];
      a[i] = a[j];
      b[i] = b[j];
      a[j] = temp1;
      b[j] = temp2;
      i++;
      j--;
    }
  }

  if (l < j) QuickSort_inc(a, b, l, j);
  if (i < r) QuickSort_inc(a, b, i, r);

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
    add_int_tree_rec(k, V[k], root);
    CreateTree(L, k - 1, V, AR, root);
    CreateTree(k, R, V, AR, root);
  }
}

void PrintMatrix(int** AW, int n) {
  printf("Матрица AW:\n");
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (j >= i) {
        printf("%6d ", AW[i][j]);
      } else {
        printf("%6s ", "-");
      }
    }
    printf("\n");
  }
}

void A1(Vertex** p, int* V, int* W, int n) {
  // Создаем временные массивы для сортировки
  int* temp_V = (int*)malloc((n + 1) * sizeof(int));
  int* temp_W = (int*)malloc((n + 1) * sizeof(int));

  // Копируем исходные данные
  for (int i = 0; i <= n; i++) {
    temp_V[i] = V[i];
    temp_W[i] = W[i];
  }

  // Сортируем по убыванию весов
  QuickSort_dec(temp_W, temp_V, 0, n);

  // Строим дерево
  for (int i = 0; i <= n; i++) {
    add_int_tree_rec(temp_V[i], 0, p);
  }

  free(temp_V);
  free(temp_W);
}

void A2_recursive(Vertex** p, int* V, int* W, int L, int R) {
  if (L > R) return;

  // Создаем временные массивы для текущего сегмента
  int size = R - L + 1;
  int* temp_V = (int*)malloc(size * sizeof(int));
  int* temp_W = (int*)malloc(size * sizeof(int));

  // Копируем данные
  for (int i = 0; i < size; i++) {
    temp_V[i] = V[L + i];
    temp_W[i] = W[L + i];
  }

  // Сортируем по возрастанию V
  QuickSort_inc(temp_V, temp_W, 0, size - 1);

  // Вычисляем общий вес
  int total_weight = 0;
  for (int i = 0; i < size; i++) {
    total_weight += temp_W[i];
  }

  // Находим медиану по весам
  int sum = 0;
  int pivot_index = 0;
  for (int i = 0; i < size; i++) {
    if (sum < total_weight / 2 && sum + temp_W[i] >= total_weight / 2) {
      pivot_index = i;
      break;
    }
    sum += temp_W[i];
  }

  // Добавляем медианную вершину
  add_int_tree_rec(temp_V[pivot_index], 0, p);

  // Рекурсивно строим левое и правое поддеревья
  if (pivot_index > 0) {
    A2_recursive(p, temp_V, temp_W, 0, pivot_index - 1);
  }
  if (pivot_index < size - 1) {
    A2_recursive(p, temp_V, temp_W, pivot_index + 1, size - 1);
  }

  free(temp_V);
  free(temp_W);
}

void A2(Vertex** p, int* V, int* W, int n) { A2_recursive(p, V, W, 0, n); }

int main() {
  srand(time(NULL));

  Vertex** root = (Vertex**)malloc(3 * sizeof(Vertex*));
  for (int i = 0; i < 3; i++) {
    root[i] = NULL;
  }
  inf* array = (inf*)malloc(3 * sizeof(inf));

  // Исправлено: V - 101 элемент (0..100), W - 101 элемент (0..100)
  int* V = (int*)malloc(101 * sizeof(int));
  int* W = (int*)malloc(101 * sizeof(int));
  int* V2 = (int*)malloc(101 * sizeof(int));
  int* W2 = (int*)malloc(101 * sizeof(int));
  int* V3 = (int*)malloc(101 * sizeof(int));
  int* W3 = (int*)malloc(101 * sizeof(int));

  int** AW = (int**)calloc(101, sizeof(int*));
  int** AP = (int**)calloc(101, sizeof(int*));
  int** AR = (int**)calloc(101, sizeof(int*));
  for (int i = 0; i < 101; i++) {
    AP[i] = (int*)calloc(101, sizeof(int));
    AW[i] = (int*)calloc(101, sizeof(int));
    AR[i] = (int*)calloc(101, sizeof(int));
  }

  // Заполняем W (101 элемент)
  FillRand1_100(W, 101);
  memcpy(W2, W, 101 * sizeof(int));
  memcpy(W3, W, 101 * sizeof(int));

  // Заполняем V (101 элемент)
  FillRand(V, 101);
  QuickSort(V, 1, 100);  // Сортируем 0..100
  memcpy(V2, V, 101 * sizeof(int));
  memcpy(V3, V, 101 * sizeof(int));

  // Строим ДОП дерево
  AW_array(AW, W, 101);
  AP_AR(AW, AP, AR, 101);
  CreateTree(0, 100, V, AR, &root[0]);

  printf("ДОП дерево: ");
  ObhodLeftOnRightDOP(root[0]);
  printf("\n");

  double h_sred = average_weighted_height(root[0], W);
  printf("Средневзвешенная высота (ДОП): %.6lf\n", h_sred);
  printf("AP/AW (из матриц): \t\t     %.6lf\n",
         (double)AP[0][100] / (double)AW[0][100]);

  array[0] = (inf){size(root[0]), sumDOP(root[0]), hight(root[0]),
                   average_weighted_height(root[0], W)};

  // Строим A1 дерево
  A1(&root[1], V2, W2, 100);
  printf("A1 дерево: ");
  ObhodLeftOnRight(root[1]);
  printf("\n");

  array[1] = (inf){size(root[1]) - 1, sumDOP(root[0]), hight(root[1]),
                   average_weighted_height(root[1], W2)};

  // Строим A2 дерево
  A2(&root[2], V3, W3, 100);
  printf("A2 дерево: ");
  ObhodLeftOnRight(root[2]);
  printf("\n");

  array[2] = (inf){size(root[2]) - 1, sumDOP(root[0]), hight(root[2]),
                   average_weighted_height(root[2], W3)};

  table_inf(array);

  // Освобождение памяти
  free(V);
  free(V2);
  free(V3);
  free(W);
  free(W2);
  free(W3);

  for (int i = 0; i < 101; i++) {
    free(AW[i]);
    free(AP[i]);
    free(AR[i]);
  }
  free(AW);
  free(AP);
  free(AR);

  free(array);
  free(root);

  return 0;
}