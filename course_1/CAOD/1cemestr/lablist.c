#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define POEM_SIZE 6

typedef struct tLE {
  int data;
  struct tLE* next;
} tLE;

void push(tLE** head, int value) {
  tLE* p = (tLE*)malloc(sizeof(tLE));
  p->data = value;
  p->next = *head;
  *head = p;
}

void enqueue(tLE** head, tLE** tail, int value) {
  tLE* p = (tLE*)malloc(sizeof(tLE));
  p->data = value;
  p->next = NULL;
  if (*head != NULL) {
    (*tail)->next = p;
  } else {
    *head = p;
  }
  *tail = p;
}

void move_from_stack_to_queue(tLE** stack, tLE** queue_head, tLE** queue_tail) {
  if (*stack == NULL) return;

  tLE* p = *stack;
  *stack = (*stack)->next;
  p->next = NULL;

  if (*queue_head == NULL) {
    *queue_head = p;
  } else {
    (*queue_tail)->next = p;
  }
  *queue_tail = p;
}

void create_stack_increasing(tLE** head, int n) {
  for (int i = n; i >= 1; i--) {
    push(head, i);
  }
}

void create_stack_decreasing(tLE** head, int n) {
  for (int i = 1; i <= n; i++) {
    push(head, i);
  }
}

void create_stack_random(tLE** head, int n) {
  for (int i = 0; i < n; i++) {
    push(head, rand() % 100);
  }
}

void create_queue_increasing(tLE** head, tLE** tail, int n) {
  for (int i = 1; i <= n; i++) {
    enqueue(head, tail, i);
  }
}

void create_queue_decreasing(tLE** head, tLE** tail, int n) {
  for (int i = n; i >= 1; i--) {
    enqueue(head, tail, i);
  }
}

void create_queue_random(tLE** head, tLE** tail, int n) {
  for (int i = 0; i < n; i++) {
    enqueue(head, tail, rand() % 100);
  }
}

void print_list(tLE* head) {
  while (head != NULL) {
    printf("%d ", head->data);
    head = head->next;
  }
  printf("\n");
}

int checksum(tLE* head) {
  int sum = 0;
  while (head != NULL) {
    sum += head->data;
    head = head->next;
  }
  return sum;
}

int count_series(tLE* head) {
  if (!head) return 0;
  int series = 1;
  while (head->next != NULL) {
    if (head->next->data <= head->data) {
      series++;
    }
    head = head->next;
  }
  return series;
}

void delete_all(tLE** head) {
  tLE* p;
  while (*head != NULL) {
    p = *head;
    *head = (*head)->next;
    free(p);
  }
}

void print_forward(tLE* head) {
  if (head == NULL) return;
  printf("%d ", head->data);
  print_forward(head->next);
}

void print_reverse(tLE* head) {
  if (head == NULL) return;
  print_reverse(head->next);
  printf("%d ", head->data);
}

void split_list(tLE* S, tLE** a, tLE** b) {
  if (S == NULL || S->next == NULL) {
    *a = S;
    *b = NULL;
    return;
  }

  int n = 1;
  *a = S;
  *b = S->next;
  tLE* k = *a;
  tLE* p = *b;

  while (p != NULL) {
    n = n + 1;
    if (p->next == NULL) {
      k->next = NULL;
      break;
    }
    k->next = p->next;
    k = p;
    p = p->next;
  }
}

void split_list_by_links(tLE* S, tLE** a, tLE** b) {
  if (S == NULL || S->next == NULL) {
    *a = S;
    *b = NULL;
    return;
  }

  *a = S;

  *b = S->next;
  tLE* k = *a;
  tLE* p = *b;

  while (p != NULL) {
    if (p->next != NULL) {
      k->next = p->next;
      k = k->next;
      p->next = k->next;
      p = p->next;
    } else {
      k->next = NULL;
      p = NULL;
    }
  }
}

void merge_series(tLE** a, int q, tLE** b, int r, tLE** c_head, tLE** c_tail,
                  int* Cf, int* Mf) {
  while (q != 0 && r != 0) {
    (*Cf)++;
    if ((*a)->data <= (*b)->data) {
      (*Mf)++;
      move_from_stack_to_queue(a, c_head, c_tail);
      q--;
    } else {
      (*Mf)++;
      move_from_stack_to_queue(b, c_head, c_tail);
      r--;
    }
  }
  while (q-- > 0) {
    move_from_stack_to_queue(a, c_head, c_tail);
    (*Mf)++;
  }
  while (r-- > 0) {
    move_from_stack_to_queue(b, c_head, c_tail);
    (*Mf)++;
  }
}

