
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Vertex {
  int data;
  struct Vertex* left;
  struct Vertex* right;
  int Bal;
} Vertex;

typedef struct inf {
  int size;
  int sum;
  int hight;
  float avarage_height;
} inf;

typedef struct Turn_count {
  int Turn_add;
  int Turn_del;
} Turn_count;

typedef int (*Sum_length)(Vertex*, int);

// clang-format off
void table_inf(inf* A){
  printf(
    " _________________________________________________________________________________\n"
    "|   n = 100   |   Размер    | Контрольная сумма |  Высота  |    Средняя высота    |\n"
    "|_____________|_____________|___________________|__________|______________________|\n"
  );
  printf(
    "|    АВЛ      |     %-6d  |      %-10d   |    %-2d    |         %.2f         |\n",
    A[0].size, A[0].sum, A[0].hight, A[0].avarage_height
    );
  for(int i = 1; i<2; i++){
    printf(
    "|    ДБД      |     %-6d  |      %-10d   |    %-2d    |         %.2f         |\n",
        A[i].size, A[i].sum, A[i].hight, A[i].avarage_height
    );

  }
  printf(
    "|_________________________________________________________________________________|\n"
    );
}

/*============================================================================================*/
/*============================================================================================*/
/*============================================================================================*/


void table_Turn(Turn_count* turn,int* size){
  printf(
    " __________________________________________________ \n"
    "|      n      |    Вставка     |      Удаление     |\n"
    "|_____________|________________|___________________|\n"
  );
  for(int i = 0; i<3; i++){
    printf(
    "|     %-4d    |      %-7d   |      %-10d   |\n",
        size[i], turn[i].Turn_add, turn[i].Turn_del
    );
  }
  printf(
    "|__________________________________________________|\n"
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

void LL(Vertex*& p) {
  Vertex* q = p->left;
  p->Bal = 0;
  q->Bal = 0;
  p->left = q->right;
  q->right = p;
  p = q;
}
void RR(Vertex*& p) {
  Vertex* q = p->right;
  p->Bal = 0;
  q->Bal = 0;
  p->right = q->left;
  q->left = p;
  p = q;
}

void LR(Vertex*& p) {
  Vertex* q = p->left;
  Vertex* r = q->right;
  if (r->Bal < 0)
    p->Bal = 1;
  else
    p->Bal = 0;
  if (r->Bal > 0)
    q->Bal = -1;
  else
    q->Bal = 0;
  r->Bal = 0;
  q->right = r->left;
  p->left = r->right;
  r->left = q;
  r->right = p;
  p = r;
}

void RL(Vertex*& p) {
  Vertex* q = p->right;
  Vertex* r = q->left;
  if (r->Bal > 0)
    p->Bal = -1;
  else
    p->Bal = 0;
  if (r->Bal < 0)
    q->Bal = 1;
  else
    q->Bal = 0;
  r->Bal = 0;
  q->left = r->right;
  p->right = r->left;
  r->left = p;
  r->right = q;
  p = r;
}

void LL1(Vertex*& p, int* Decrease) {
  Vertex* q = p->left;
  if (q->Bal == 0) {
    q->Bal = 1;
    p->Bal = -1;
    (*Decrease) = 0;
  } else {
    q->Bal = 0;
    p->Bal = 0;
  }
  p->left = q->right;
  q->right = p;
  p = q;
}

void RR1(Vertex*& p, int* Decrease) {
  Vertex* q = p->right;
  if (q->Bal == 0) {
    q->Bal = -1;
    p->Bal = 1;
    (*Decrease) = 0;
  } else {
    q->Bal = 0;
    p->Bal = 0;
  }
  p->right = q->left;
  q->left = p;
  p = q;
}

void BL(Vertex*& p, int* Decrease, int* Turn) {
  if (p->Bal == -1) {
    p->Bal = 0;
  } else if (p->Bal == 0) {
    p->Bal = 1;
    (*Decrease) = 0;
  } else if (p->Bal == 1) {
    if (p->right->Bal >= 0) {
      (*Turn)++;
      RR1(p, Decrease);
    } else {
      (*Turn)++;
      RL(p);
    }
  }
}

void BR(Vertex*& p, int* Decrease, int* Turn) {
  if (p->Bal == 1) {
    p->Bal = 0;
  } else if (p->Bal == 0) {
    p->Bal = -1;
    (*Decrease) = 0;
  } else if (p->Bal == -1) {
    if (p->left->Bal <= 0) {
      (*Turn)++;
      LL1(p, Decrease);
    } else {
      (*Turn)++;
      LR(p);
    }
  }
}

void DEL(Vertex*& q, Vertex*& r, int* Decrease, int* Turn) {
  if (r->right != NULL) {
    DEL(q, r->right, Decrease, Turn);
    if ((*Decrease) == 1) {
      BR(r, Decrease, Turn);
    }
  } else {
    q->data = r->data;
    q = r;
    r = r->left;
    (*Decrease) = 1;
  }
}

void DELETEAVL(int x, Vertex*& p, int* Decrease, int* Turn) {
  Vertex* q;
  if (p == NULL) {
  } else if (x < p->data) {
    DELETEAVL(x, p->left, Decrease, Turn);
    if ((*Decrease) == 1) {
      BL(p, Decrease, Turn);
    }
  } else if (x > p->data) {
    DELETEAVL(x, p->right, Decrease, Turn);
    if ((*Decrease) == 1) {
      BR(p, Decrease, Turn);
    }
  } else {
    q = p;
    if (q->left == NULL) {
      p = q->right;
      (*Decrease) = 1;
    } else if (q->right == NULL) {
      p = q->left;
      (*Decrease) = 1;
    } else {
      DEL(q, q->left, Decrease, Turn);
      if ((*Decrease) == 1) {
        BL(p, Decrease, Turn);
      }
    }
    free(q);
  }
}

void add_avl_count(int D, Vertex*& p, int* Rost, int* Turn) {
  if (p == NULL) {
    p = (Vertex*)malloc(sizeof(Vertex));
    p->data = D;
    p->left = NULL;
    p->right = NULL;
    p->Bal = 0;
    (*Rost) = 1;
  } else if (p->data > D) {
    add_avl_count(D, p->left, Rost, Turn);
    if ((*Rost) == 1) {
      //   printf("Выросла левая ветвь");
      if (p->Bal > 0) {
        p->Bal = 0;
        (*Rost) = 0;
      } else if (p->Bal == 0) {
        p->Bal = -1;
        (*Rost) = 1;
      } else {
        if (p->left->Bal < 0) {
          LL(p);
          (*Turn)++;
          (*Rost) = 0;
        } else {
          LR(p);
          (*Turn)++;
          (*Rost) = 0;
        }
      }
    }
  } else if (p->data < D) {
    add_avl_count(D, p->right, Rost, Turn);
    if ((*Rost) == 1) {
      //   printf("Выросла правая ветвь");
      if (p->Bal < 0) {
        p->Bal = 0;
        (*Rost) = 0;
      } else if (p->Bal == 0) {
        p->Bal = 1;
        (*Rost) = 1;
      } else {
        if (p->right->Bal > 0) {
          (*Turn)++;
          RR(p);
          (*Rost) = 0;
        } else {
          RL(p);
          (*Turn)++;
          (*Rost) = 0;
        }
      }
    }
  } else {
    // printf("Вершина %d есть в дереве", D);
  }
}

void add_avl(int D, Vertex*& p, int* Rost) {
  if (p == NULL) {
    p = (Vertex*)malloc(sizeof(Vertex));
    p->data = D;
    p->left = NULL;
    p->right = NULL;
    p->Bal = 0;
    (*Rost) = 1;
  } else if (p->data > D) {
    add_avl(D, p->left, Rost);
    if ((*Rost) == 1) {
      //   printf("Выросла левая ветвь");
      if (p->Bal > 0) {
        p->Bal = 0;
        (*Rost) = 0;
      } else if (p->Bal == 0) {
        p->Bal = -1;
        (*Rost) = 1;
      } else {
        if (p->left->Bal < 0) {
          LL(p);
          (*Rost) = 0;
        } else {
          LR(p);
          (*Rost) = 0;
        }
      }
    }
  } else if (p->data < D) {
    add_avl(D, p->right, Rost);
    if ((*Rost) == 1) {
      //   printf("Выросла правая ветвь");
      if (p->Bal < 0) {
        p->Bal = 0;
        (*Rost) = 0;
      } else if (p->Bal == 0) {
        p->Bal = 1;
        (*Rost) = 1;
      } else {
        if (p->right->Bal > 0) {
          RR(p);
          (*Rost) = 0;
        } else {
          RL(p);
          (*Rost) = 0;
        }
      }
    }
  } else {
    printf("Вершина %d есть в дереве", D);
  }
}

void B2INSERT(int D, Vertex** p, int* VR, int* HR, int* current_height,
              int* max_height) {
  if (*p == NULL) {
    *p = (Vertex*)malloc(sizeof(Vertex));
    (*p)->data = D;
    (*p)->left = NULL;
    (*p)->right = NULL;
    (*p)->Bal = 0;
    *VR = 1;
    *HR = 0;

    (*current_height)++;
    if (*current_height > *max_height) {
      *max_height = *current_height;
    }
  } else if (D < (*p)->data) {
    (*current_height)++;
    B2INSERT(D, &((*p)->left), VR, HR, current_height, max_height);
    (*current_height)--;

    if (*VR == 1) {
      if ((*p)->Bal == 0) {
        Vertex* q = (*p)->left;
        (*p)->left = q->right;
        q->right = *p;
        *p = q;
        q->Bal = 1;
        *VR = 0;
        *HR = 1;
      } else {
        (*p)->Bal = 0;
        *VR = 1;
      }
    } else {
      *HR = 0;
    }
  } else if (D > (*p)->data) {
    (*current_height)++;
    B2INSERT(D, &((*p)->right), VR, HR, current_height, max_height);
    (*current_height)--;

    if (*VR == 1) {
      (*p)->Bal = 1;
      *HR = 1;
      *VR = 0;
    } else if (*HR == 1) {
      if ((*p)->Bal == 1) {
        Vertex* q = (*p)->right;
        (*p)->Bal = 0;
        q->Bal = 0;
        (*p)->right = q->left;
        q->left = *p;
        *p = q;
        *VR = 1;
        *HR = 0;
      } else {
        *HR = 0;
      }
    }
  }
}

int dbd_hight(Vertex* p) {
  if (p == NULL) {
    return 0;
  }

  int left_hight = dbd_hight(p->left);
  int right_hight = dbd_hight(p->right);

  return 1 + (left_hight > right_hight ? left_hight : right_hight);
}

int dbd_sum_length_way(Vertex* p, int L) {
  if (p == NULL) {
    return 0;
  }

  return L + dbd_sum_length_way(p->left, L + 1) +
         dbd_sum_length_way(p->right, L + 1);
}

float dbd_avarage_height(Vertex* p) {
  if (p == NULL) return 0;

  int tree_size = size(p);
  if (tree_size == 0) return 0;

  int total_length = dbd_sum_length_way(p, 1);
  return (float)total_length / tree_size;
}

int main() {
  srand(time(NULL));
  Vertex** array_roots = (Vertex**)malloc(2 * sizeof(Vertex*));
  inf* inform = (inf*)malloc(2 * sizeof(inf));
  for (int i = 0; i < 2; i++) {
    array_roots[i] = NULL;
  }
  int Rost, VR = 1, HR = 1;
  int current_height = 0, max_height = 0;

  int* A = (int*)malloc(100 * sizeof(int));
  FillRand(A, 100);

  for (int i = 0; i < 100; i++) {
    add_avl(A[i], array_roots[0], &Rost);
  }

  for (int i = 0; i < 100; i++) {
    B2INSERT(A[i], &(array_roots[1]), &VR, &HR, &current_height, &max_height);
  }

  printf("ДБД Дерево :\n");
  ObhodLeftOnRight(array_roots[1]);
  printf("\n\n\n");

  inform[0] = {size(array_roots[0]), sum(array_roots[0]), hight(array_roots[0]),
               avarage_height(array_roots[0])};
  inform[1] = {size(array_roots[1]), sum(array_roots[1]),
               dbd_hight(array_roots[1]), dbd_avarage_height(array_roots[1])};

  table_inf(inform);

  free(A);
  return 0;
}