int list_length(tLE* head) {
  int len = 0;
  while (head) {
    len++;
    head = head->next;
  }
  return len;
}

void merge_sort(tLE** S, int* Cf, int* Mf) {
  tLE *a = NULL, *b = NULL;
  int n = list_length(*S);
  if (n <= 1) return;

  split_list(*S, &a, &b);

  int p = 1;
  while (p < n) {
    tLE *c0_head = NULL, *c0_tail = NULL;
    tLE *c1_head = NULL, *c1_tail = NULL;
    int m = n;
    int i = 0;

    while (m > 0) {
      int q = (m >= p) ? p : m;
      m -= q;
      int r = (m >= p) ? p : m;
      m -= r;

      if (i == 0)
        merge_series(&a, q, &b, r, &c0_head, &c0_tail, Cf, Mf);
      else
        merge_series(&a, q, &b, r, &c1_head, &c1_tail, Cf, Mf);

      i = 1 - i;
    }

    a = c0_head;
    b = c1_head;

    p = 2 * p;
  }

  *S = a;
}

void print_table(int sizes[], int theoretical[], int dec_actual[],
                 int rnd_actual[], int inc_actual[], int count) {
  printf("\nТрудоёмкость сортировки прямого слияния\n");
  printf("|----------------------------------------------------------|\n");
  printf("| %-5s | %-15s   | %-8s    | %-8s    | %-8s    |\n", "N",
         "M+C теоретич.", "Убыв.", "Случ.", "Возр.");
  printf("|       |                 |          |          |          |\n");
  printf("|----------------------------------------------------------|\n");
  for (int i = 0; i < count; i++) {
    printf("| %-5d | %-15d | %-8d | %-8d | %-8d |\n", sizes[i], theoretical[i],
           dec_actual[i], rnd_actual[i], inc_actual[i]);
  }
  printf("------------------------------------------------------------\n");
}

int Labor(int n) {
  int M = n * log2(n) + n;
  int C = n * log2(n);
  return M + C;
}

void merge_and_check(tLE* a, tLE* b) {
  tLE* merged_head = NULL;
  tLE* merged_tail = NULL;
  int Cf = 0, Mf = 0;

  int len_a = list_length(a);
  int len_b = list_length(b);

  merge_series(&a, len_a, &b, len_b, &merged_head, &merged_tail, &Cf, &Mf);

  printf("\nРезультат слияния:\n");
  print_list(merged_head);

  printf("Контрольная сумма объединённого списка: %d\n", checksum(merged_head));
  printf("Количество серий: %d\n", count_series(merged_head));

  int total_len = len_a + len_b;
  int theoretical_C = (int)(total_len * log2(total_len));
  int theoretical_M = (int)(total_len * log2(total_len) + total_len);

  printf("Фактические сравнения (Cф): %d\n", Cf);
  printf("Фактические перемещения (Mф): %d\n", Mf);
  printf("Теоретическое количество сравнений (C): %d\n", theoretical_C);
  printf("Теоретическое количество перемещений (M): %d\n", theoretical_M);

  delete_all(&merged_head);
}

typedef struct tLE_D {
  int data;
  struct tLE_D* next;
} tLE_D;

int checksum_d(tLE_D* head) {
  int sum = 0;
  while (head) {
    sum += head->data;
    head = head->next;
  }
  return sum;
}

int count_series_d(tLE_D* head) {
  if (!head) return 0;
  int series = 1;
  while (head->next) {
    if (head->next->data < head->data) series++;
    head = head->next;
  }
  return series;
}

void delete_all_d(tLE_D** head) {
  tLE_D* tmp;
  while (*head) {
    tmp = *head;
    *head = (*head)->next;
    free(tmp);
  }
}

void push_d(tLE_D** head, int value) {
  tLE_D* p = (tLE_D*)malloc(sizeof(tLE_D));
  p->data = value;
  p->next = *head;
  *head = p;
}

void print_list_d(tLE_D* head) {
  while (head) {
    printf("%d ", head->data);
    head = head->next;
  }
  printf("\n");
}

int get_digit(int value, int byte_index) {
  unsigned char* bytes = (unsigned char*)&value;
  return bytes[byte_index];
}

void digital_sort_int(tLE_D** head, int L, int* Mf) {
  for (int j = 0; j < L; j++) {
    tLE_D* QH[256] = {NULL};
    tLE_D* QT[256] = {NULL};
    tLE_D dummy[256];

    for (int i = 0; i < 256; i++) {
      QH[i] = NULL;
      QT[i] = &dummy[i];
    }

    tLE_D* p = *head;
    while (p) {
      int d = get_digit(p->data, j);
      QT[d]->next = p;
      QT[d] = p;
      if (QH[d] == NULL) QH[d] = p;
      p = p->next;
      (*Mf)++;
    }

    *head = NULL;
    tLE_D* last = NULL;
    for (int i = 0; i < 256; i++) {
      if (QH[i] != NULL) {
        if (*head == NULL) {
          *head = QH[i];
        } else {
          last->next = QH[i];
        }
        last = QT[i];
      }
    }
    if (last) last->next = NULL;
  }
}

void digital_sort_p(tLE_D** S, int L, int* Mf) {
  int KDI[sizeof(int)];
  for (int i = 0; i < L; i++) KDI[i] = i;

  for (int j = L - 1; j >= 0; j--) {
    tLE_D* QH[256] = {NULL};
    tLE_D* QT[256];
    for (int i = 0; i < 256; i++) {
      QH[i] = NULL;
      QT[i] = (tLE_D*)&QH[i];
    }

    tLE_D* p = *S;
    int k = KDI[j];
    while (p != NULL) {
      int d = get_digit(p->data, k);
      QT[d]->next = p;
      QT[d] = p;
      p = p->next;
      (*Mf)++;
    }

    p = (tLE_D*)&(*S);
    for (int i = 0; i < 256; i++) {
      if (QT[i] != (tLE_D*)&QH[i]) {
        p->next = QH[i];
        p = QT[i];
      }
    }
    p->next = NULL;
  }
}

void lab11_task2() {
  printf("\nЗадание 2. DigitalSort для целых чисел по возрастанию:\n");
  tLE_D* list = NULL;
  srand(time(NULL) + rand());

  for (int i = 0; i < 20; ++i) push_d(&list, rand() % 100000);

  printf("Исходный список:\n");
  print_list_d(list);

  int Mf = 0;
  digital_sort_p(&list, sizeof(int), &Mf);

  printf("Отсортированный список:\n");
  print_list_d(list);
  printf("Контрольная сумма: %d\n", checksum_d(list));
  printf("Число серий: %d\n", count_series_d(list));
  printf("Фактическое число перемещений (Mf): %d\n", Mf);
  delete_all_d(&list);
}

void lab11_task3() {
  printf("\nЗадание 3. DigitalSort для 2- и 4-байтовых целых чисел:\n");
  int Mf2 = 0, Mf4 = 0;

  tLE_D* list2 = NULL;
  for (int i = 0; i < 10; ++i) push_d(&list2, rand() % 0xFFFF);
  printf("\nСписок 2-байтных чисел (до сортировки):\n");
  print_list_d(list2);
  digital_sort_p(&list2, sizeof(short), &Mf2);
  printf("Отсортированный:\n");
  print_list_d(list2);
  printf("Mf: %d\n", Mf2);
  delete_all_d(&list2);

  tLE_D* list4 = NULL;
  for (int i = 0; i < 10; ++i) push_d(&list4, rand());
  printf("\nСписок 4-байтных чисел (до сортировки):\n");
  print_list_d(list4);
  digital_sort_p(&list4, sizeof(int), &Mf4);
  printf("Отсортированный:\n");
  print_list_d(list4);
  printf("Mf: %d\n", Mf4);
  delete_all_d(&list4);
}

void digital_sort_integer_table() {
  printf("|-----------------------------------------------------------|\n");
  printf("| %-5s | %-10s | %-10s    | %-10s     | %-10s     |\n", "N",
         "M теоретич.", "Убыв.", "Случ.", "Возр.");
  printf("|-----------------------------------------------------------|\n");

  int sizes[] = {100, 200, 300, 400, 500};

  for (int s = 0; s < 5; ++s) {
    int n = sizes[s];
    int M_teor = 4 * n;

    int Mf_inc = 0, Mf_dec = 0, Mf_rand = 0;

    tLE_D* head_d = NULL;
    for (int i = n; i >= 1; i--) push_d(&head_d, i);
    digital_sort_int(&head_d, 4, &Mf_dec);
    delete_all_d(&head_d);

    head_d = NULL;
    for (int i = 0; i < n; i++) push_d(&head_d, rand() % 100000);
    digital_sort_int(&head_d, 4, &Mf_rand);
    delete_all_d(&head_d);

    head_d = NULL;
    for (int i = 1; i <= n; i++) push_d(&head_d, i);
    digital_sort_int(&head_d, 4, &Mf_inc);
    delete_all_d(&head_d);

    printf("| %-5d | %-10d | %-10d | %-10d | %-10d |\n", n, M_teor, Mf_dec,
           Mf_rand, Mf_inc);
  }

  printf("|-----------------------------------------------------------|\n");
}

void digital_sort_integer_table22() {
  printf("|-----------------------------------------------------------|\n");
  printf("| %-5s | %-10s | %-10s    | %-10s     | %-10s     |\n", "N",
         "M теоретич.", "Убыв.", "Случ.", "Возр.");
  printf("|-----------------------------------------------------------|\n");

  int sizes[] = {100, 200, 300, 400, 500};

  for (int s = 0; s < 5; ++s) {
    int n = sizes[s];
    int M_teor = 2 * n;

    int Mf_inc = 0, Mf_dec = 0, Mf_rand = 0;

    tLE_D* head_d = NULL;
    for (int i = n; i >= 1; i--) push_d(&head_d, i);
    digital_sort_int(&head_d, 2, &Mf_dec);
    delete_all_d(&head_d);

    head_d = NULL;
    for (int i = 0; i < n; i++) push_d(&head_d, rand() % 100000);
    digital_sort_int(&head_d, 2, &Mf_rand);
    delete_all_d(&head_d);

    head_d = NULL;
    for (int i = 1; i <= n; i++) push_d(&head_d, i);
    digital_sort_int(&head_d, 2, &Mf_inc);
    delete_all_d(&head_d);

    printf("| %-5d | %-10d | %-10d | %-10d | %-10d |\n", n, M_teor, Mf_dec,
           Mf_rand, Mf_inc);
  }

  printf("|-----------------------------------------------------------|\n");
}

typedef struct Node {
  char character;
  int count;
  struct Node* next;
} Node;

typedef struct {
  Node** table;
  int size;
  int collisions;
  int total_elements;
} HashTable;

// Проверка, является ли символ английской буквой
int isEnglishLetter(unsigned char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

Node* createNode(char c) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->character = c;
  newNode->count = 1;
  newNode->next = NULL;
  return newNode;
}

HashTable* initHashTable(int size) {
  HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
  ht->size = size;
  ht->collisions = 0;
  ht->total_elements = 0;
  ht->table = (Node**)calloc(size, sizeof(Node*));
  return ht;
}

unsigned int hashFunction(unsigned char c, int size) { return c % size; }

void insertChar(HashTable* ht, unsigned char c) {
  if (!isEnglishLetter(c)) return;
  unsigned int index = hashFunction(c, ht->size);
  Node* current = ht->table[index];

  int is_new = 1;
  while (current != NULL) {
    if (current->character == c) {
      current->count++;
      is_new = 0;
      break;
    }
    current = current->next;
  }

  if (is_new) {
    Node* newNode = createNode(c);
    if (ht->table[index] != NULL) {
      ht->collisions++;
    }
    newNode->next = ht->table[index];
    ht->table[index] = newNode;
    ht->total_elements++;
  }
}

void freeHashTable(HashTable* ht) {
  for (int i = 0; i < ht->size; i++) {
    Node* current = ht->table[i];
    while (current != NULL) {
      Node* temp = current;
      current = current->next;
      free(temp);
    }
  }
  free(ht->table);
  free(ht);
}

void processPoem(HashTable* ht, const char* poem[POEM_SIZE]) {
  for (int i = 0; i < POEM_SIZE; i++) {
    for (int j = 0; poem[i][j] != '\0'; j++) {
      insertChar(ht, (unsigned char)poem[i][j]);
    }
  }
}

int countUniqueLetters(const char* poem[POEM_SIZE]) {
  int letters[256] = {0};  // индексируем по байтовому значению
  int count = 0;

  for (int i = 0; i < POEM_SIZE; i++) {
    for (int j = 0; poem[i][j] != '\0'; j++) {
      unsigned char c = (unsigned char)poem[i][j];
      if (isEnglishLetter(c)) {
        if (letters[c] == 0) {
          letters[c] = 1;
          count++;
        }
      }
    }
  }

  return count;
}

// Поиск символа в хеш-таблице с выводом позиции
void searchCharacter(HashTable* ht, char c) {
  unsigned int index = hashFunction(c, ht->size);
  Node* current = ht->table[index];
  int position = 1;

  printf("Ищем символ '%c' на позиции:\n", c);
  int found = 0;
  while (current != NULL) {
    if (current->character == c) {
      printf("  - Позиция %d: символ '%c' найден, количество: %d\n", position,
             c, current->count);
      found = 1;
    }
    current = current->next;
    position++;
  }

  if (!found) {
    printf("Символ '%c' не найден в хеш-таблице.\n", c);
  }
}

void printResearchTable(const char* poem[POEM_SIZE]) {
  int table_sizes[] = {11, 13, 17, 19, 23, 29, 31, 37, 41, 101};
  int num_sizes = sizeof(table_sizes) / sizeof(table_sizes[0]);
  int unique_letters = countUniqueLetters(poem);

  printf(
      "+-------------------+------------------------------+--------------------"
      "-+\n");
  printf(
      "| Размер хештаблицы | Количество исходных символов | Количество "
      "коллизий |\n");
  printf(
      "+-------------------+------------------------------+--------------------"
      "-+\n");

  for (int i = 0; i < num_sizes; i++) {
    HashTable* ht = initHashTable(table_sizes[i]);
    processPoem(ht, poem);

    printf("| %17d | %28d | %19d |\n", ht->size, unique_letters,
           ht->collisions);

    freeHashTable(ht);
  }

  printf(
      "+-------------------+------------------------------+--------------------"
      "-+\n");
}

int main() {
  printf("Лабораторная работа 9\n\n\n");
  srand(time(NULL));

  tLE* stack = NULL;
  printf("СТЕК (возрастающий):\n");
  create_stack_increasing(&stack, 10);
  print_list(stack);
  printf("Контрольная сумма: %d\n", checksum(stack));
  printf("Количество серий: %d\n\n", count_series(stack));
  delete_all(&stack);

  printf("СТЕК (убывающий):\n");
  create_stack_decreasing(&stack, 10);
  print_list(stack);
  printf("Контрольная сумма: %d\n", checksum(stack));
  printf("Количество серий: %d\n\n", count_series(stack));
  delete_all(&stack);

  printf("СТЕК (случайный):\n");
  create_stack_random(&stack, 10);
  print_list(stack);
  printf("Контрольная сумма: %d\n", checksum(stack));
  printf("Количество серий: %d\n\n", count_series(stack));
  delete_all(&stack);

  tLE* queue_head = NULL;
  tLE* queue_tail = NULL;

  printf("\nОЧЕРЕДЬ (возрастающая):\n");
  create_queue_increasing(&queue_head, &queue_tail, 10);
  print_list(queue_head);
  printf("Контрольная сумма: %d\n", checksum(queue_head));
  printf("Количество серий: %d\n", count_series(queue_head));

  printf("Рекурсивно вперёд: ");
  print_forward(queue_head);
  printf("\n");

  printf("Рекурсивно назад: ");
  print_reverse(queue_head);
  printf("\n\n");
  delete_all(&queue_head);
  queue_tail = NULL;

  printf("ОЧЕРЕДЬ (убывающая):\n");
  create_queue_decreasing(&queue_head, &queue_tail, 10);
  print_list(queue_head);
  printf("Контрольная сумма: %d\n", checksum(queue_head));
  printf("Количество серий: %d\n", count_series(queue_head));

  printf("Рекурсивно вперёд: ");
  print_forward(queue_head);
  printf("\n");

  printf("Рекурсивно назад: ");
  print_reverse(queue_head);
  printf("\n\n");
  delete_all(&queue_head);
  queue_tail = NULL;

  printf("ОЧЕРЕДЬ (случайная):\n");
  create_queue_random(&queue_head, &queue_tail, 10);
  print_list(queue_head);
  printf("Контрольная сумма: %d\n", checksum(queue_head));
  printf("Количество серий: %d\n", count_series(queue_head));
  printf("Рекурсивно вперёд: ");
  print_forward(queue_head);
  printf("\n");

  printf("Рекурсивно назад: ");
  print_reverse(queue_head);
  printf("\n\n");
  delete_all(&queue_head);

  printf(
      "\n______________________________________________________________________"
      "___________________\n");
  printf("\nЛабораторная работа 10\n");

  printf("\nЗадание 2:\n");
  printf("Расщепление списка через один элемент по указателям\n");

  tLE* big_stack = NULL;
  create_stack_random(&big_stack, 20);

  printf("Исходный список:\n");
  print_list(big_stack);

  tLE* a = NULL;
  tLE* b = NULL;
  split_list(big_stack, &a, &b);

  printf("\nСписок A:\n");
  print_list(a);
  printf("Количество элементов в A: %d\n", list_length(a));

  printf("\nСписок B:\n");
  print_list(b);
  printf("Количество элементов в B: %d\n", list_length(b));

  delete_all(&a);
  delete_all(&b);

  printf(
      "\n______________________________________________________________________"
      "___________________\n");
  printf("\nЗадание 3: Слияние серий и подсчёт Cф, Mф\n");

  tLE* stack1 = NULL;
  tLE* stack2 = NULL;

  create_stack_random(&stack1, 10);
  create_stack_random(&stack2, 10);

  printf("Первый список:\n");
  print_list(stack1);
  printf("Второй список:\n");
  print_list(stack2);

  merge_and_check(stack1, stack2);

  int sizes[] = {100, 200, 300, 400, 500};
  int theoretical[5];
  int dec_actual[5];
  int rnd_actual[5];
  int inc_actual[5];

  for (int i = 0; i < 5; i++) {
    int n = sizes[i];
    double logn = log2(n);

    theoretical[i] = Labor(n);

    tLE* stack = NULL;
    int Cf = 0, Mf = 0;

    create_stack_decreasing(&stack, n);
    merge_sort(&stack, &Cf, &Mf);
    dec_actual[i] = Cf + Mf;
    delete_all(&stack);

    stack = NULL;
    Cf = Mf = 0;
    create_stack_random(&stack, n);
    merge_sort(&stack, &Cf, &Mf);
    rnd_actual[i] = Cf + Mf;
    delete_all(&stack);

    stack = NULL;
    Cf = Mf = 0;
    create_stack_increasing(&stack, n);
    merge_sort(&stack, &Cf, &Mf);
    inc_actual[i] = Cf + Mf;
    delete_all(&stack);
  }

  print_table(sizes, theoretical, dec_actual, rnd_actual, inc_actual, 5);

  printf(
      "\n______________________________________________________________________"
      "___________________\n");
  printf("\nЛабораторная работа 11\n");

  lab11_task2();
  lab11_task3();
  printf("\nЗадание 4: Таблица трудоёмкости DigitalSort\n");
  printf("Для 4х байт\n");
  digital_sort_integer_table();
  printf("\nДля 2х байт\n");
  digital_sort_integer_table22();

  printf(
      "\n______________________________________________________________________"
      "___________________\n");
  printf("\nЛабораторная работа 12\n");
  const char* poem[POEM_SIZE] = {"The pine tree stands alone",
                                 "Straight, reaching for the sky",
                                 "And beneath it, bushes lie",
                                 "Branches spreading far and wide",
                                 "Whispering something, leaves of trees",
                                 "Autumn is near, my friend"};

  printf("Анализ коллизий для разных размеров хеш-таблицы:\n");
  printf("Уникальных букв в стихотворении: %d\n\n", countUniqueLetters(poem));

  // Создание хеш-таблицы для обработки стихотворения
  HashTable* ht = initHashTable(19);  // Используем размер 19 для примера
  processPoem(ht, poem);

  printResearchTable(poem);

  char search_char;
  printf("\nВведите символ для поиска в хеш-таблице: ");
  scanf(" %c", &search_char);
  searchCharacter(
      ht, search_char);  // Поиск в уже созданной и обработанной хеш-таблице

  freeHashTable(ht);  // Освобождаем память для хеш-таблицы

  //"Prepared by experienced English teachers, the texts, articles and
  //conversations are brief and appropriate to your level of proficiency. Take
  //the multiple-choice quiz following each text, and you'll get the results
  //immediately.";
  return 0;
}