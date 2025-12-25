
#include <conio.h>
#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

void print_control();
void table();

struct record {
  char author[12];
  char title[32];
  char publisher[16];
  short int year;
  short int num_of_page;
};

struct record1 {
  char a[30];
  short int b;
  char c[22];
  char d[10];
};

struct record2 {
  char a[30];
  unsigned short int b;
  char c[10];
  char d[22];
};

struct record3 {
  char fio[32];
  char street[18];
  short int house;
  short int apartment;
  char date_settlement[10];
};

typedef struct Vertex {
  record3* data;  // храним указатель на запись
  int weight;     // и вес
  struct Vertex* left;
  struct Vertex* right;
} Vertex;

void add_to_tree(record3* data, Vertex*& p) {
  if (p == NULL) {
    p = (Vertex*)malloc(sizeof(Vertex));
    p->data = data;
    p->weight = 0;  // вес не важен для порядка
    p->left = NULL;
    p->right = NULL;
  } else {
    // ВСЕГДА добавляем вправо (или влево) чтобы сохранить порядок из
    // очереди Это создаст вырожденное дерево (по сути список)
    add_to_tree(data, p->right);
  }
}

typedef struct queue {
  record3 data;
  queue* next;
  queue* prev;
} queue;

void add_queue(queue** head, queue** tail, record3* value) {
  queue* p = (queue*)malloc(sizeof(queue));
  p->data = (*value);
  p->next = NULL;
  p->prev = NULL;
  if (*head != NULL) {
    (*tail)->next = p;
    p->prev = (*tail);
  } else {
    *head = p;
  }
  *tail = p;
}

void ObhodLeftOnRight(Vertex* p, int* count) {
  if (p != NULL) {
    ObhodLeftOnRight(p->left, count);

    std::cout << std::right << std::setw(4) << (*count) + 1 << " | "
              << std::left << std::setw(30) << p->data->fio << " | "
              << std::left << std::setw(24) << p->data->street << " | "
              << std::right << std::setw(6) << p->data->house << " | "
              << std::right << std::setw(7) << p->data->apartment << " | "
              << std::right << std::setw(12) << p->data->date_settlement << " |"
              << std::endl;
    (*count)++;

    ObhodLeftOnRight(p->right, count);
  }
}

int length_queue(queue* head) {
  int count = 0;
  while (head != NULL) {
    count++;
    head = head->next;
  }
  return count;
}

void print_queue(queue* head_main, queue* tail_main, queue* head, int* k) {
  system("cls");
  int beg = 0, cur = 20;
  int flag_for_cycle = 1;
  int total_items = length_queue(head_main);

  queue* current_page_start = head_main;

  while (flag_for_cycle) {
    cout << endl;
    cout << "\n";
    table();

    queue* temp = current_page_start;
    for (int j = 0; j < 20 && temp != NULL; j++) {
      std::cout << std::right << std::setw(4) << beg + j + 1 << " | "
                << std::left << std::setw(30) << temp->data.fio << " | "
                << std::left << std::setw(24) << temp->data.street << " | "
                << std::right << std::setw(6) << temp->data.house << " | "
                << std::right << std::setw(7) << temp->data.apartment << " | "
                << std::right << std::setw(12) << temp->data.date_settlement
                << " |" << std::endl;
      temp = temp->next;
    }

    print_control();

    int count = getch();
    switch (count) {
      case 'y':
        if (cur < total_items) {
          for (int i = 0; i < 20 && current_page_start != NULL; i++) {
            current_page_start = current_page_start->next;
          }
          beg = cur;
          cur += 20;
          if (cur > total_items) cur = total_items;
        }
        break;

      case 'n':
        if (beg > 0) {
          for (int i = 0; i < 20 && current_page_start->prev != NULL; i++) {
            current_page_start = current_page_start->prev;
          }
          cur = beg;
          beg -= 20;
          if (beg < 0) beg = 0;
        }
        break;

      case 'q':
        flag_for_cycle = 0;
        break;
    }
    system("cls");
  }
}

std::string utf8_to_cp866(const std::string& utf8_str) {
  int wide_len =
      MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
  std::wstring wide_str(wide_len, 0);
  MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0], wide_len);

  int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1, nullptr, 0,
                                      nullptr, nullptr);
  std::string cp866_str(cp866_len, 0);
  WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0], cp866_len,
                      nullptr, nullptr);

  return cp866_str;
}

void swaps(record3& a, record3& b) {
  record3 temp = a;
  a = b;
  b = temp;
}

void FillInc(int A[], int n) {
  for (int i = 0; i < n; i++) {
    A[i] = i;
  }
}

int compareComposite(record3 a, record3 b) {
  int settlementCompare = strcmp(a.date_settlement, b.date_settlement);
  if (settlementCompare != 0) {
    return settlementCompare;
  }
  return strcmp(a.street, b.street);
}

int compare_by_date_settlement_year(record3 arr, const char* target) {
  return strncmp(arr.date_settlement + 6, target, 2);
}

int binarySearchFirstByYear(record3* arr, int* A, int n,
                            const char* target_year) {
  int left = 0, right = n - 1;
  int result = -1;

  while (left <= right) {
    int mid = left + (right - left) / 2;
    int cmp = compare_by_date_settlement_year(arr[A[mid]], target_year);

    if (cmp == 0) {
      result = mid;
      right = mid - 1;
    } else if (cmp < 0) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }

  return result;
}

int binarySearchFirstByYearV2(record3* arr, int* A, int size,
                              const char* target_year) {
  int L = 0;
  int R = size - 1;
  int result = -1;

  while (L <= R) {
    int m = L + (R - L) / 2;

    int cmp = compare_by_date_settlement_year(arr[A[m]], target_year);

    if (cmp == 0) {
      result = m;
      R = m - 1;
    } else if (cmp < 0) {
      L = m + 1;
    } else {
      R = m - 1;
    }
  }

  if (result != -1) {
    std::string message = "Найден на позиции " + std::to_string(result);
    std::string converted = utf8_to_cp866(message);
    printf("%s\n", converted.c_str());
    return result;
  } else {
    std::string converted = utf8_to_cp866("Элемент не найден");
    printf("%s\n", converted.c_str());
    return -1;
  }
}

void input(char* B) {
  for (int i = 0; i < 3; i++) {
    scanf("%c", &B[i]);
  }
}

void find_other_bs(record3* A, int* B, int pozition) {
  int flag_out = 1;
  while (flag_out) {
    if (flag_out == 0) {
      return;
    }
  }
}
void Heap(record3* A, int* index, int L, int R) {
  int X_index = index[L];
  int i = L, j;
  while (1) {
    j = 2 * i + 1;
    if (j > R) break;
    if (j < R && compareComposite(A[index[j + 1]], A[index[j]]) > 0) j++;
    if (compareComposite(A[X_index], A[index[j]]) >= 0) break;
    index[i] = index[j];
    i = j;
  }
  index[i] = X_index;
}

void heapSort(record3* A, int* index, int n) {
  for (int L = n / 2 - 1; L >= 0; L--) {
    Heap(A, index, L, n - 1);
  }

  int R = n - 1;
  while (R > 0) {
    int tmp = index[0];
    index[0] = index[R];
    index[R] = tmp;
    R--;
    Heap(A, index, 0, R);
  }
}

/*===========================================================================================*/
/*===========================================================================================*/
/*===========================================================================================*/

int compareYear_int(record3 a, record3 b) {
  int compareYear = strncmp(a.date_settlement + 6, b.date_settlement + 6, 2);
  if (compareYear != 0) {
    return compareYear;
  }
  return compareYear;
}

void Heap_year(record3* A, int* index, int L, int R) {
  int X_index = index[L];
  int i = L, j;
  while (1) {
    j = 2 * i + 1;
    if (j > R) break;
    if (j < R && compareYear_int(A[index[j + 1]], A[index[j]]) > 0) j++;
    if (compareYear_int(A[X_index], A[index[j]]) >= 0) break;
    index[i] = index[j];
    i = j;
  }
  index[i] = X_index;
}

void heapSort_year(record3* A, int* index, int n) {
  for (int L = n / 2 - 1; L >= 0; L--) {
    Heap_year(A, index, L, n - 1);
  }

  int R = n - 1;
  while (R > 0) {
    int tmp = index[0];
    index[0] = index[R];
    index[R] = tmp;
    R--;
    Heap_year(A, index, 0, R);
  }
}

/*===========================================================================================*/
/*===========================================================================================*/
/*===========================================================================================*/

int compareYear(record3* a, record3* b) {
  int yearCompare = strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
  if (yearCompare != 0) {
    return yearCompare;
  }
  return yearCompare;
}

void Heap_for_array_point_year(record3** A, int L, int R) {
  record3* X = A[L];
  int i = L, j;
  while (1) {
    j = 2 * i + 1;
    if (j > R) break;
    if (j < R && compareYear(A[j + 1], A[j]) > 0) j++;
    if (compareYear(X, A[j]) >= 0) break;
    A[i] = A[j];
    i = j;
  }
  A[i] = X;
}

void heapSort_for_array_point_year(record3** A, int n) {
  for (int L = n / 2 - 1; L >= 0; L--) {
    Heap_for_array_point_year(A, L, n - 1);
  }

  int R = n - 1;
  while (R > 0) {
    record3* tmp = A[0];
    A[0] = A[R];
    A[R] = tmp;
    R--;
    Heap_for_array_point_year(A, 0, R);
  }
}

/*===========================================================================================*/
/*=======================================СОРТИРОВКА=ПО=КЛЮЧУ==============================*/
/*===========================================================================================*/

int compare_by_date_settlement_year_point(record3* arr, const char* target) {
  return strncmp(arr->date_settlement + 6, target, 2);
}

int binary_search2(record3** A, int size, char* x) {
  int L = 0;
  int R = size - 1;

  while (L < R) {
    int m = (L + R) / 2;
    int cmp = compare_by_date_settlement_year_point(A[m], x);

    if (cmp < 0) {
      L = m + 1;
    } else {
      R = m;
    }
  }

  if (compare_by_date_settlement_year_point(A[L], x) == 0) {
    return L;
  } else {
    return NULL;
  }
}
/*===========================================================================================*/
/*==========================================ТАБЛИЦА==========================================*/
/*===========================================================================================*/

void table() {
  std::string header =
      "   # |           ФИО                   |         Улица            "
      "|     Дом| Квартира|Дата поселения|";
  std::string converted_header = utf8_to_cp866(header);
  std::cout << converted_header << std::endl;

  std::string separator =
      "-----|---------------------------------|-------------------------"
      "-|--------|---------|--------------|";
  std::cout << separator << std::endl;
}

/*---------------------------------------------------------------------------------------------*/
/*---------------------------------ФУНКЦИИ-ДЛЯ-ИНДЕКСНОГО-МАССИВА-УКАЗАТЕЛЕЙ-------------------*/
/*---------------------------------------------------------------------------------------------*/

int compareComposite_for_array_point(record3* a, record3* b) {
  int settlementCompare = strcmp(a->date_settlement, b->date_settlement);
  if (settlementCompare != 0) {
    return settlementCompare;
  }
  return strcmp(a->street, b->street);
}

void Heap_for_array_point(record3** A, int L, int R) {
  record3* X = A[L];
  int i = L, j;
  while (1) {
    j = 2 * i + 1;
    if (j > R) break;
    if (j < R && compareComposite_for_array_point(A[j + 1], A[j]) > 0) j++;
    if (compareComposite_for_array_point(X, A[j]) >= 0) break;
    A[i] = A[j];
    i = j;
  }
  A[i] = X;
}

void heapSort_for_array_point(record3** A, int n) {
  for (int L = n / 2 - 1; L >= 0; L--) {
    Heap_for_array_point(A, L, n - 1);
  }

  int R = n - 1;
  while (R > 0) {
    record3* tmp = A[0];
    A[0] = A[R];
    A[R] = tmp;
    R--;
    Heap_for_array_point(A, 0, R);
  }
}

/*===============================================================*/
/*===============================================================*/
/*===============================================================*/
/*===============================================================*/

// void ObhodUp_Down(Vertex* p)
// {
//     if (p != NULL)
//     {
//         printf("%d  ", p->data);
//         ObhodUp_Down(p->left);
//         ObhodUp_Down(p->right);
//     }
// }
// void ObhodUp(Vertex* p)
// {
//     if (p != NULL)
//     {
//         ObhodUp(p->left);
//         ObhodUp(p->right);
//         printf("%d  ", p->data);
//     }
// }
// void ObhodLeftOnRight(Vertex* p)
// {
//     if (p != NULL)
//     {
//         ObhodLeftOnRight(p->left);
//         printf("%d  ", p->data);
//         ObhodLeftOnRight(p->right);
//     }
// }

/*===============================================================*/
/*===============================================================*/
/*===============================================================*/
/*===============================================================*/

void searchByYearInTree(Vertex* p, const char* target_year, int* count,
                        int* found_count) {
  if (p != NULL) {
    searchByYearInTree(p->left, target_year, count, found_count);

    if (compare_by_date_settlement_year_point(p->data, target_year) == 0) {
      if (*found_count == 0) {
        cout << endl << "\n";
        table();
      }

      std::cout << std::right << std::setw(4) << (*count) + 1 << " | "
                << std::left << std::setw(30) << p->data->fio << " | "
                << std::left << std::setw(24) << p->data->street << " | "
                << std::right << std::setw(6) << p->data->house << " | "
                << std::right << std::setw(7) << p->data->apartment << " | "
                << std::right << std::setw(12) << p->data->date_settlement
                << " |" << std::endl;
      (*count)++;
      (*found_count)++;
    }

    searchByYearInTree(p->right, target_year, count, found_count);
  }
}

void collectSearchResults(Vertex* p, const char* target_year,
                          queue** result_head, queue** result_tail) {
  if (p != NULL) {
    collectSearchResults(p->left, target_year, result_head, result_tail);

    if (compare_by_date_settlement_year_point(p->data, target_year) == 0) {
      add_queue(result_head, result_tail, p->data);
    }

    collectSearchResults(p->right, target_year, result_head, result_tail);
  }
}

void process_year(record3** source, int source_size, record3** dest, char* year,
                  int* count) {
  int flag_out = 1;
  int values = binary_search2(source, source_size, year);
  int j = 0;

  while (flag_out && values < source_size && j < source_size) {
    if (compare_by_date_settlement_year_point(source[values], year) == 0) {
      dest[j] = source[values];
      j++;
      values++;
    } else {
      flag_out = 0;
    }
  }
  *count = j;

  if (j > 0) {
    heapSort_for_array_point(dest, j);
  }
}

void collectAllTreeData(Vertex* p, queue** data_head, queue** data_tail,
                        int* count) {
  if (p != NULL) {
    collectAllTreeData(p->left, data_head, data_tail, count);

    add_queue(data_head, data_tail, p->data);
    (*count)++;

    collectAllTreeData(p->right, data_head, data_tail, count);
  }
}

void freeTree(Vertex* p) {
  if (p != NULL) {
    freeTree(p->left);
    freeTree(p->right);
    free(p);
  }
}
void print_control() {
  std::string menu_text =
      "y - Вперед\n"
      "n - Назад\n"
      "q - к Меню\n";

  std::string converted_menu = utf8_to_cp866(menu_text);
  std::cout << converted_menu;
}

void menu(record3* mas3, record3** index_array_point, int* index_array_int,
          char* B, int* index_search) {
  int flag_return = 1;
  while (1) {
    if (flag_return != 1) {
      return;
    }
    system("cls");
    std::string menu_text =
        "Меню:\n"
        "1 - Показать отсортированную таблицу\n"
        "2 - Показать неотсортированную таблицу\n"
        "3 - Двоичный поиск\n"
        "4 - Вывод дерева А1\n"
        "q - Выйти из программы\n"
        "Выберите опцию: ";

    std::string converted_menu = utf8_to_cp866(menu_text);
    std::cout << converted_menu;
    int button = getch();
    switch (button) {
      case '1': {
        system("cls");
        int beg = 0, cur = 20, flag_for_cycle = 1;
        if (flag_for_cycle != 1) {
          return;
        }
        while (flag_for_cycle) {
          cout << endl;
          cout << "\n";
          table();
          for (int j = beg; j < cur; j++) {
            std::cout << std::right << std::setw(4) << j + 1 << " | "
                      << std::left << std::setw(30) << index_array_point[j]->fio
                      << " | " << std::left << std::setw(24)
                      << index_array_point[j]->street << " | " << std::right
                      << std::setw(6) << index_array_point[j]->house << " | "
                      << std::right << std::setw(7)
                      << index_array_point[j]->apartment << " | " << std::right
                      << std::setw(12) << index_array_point[j]->date_settlement
                      << " |" << std::endl;
          }
          cout << "\n\n" << endl;
          print_control();
          int count = getch();
          // cout << endl;
          switch (count) {
            case 121:
              if (cur < 4000) {
                beg = cur;
                cur += 20;
              }
              if (cur > 4000) {
                cur = 4000;
              }
              break;
            case 110:

              cur = beg;
              beg -= 20;
              if (beg < 0) {
                beg = 0;
              }
              break;
            case 113:
              flag_for_cycle = 0;
              break;
          }

          // cout << "DEBUG: beg=" << beg << ", cur=" << cur <<
          // endl;

          // {
          //     cout << "You are done " << endl;
          //     flag_for_cycle = 0;
          // }
          system("cls");
        }
        break;
      }
      case '2': {
        system("cls");
        int beg = 0, cur = 20, flag_for_cycle = 1;
        while (flag_for_cycle) {
          cout << endl;
          cout << "\n";
          table();
          for (int j = beg; j < cur; j++) {
            std::cout << std::right << std::setw(4) << j + 1 << " | "
                      << std::left << std::setw(30) << mas3[j].fio << " | "
                      << std::left << std::setw(24) << mas3[j].street << " | "
                      << std::right << std::setw(6) << mas3[j].house << " | "
                      << std::right << std::setw(7) << mas3[j].apartment
                      << " | " << std::right << std::setw(12)
                      << mas3[j].date_settlement << " |" << std::endl;
          }
          cout << "\n\n" << endl;
          print_control();
          int count = getch();
          cout << endl;
          switch (count) {
            case 121:
              if (cur < 4000) {
                beg = cur;
                cur += 20;
              }
              if (cur > 4000) {
                cur = 4000;
              }
              break;
            case 110:

              cur = beg;
              beg -= 20;
              if (beg < 0) {
                beg = 0;
              }

              break;
            case 113:
              flag_for_cycle = 0;
              break;
          }

          // cout << "DEBUG: beg=" << beg << ", cur=" << cur <<
          // endl;

          // {
          //     cout << "You are done " << endl;
          //     flag_for_cycle = 0;
          // }
          system("cls");
        }
        break;
      }
      case '3': {
        system("cls");

        record3** index_array_point_yearss = new record3*[4000];
        for (int i = 0; i < 4000; i++) {
          index_array_point_yearss[i] = &mas3[i];
        }
        heapSort_for_array_point_year(index_array_point_yearss, 4000);
        input(B);
        int flag_out = 1;

        record3** array_year = new record3*[1000]();

        int values = binary_search2(index_array_point_yearss, 4000, B);
        int count = 0, j = 0;
        while (flag_out) {
          if (flag_out != 1) {
            return;
          }
          if (j,
              values < 4000 && compare_by_date_settlement_year_point(
                                   index_array_point_yearss[values], B) == 0) {
            array_year[j] = index_array_point_yearss[values];
            j++;
            values++;
            count++;
          } else {
            flag_out = 0;
          }
        }

        heapSort_for_array_point(array_year, count);

        queue* head = NULL;
        queue* tail = NULL;
        int l = 0;
        while (1) {
          add_queue(&head, &tail, array_year[l]);
          l++;
          if (array_year[l] == NULL) {
            break;
          }
        };
        int count_for_table = 0;
        print_queue(head, tail, head, &count_for_table);
        break;
      }
      case '4': {
        int* W = (int*)malloc(5 * sizeof(int));
        char** V = (char**)malloc(5 * sizeof(char*));
        for (int i = 0; i < 5; i++) {
          V[i] = (char*)malloc(3 * sizeof(char));
        }
        int* Chance = (int*)malloc(4000 * sizeof(int));
        int current_index = 0;

        for (int i = 0; i < 844 && current_index < 4000; i++) {
          Chance[current_index++] = 844;
        }

        for (int i = 0; i < 779 && current_index < 4000; i++) {
          Chance[current_index++] = 779;
        }

        for (int i = 0; i < 785 && current_index < 4000; i++) {
          Chance[current_index++] = 785;
        }

        for (int i = 0; i < 794 && current_index < 4000; i++) {
          Chance[current_index++] = 794;
        }

        for (int i = 0; i < 798 && current_index < 4000; i++) {
          Chance[current_index++] = 798;
        }

        int freq_93 = 0, freq_94 = 0, freq_95 = 0, freq_96 = 0, freq_97 = 0;

        for (int i = 0; i < 4000; ++i) {
          char year_str[3] = {0};
          strncpy(year_str, mas3[i].date_settlement + 6, 2);

          if (strcmp(year_str, "93") == 0)
            freq_93++;
          else if (strcmp(year_str, "94") == 0)
            freq_94++;
          else if (strcmp(year_str, "95") == 0)
            freq_95++;
          else if (strcmp(year_str, "96") == 0)
            freq_96++;
          else if (strcmp(year_str, "97") == 0)
            freq_97++;
        }

        W[0] = freq_93;
        W[1] = freq_94;
        W[2] = freq_95;
        W[3] = freq_96;
        W[4] = freq_97;

        strcpy(V[0], "93");
        strcpy(V[1], "94");
        strcpy(V[2], "95");
        strcpy(V[3], "96");
        strcpy(V[4], "97");

        record3** index_array_point_yearss = new record3*[4000];
        for (int i = 0; i < 4000; i++) {
          index_array_point_yearss[i] = &mas3[i];
        }
        heapSort_for_array_point_year(index_array_point_yearss, 4000);

        record3** array_year_93 = new record3*[freq_93 + 1]();
        record3** array_year_94 = new record3*[freq_94 + 1]();
        record3** array_year_95 = new record3*[freq_95 + 1]();
        record3** array_year_96 = new record3*[freq_96 + 1]();
        record3** array_year_97 = new record3*[freq_97 + 1]();

        int count93, count94, count95, count96, count97;

        process_year(index_array_point_yearss, 4000, array_year_93, V[0],
                     &count93);
        process_year(index_array_point_yearss, 4000, array_year_94, V[1],
                     &count94);
        process_year(index_array_point_yearss, 4000, array_year_95, V[2],
                     &count95);
        process_year(index_array_point_yearss, 4000, array_year_96, V[3],
                     &count96);
        process_year(index_array_point_yearss, 4000, array_year_97, V[4],
                     &count97);

        queue* head = NULL;
        queue* tail = NULL;

        for (int i = 0; i < count93 && array_year_93[i] != NULL; i++) {
          add_queue(&head, &tail, array_year_93[i]);
        }
        for (int i = 0; i < count97 && array_year_97[i] != NULL; i++) {
          add_queue(&head, &tail, array_year_97[i]);
        }
        for (int i = 0; i < count96 && array_year_96[i] != NULL; i++) {
          add_queue(&head, &tail, array_year_96[i]);
        }
        for (int i = 0; i < count95 && array_year_95[i] != NULL; i++) {
          add_queue(&head, &tail, array_year_95[i]);
        }
        for (int i = 0; i < count94 && array_year_94[i] != NULL; i++) {
          add_queue(&head, &tail, array_year_94[i]);
        }

        Vertex* root = NULL;
        queue* current = head;
        int index = 0;

        while (current != NULL) {
          add_to_tree(&(current->data), root);
          current = current->next;
        }

        system("cls");
        std::string prompt = "Введите год для поиска (2 цифры, например 93): ";
        std::string converted_prompt = utf8_to_cp866(prompt);
        printf("%s", converted_prompt.c_str());

        char search_year[3];
        scanf("%2s", search_year);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        queue* search_results_head = NULL;
        queue* search_results_tail = NULL;

        collectSearchResults(root, search_year, &search_results_head,
                             &search_results_tail);

        system("cls");
        int beg = 0, cur = 20;
        int flag_for_cycle = 1;
        int total_items = length_queue(search_results_head);

        if (total_items == 0) {
          std::string not_found =
              "Записей за " + std::string(search_year) + " год не найдено!";
          std::string converted_nf = utf8_to_cp866(not_found);
          printf("%s\n", converted_nf.c_str());
          getch();
        } else {
          queue* current_page_start = search_results_head;

          while (flag_for_cycle) {
            cout << endl;
            std::string header =
                "Результаты поиска за " + std::string(search_year) + " год:";
            std::string converted_header = utf8_to_cp866(header);
            printf("%s\n", converted_header.c_str());

            cout << "\n";
            table();

            queue* temp = current_page_start;
            for (int j = 0; j < 20 && temp != NULL; j++) {
              std::cout << std::right << std::setw(4) << beg + j + 1 << " | "
                        << std::left << std::setw(30) << temp->data.fio << " | "
                        << std::left << std::setw(24) << temp->data.street
                        << " | " << std::right << std::setw(6)
                        << temp->data.house << " | " << std::right
                        << std::setw(7) << temp->data.apartment << " | "
                        << std::right << std::setw(12)
                        << temp->data.date_settlement << " |" << std::endl;
              temp = temp->next;
            }

            std::string page_info =
                "Страница " + std::to_string(beg / 20 + 1) + " из " +
                std::to_string((total_items + 19) / 20) +
                " | Найдено записей: " + std::to_string(total_items);
            std::string converted_info = utf8_to_cp866(page_info);
            cout << "\n" << converted_info << endl;

            print_control();

            int count = getch();
            switch (count) {
              case 'y':
                if (cur < total_items) {
                  for (int i = 0; i < 20 && current_page_start != NULL; i++) {
                    current_page_start = current_page_start->next;
                  }
                  beg = cur;
                  cur += 20;
                  if (cur > total_items) cur = total_items;
                }
                break;

              case 'n':
                if (beg > 0) {
                  for (int i = 0; i < 20 && current_page_start->prev != NULL;
                       i++) {
                    current_page_start = current_page_start->prev;
                  }
                  cur = beg;
                  beg -= 20;
                  if (beg < 0) beg = 0;
                }
                break;

              case 'q':
                flag_for_cycle = 0;
                break;
            }
            system("cls");
          }
        }

        queue* temp = search_results_head;
        while (temp != NULL) {
          queue* next = temp->next;
          free(temp);
          temp = next;
        }

        delete[] index_array_point_yearss;
        delete[] array_year_93;
        delete[] array_year_94;
        delete[] array_year_95;
        delete[] array_year_96;
        delete[] array_year_97;

        for (int i = 0; i < 5; i++) {
          free(V[i]);
        }
        free(V);
        free(W);
        free(Chance);

        break;
      }
      case 'q': {
        flag_return = 0;
        system("cls");
        printf("DONE");
      }
    }
  }
}
/*---------------------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------------------------*/

int main() {
  system("chcp 866 > nul");
  FILE* fp;
  int flag_for_read = 1;
  fp = fopen("testBase4.dat", "rb");
  if (fp == NULL) {
    cout << "Ошибка открытия файл !" << endl;
    flag_for_read = 0;
  }
  if (!flag_for_read) {
    return 1;
  }
  record3** index_array_point = new record3*[4000];

  record tt[4000] = {0};
  record1 mas[4000] = {0};
  record2 mas2[4000] = {0};
  record3* mas3 = new record3[4000];

  char* B = (char*)malloc(3 * sizeof(char));
  int* index_search = (int*)calloc(1000, sizeof(int));

  int* index_array_int = new int[4000];

  int i = 0, sum = 0;
  int ch[10];

  i = fread((record3*)mas3, sizeof(record3), 4000, fp);
  for (int i = 0; i < 4000; i++) {
    index_array_point[i] = &mas3[i];
  }

  for (int i = 0; i < 4000; i++) {
    index_array_int[i] = i;
  }

  cout << i << endl;
  int beg = 0, cur = 20, flag_for_cycle = 1;
  heapSort(mas3, index_array_int, 4000);
  heapSort_for_array_point(index_array_point, 4000);
  menu(mas3, index_array_point, index_array_int, B, index_search);
  // while (flag_for_cycle)
  // {
  //     cout << endl;
  //     cout << "\n";
  //     table();
  //     for (int j = beg; j < cur; j++)
  //     {
  //         std::cout << std::right << std::setw(4) << j + 1 << " | "
  //                   << std::left << std::setw(30)
  //                   << mas3[index_array_int[j]].fio << " | " <<
  //                   std::left
  //                   << std::setw(24) << mas3[index_array_int[j]].street
  //                   << " | " << std::right << std::setw(6)
  //                   << mas3[index_array_int[j]].house << " | " <<
  //                   std::right
  //                   << std::setw(7) <<
  //                   mas3[index_array_int[j]].apartment
  //                   << " | " << std::right << std::setw(12)
  //                   << mas3[index_array_int[j]].date_settlement << " |"
  //                   << std::endl;
  //     }
  //     cout << "\n\n" << endl;
  //     cout << endl << "Press Y/y for continue: ";
  //     int count = getch();
  //     cout << endl;
  //     switch (count)
  //     {
  //         case 121:
  //             if (cur < 4000)
  //             {
  //                 beg = cur;
  //                 cur += 20;
  //             }
  //             if (cur > 4000)
  //             {
  //                 cur = 4000;
  //             }
  //             break;
  //         case 110:

  //             cur = beg;
  //             beg -= 20;
  //             if (beg < 0)
  //             {
  //                 beg = 0;
  //             }

  //             break;
  //         case 113:
  //             flag_for_cycle = 0;
  //             break;
  //     }

  //     // cout << "DEBUG: beg=" << beg << ", cur=" << cur << endl;

  //     // {
  //     //     cout << "You are done " << endl;
  //     //     flag_for_cycle = 0;
  //     // }
  //     system("cls");
  // }

  // i=0;
  /*while((i++)<4000)
  {
          //getchar();
          cout<<mas3[i].a<<mas3[i].b<<mas3[i].c<<mas3[i].d<<mas3[i].e<<endl;
  }

  */
  // i=0;
  /*while((i++)<4000)
  {
          //getchar();
          cout<<mas[i].a<<mas[i].b<<mas[i].c<<mas[i].d<<endl;
  }
  */
  // i=0;
  /*while((i++)<4000)
  {
          //getchar();
          cout<<mas2[i].a<<mas2[i].b<<mas2[i].c<<mas2[i].d<<endl;
  }
  */
  // cout << sizeof(record) << endl
  //      << sizeof(record1) << endl
  //      << sizeof(record2) << endl
  //      << sizeof(record3) << endl
  //      << endl;
  // printf("%d", getch());
  // getch();
  delete[] mas3;
  delete[] index_array_int;
  delete[] index_array_point;
  delete[] B;
  return 0;
}

// clang-format off

// int main()
// {
//     system("chcp 866 > nul");
//     FILE *fp;
//     int flag_for_read = 1;
//     fp = fopen("testBase4.dat", "rb");
//     if (fp == NULL)
//     {
//         cout << "Ошибка открытия файл !" << endl;
//         flag_for_read = 0;
//     }
//     if (!flag_for_read)
//     {
//         return 1;
//     }
//     record3 **index_array = new record3 *[4000];
//     record tt[4000] = {0};
//     record1 mas[4000] = {0};
//     record2 mas2[4000] = {0};
//     record3 *mas3 = new record3[4000];

//     int i = 0, sum = 0;
//     int ch[10];

//     i = fread((record3 *)mas3, sizeof(record3), 4000, fp);
//     for (int i = 0; i < 4000; i++)
//     {
//         index_array[i] = &mas3[i];
//     }
//     cout << i << endl;
//     int beg = 0, cur = 20, flag_for_cycle = 1;

//     heapSort(index_array, 4000);

//     while (flag_for_cycle)
//     {
//         cout << endl;

//         for (int j = beg; j < cur; j++)
//         {
//             cout << j + 1 << ": " << index_array[j]->fio << "\t"
//                  << index_array[j]->street << "\t" <<
//                  index_array[j]->house
//                  << "\t" << index_array[j]->apartment << "\t"
//                  << index_array[j]->settlement << endl;
//         }
//         cout << endl << "Press Y/y for continue: ";
//         int count = getch();
//         cout << endl;
//         switch (count)
//         {
//             case 121:
//                 if (cur < 4000)
//                 {
//                     beg = cur;
//                     cur += 20;
//                 }
//                 if (cur > 4000)
//                 {
//                     cur = 4000;
//                 }
//                 break;
//             case 110:

//                 cur = beg;
//                 beg -= 20;
//                 if (beg < 0)
//                 {
//                     beg = 0;
//                 }

//                 break;
//             case 113:
//                 flag_for_cycle = 0;
//                 break;
//         }

//         // cout << "DEBUG: beg=" << beg << ", cur=" << cur << endl;

//         // {
//         //     cout << "You are done " << endl;
//         //     flag_for_cycle = 0;
//         // }
//         system("cls");
//     }
//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas3[i].a<<mas3[i].b<<mas3[i].c<<mas3[i].d<<mas3[i].e<<endl;
//     }

//     */
//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas[i].a<<mas[i].b<<mas[i].c<<mas[i].d<<endl;
//     }
//     */
//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas2[i].a<<mas2[i].b<<mas2[i].c<<mas2[i].d<<endl;
//     }
//     */
//     //
//     cout<<sizeof(record)<<endl<<sizeof(record1)<<endl<<sizeof(record2)<<endl<<sizeof(record3)<<endl<<endl;
//     // printf("%d",getch());
//     // getch();
//     delete[] mas3;
//     delete[] index_array;
//     return 0;
// }

// clang-format on

// #include <conio.h>
// #include <windows.h>

// #include <cstdio>
// #include <cstdlib>
// #include <cstring>
// #include <ctime>
// #include <iomanip>
// #include <iostream>
// #include <string>

// using namespace std;

// void print_control();
// void table();

// struct record
// {
//     char author[12];
//     char title[32];
//     char publisher[16];
//     short int year;
//     short int num_of_page;
// };

// struct record1
// {
//     char a[30];
//     short int b;
//     char c[22];
//     char d[10];
// };

// struct record2
// {
//     char a[30];
//     unsigned short int b;
//     char c[10];
//     char d[22];
// };

// struct record3
// {
//     char fio[32];
//     char street[18];
//     short int house;
//     short int apartment;
//     char date_settlement[10];
// };

// typedef struct queue
// {
//     record3 data;
//     queue *next;
// } queue;

// void add_queue(queue **head, queue **tail, record3 *value)
// {
//     queue *p = (queue *)malloc(sizeof(queue));
//     p->data = (*value);
//     p->next = NULL;
//     if (*head != NULL)
//     {
//         (*tail)->next = p;
//     }
//     else
//     {
//         *head = p;
//     }
//     *tail = p;
// }

// void print_queue(queue *head, int *k)
// {
//     system("cls");
//     int beg = 0, cur = 20, flag_for_cycle = 1;
//     queue *first = NULL, *last = NULL;
//     while (flag_for_cycle)
//     {
//         cout << endl;
//         cout << "\n";
//         table();
//         first = head;
//         for (int j = beg; j < cur && head != NULL; j++)
//         {
//             std::cout << std::right << std::setw(4) << j + 1 << " | "
//                       << std::left << std::setw(30) << head->data.fio << " |
//                       "
//                       << std::left << std::setw(24) << head->data.street
//                       << " | " << std::right << std::setw(6) <<
//                       head->data.house
//                       << " | " << std::right << std::setw(7)
//                       << head->data.apartment << " | " << std::right
//                       << std::setw(12) << head->data.date_settlement << " |"
//                       << std::endl;
//             head = head->next;
//             (*k)++;
//         }
//         last = head;
//         cout << "\n\n" << endl;
//         print_control();
//         int count = getch();
//         cout << endl;
//         switch (count)
//         {
//             case 'y':
//                 if (cur < 1000)
//                 {
//                     beg = cur;
//                     cur += 20;
//                 }
//                 if (cur > 1000)
//                 {
//                     cur = 1000;
//                 }
//                 break;
//             case 'n':
//                 cur = beg;
//                 beg -= 20;
//                 if (beg < 0)
//                 {
//                     beg = 0;
//                 }
//                 head = first;
//                 break;
//             case 'q':
//                 flag_for_cycle = 0;
//                 break;
//         }
//         system("cls");
//     }
// }

// std::string utf8_to_cp866(const std::string &utf8_str)
// {
//     int wide_len =
//         MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
//     std::wstring wide_str(wide_len, 0);
//     MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0],
//                         wide_len);

//     int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1,
//     nullptr,
//                                         0, nullptr, nullptr);
//     std::string cp866_str(cp866_len, 0);
//     WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0],
//     cp866_len,
//                         nullptr, nullptr);

//     return cp866_str;
// }

// void swaps(record3 &a, record3 &b)
// {
//     record3 temp = a;
//     a = b;
//     b = temp;
// }

// void FillInc(int A[], int n)
// {
//     for (int i = 0; i < n; i++)
//     {
//         A[i] = i;
//     }
// }

// int compareComposite(record3 a, record3 b)
// {
//     int settlementCompare = strcmp(a.date_settlement, b.date_settlement);
//     if (settlementCompare != 0)
//     {
//         return settlementCompare;
//     }
//     return strcmp(a.street, b.street);
// }

// int compare_by_date_settlement_year(record3 arr, const char *target)
// {
//     return strncmp(arr.date_settlement + 6, target, 2);
// }

// int binarySearchFirstByYear(record3 *arr, int *A, int n,
//                             const char *target_year)
// {
//     int left = 0, right = n - 1;
//     int result = -1;

//     while (left <= right)
//     {
//         int mid = left + (right - left) / 2;
//         int cmp = compare_by_date_settlement_year(arr[A[mid]], target_year);

//         if (cmp == 0)
//         {
//             result = mid;
//             right = mid - 1;
//         }
//         else if (cmp < 0)
//         {
//             left = mid + 1;
//         }
//         else
//         {
//             right = mid - 1;
//         }
//     }

//     return result;
// }

// int binarySearchFirstByYearV2(record3 *arr, int *A, int size,
//                               const char *target_year)
// {
//     int L = 0;
//     int R = size - 1;
//     int result = -1;

//     while (L <= R)
//     {
//         int m = L + (R - L) / 2;

//         int cmp = compare_by_date_settlement_year(arr[A[m]], target_year);

//         if (cmp == 0)
//         {
//             result = m;
//             R = m - 1;
//         }
//         else if (cmp < 0)
//         {
//             L = m + 1;
//         }
//         else
//         {
//             R = m - 1;
//         }
//     }

//     if (result != -1)
//     {
//         std::string message = "Найден на позиции " + std::to_string(result);
//         std::string converted = utf8_to_cp866(message);
//         printf("%s\n", converted.c_str());
//         return result;
//     }
//     else
//     {
//         std::string converted = utf8_to_cp866("Элемент не найден");
//         printf("%s\n", converted.c_str());
//         return -1;
//     }
// }

// void input(char *B)
// {
//     for (int i = 0; i < 3; i++)
//     {
//         scanf("%c", &B[i]);
//     }
// }

// void find_other_bs(record3 *A, int *B, int pozition)
// {
//     int flag_out = 1;
//     while (flag_out)
//     {
//         if (flag_out == 0)
//         {
//             return;
//         }
//     }
// }
// void Heap(record3 *A, int *index, int L, int R)
// {
//     int X_index = index[L];
//     int i = L, j;
//     while (1)
//     {
//         j = 2 * i + 1;
//         if (j > R)
//             break;
//         if (j < R && compareComposite(A[index[j + 1]], A[index[j]]) > 0)
//             j++;
//         if (compareComposite(A[X_index], A[index[j]]) >= 0)
//             break;
//         index[i] = index[j];
//         i = j;
//     }
//     index[i] = X_index;
// }

// void heapSort(record3 *A, int *index, int n)
// {
//     for (int L = n / 2 - 1; L >= 0; L--)
//     {
//         Heap(A, index, L, n - 1);
//     }

//     int R = n - 1;
//     while (R > 0)
//     {
//         int tmp = index[0];
//         index[0] = index[R];
//         index[R] = tmp;
//         R--;
//         Heap(A, index, 0, R);
//     }
// }

// /*===========================================================================================*/
// /*===========================================================================================*/
// /*===========================================================================================*/

// int compareYear_int(record3 a, record3 b)
// {
//     int compareYear = strncmp(a.date_settlement + 6, b.date_settlement + 6,
//     2); if (compareYear != 0)
//     {
//         return compareYear;
//     }
//     return compareYear;
// }

// void Heap_year(record3 *A, int *index, int L, int R)
// {
//     int X_index = index[L];
//     int i = L, j;
//     while (1)
//     {
//         j = 2 * i + 1;
//         if (j > R)
//             break;
//         if (j < R && compareYear_int(A[index[j + 1]], A[index[j]]) > 0)
//             j++;
//         if (compareYear_int(A[X_index], A[index[j]]) >= 0)
//             break;
//         index[i] = index[j];
//         i = j;
//     }
//     index[i] = X_index;
// }

// void heapSort_year(record3 *A, int *index, int n)
// {
//     for (int L = n / 2 - 1; L >= 0; L--)
//     {
//         Heap_year(A, index, L, n - 1);
//     }

//     int R = n - 1;
//     while (R > 0)
//     {
//         int tmp = index[0];
//         index[0] = index[R];
//         index[R] = tmp;
//         R--;
//         Heap_year(A, index, 0, R);
//     }
// }

// /*===========================================================================================*/
// /*===========================================================================================*/
// /*===========================================================================================*/

// int compareYear(record3 *a, record3 *b)
// {
//     int yearCompare =
//         strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
//     if (yearCompare != 0)
//     {
//         return yearCompare;
//     }
//     return yearCompare;
// }

// void Heap_for_array_point_year(record3 **A, int L, int R)
// {
//     record3 *X = A[L];
//     int i = L, j;
//     while (1)
//     {
//         j = 2 * i + 1;
//         if (j > R)
//             break;
//         if (j < R && compareYear(A[j + 1], A[j]) > 0)
//             j++;
//         if (compareYear(X, A[j]) >= 0)
//             break;
//         A[i] = A[j];
//         i = j;
//     }
//     A[i] = X;
// }

// void heapSort_for_array_point_year(record3 **A, int n)
// {
//     for (int L = n / 2 - 1; L >= 0; L--)
//     {
//         Heap_for_array_point_year(A, L, n - 1);
//     }

//     int R = n - 1;
//     while (R > 0)
//     {
//         record3 *tmp = A[0];
//         A[0] = A[R];
//         A[R] = tmp;
//         R--;
//         Heap_for_array_point_year(A, 0, R);
//     }
// }

// /*===========================================================================================*/
// /*=======================================СОРТИРОВКА=ПО=КЛЮЧУ==============================*/
// /*===========================================================================================*/

// int compare_by_date_settlement_year_point(record3 *arr, const char *target)
// {
//     return strncmp(arr->date_settlement + 6, target, 2);
// }

// int binary_search2(record3 **A, int size, char *x)
// {
//     int L = 0;
//     int R = size - 1;

//     while (L < R)
//     {
//         int m = (L + R) / 2;
//         int cmp = compare_by_date_settlement_year_point(A[m], x);

//         if (cmp < 0)
//         {
//             L = m + 1;
//         }
//         else
//         {
//             R = m;  // нашли, сужаем к началу
//         }
//     }

//     if (compare_by_date_settlement_year_point(A[L], x) == 0)
//     {
//         return L;
//     }
//     else
//     {
//         return NULL;  // лучше возвращать NULL вместо 0
//     }
// }
// /*===========================================================================================*/
// /*==========================================ТАБЛИЦА==========================================*/
// /*===========================================================================================*/

// void table()
// {
//     std::string header =
//         "   # |           ФИО                   |         Улица            "
//         "|     Дом| Квартира|Дата поселения|";
//     std::string converted_header = utf8_to_cp866(header);
//     std::cout << converted_header << std::endl;

//     std::string separator =
//         "-----|---------------------------------|-------------------------"
//         "-|--------|---------|--------------|";
//     std::cout << separator << std::endl;
// }

// /*---------------------------------------------------------------------------------------------*/
// /*---------------------------------ФУНКЦИИ-ДЛЯ-ИНДЕКСНОГО-МАССИВА-УКАЗАТЕЛЕЙ-------------------*/
// /*---------------------------------------------------------------------------------------------*/

// int compareComposite_for_array_point(record3 *a, record3 *b)
// {
//     int settlementCompare = strcmp(a->date_settlement, b->date_settlement);
//     if (settlementCompare != 0)
//     {
//         return settlementCompare;
//     }
//     return strcmp(a->street, b->street);
// }

// void Heap_for_array_point(record3 **A, int L, int R)
// {
//     record3 *X = A[L];
//     int i = L, j;
//     while (1)
//     {
//         j = 2 * i + 1;
//         if (j > R)
//             break;
//         if (j < R && compareComposite_for_array_point(A[j + 1], A[j]) > 0)
//             j++;
//         if (compareComposite_for_array_point(X, A[j]) >= 0)
//             break;
//         A[i] = A[j];
//         i = j;
//     }
//     A[i] = X;
// }

// void heapSort_for_array_point(record3 **A, int n)
// {
//     for (int L = n / 2 - 1; L >= 0; L--)
//     {
//         Heap_for_array_point(A, L, n - 1);
//     }

//     int R = n - 1;
//     while (R > 0)
//     {
//         record3 *tmp = A[0];
//         A[0] = A[R];
//         A[R] = tmp;
//         R--;
//         Heap_for_array_point(A, 0, R);
//     }
// }

// void printSortBd() {}

// void print_control()
// {
//     std::string menu_text =
//         "y - Вперед\n"
//         "n - Назад\n"
//         "q - к Меню\n";

//     std::string converted_menu = utf8_to_cp866(menu_text);
//     std::cout << converted_menu;
// }

// void menu(record3 *mas3, record3 **index_array_point, int *index_array_int,
//           char *B, int *index_search)
// {
//     int flag_return = 1;
//     while (1)
//     {
//         if (flag_return != 1)
//         {
//             return;
//         }
//         system("cls");
//         std::string menu_text =
//             "Меню:\n"
//             "1 - Показать отсортированную таблицу\n"
//             "2 - Показать неотсортированную таблицу\n"
//             "3 - Двоичный поиск\n"
//             "q - Выйти из программы\n"
//             "Выберите опцию: ";

//         std::string converted_menu = utf8_to_cp866(menu_text);
//         std::cout << converted_menu;
//         int button = getch();
//         switch (button)
//         {
//             case '1':
//             {
//                 system("cls");
//                 int beg = 0, cur = 20, flag_for_cycle = 1;
//                 if (flag_for_cycle != 1)
//                 {
//                     return;
//                 }
//                 while (flag_for_cycle)
//                 {
//                     cout << endl;
//                     cout << "\n";
//                     table();
//                     for (int j = beg; j < cur; j++)
//                     {
//                         std::cout
//                             << std::right << std::setw(4) << j + 1 << " | "
//                             << std::left << std::setw(30)
//                             << index_array_point[j]->fio << " | " <<
//                             std::left
//                             << std::setw(24) << index_array_point[j]->street
//                             << " | " << std::right << std::setw(6)
//                             << index_array_point[j]->house << " | "
//                             << std::right << std::setw(7)
//                             << index_array_point[j]->apartment << " | "
//                             << std::right << std::setw(12)
//                             << index_array_point[j]->date_settlement << " |"
//                             << std::endl;
//                     }
//                     cout << "\n\n" << endl;
//                     print_control();
//                     int count = getch();
//                     // cout << endl;
//                     switch (count)
//                     {
//                         case 121:
//                             if (cur < 4000)
//                             {
//                                 beg = cur;
//                                 cur += 20;
//                             }
//                             if (cur > 4000)
//                             {
//                                 cur = 4000;
//                             }
//                             break;
//                         case 110:

//                             cur = beg;
//                             beg -= 20;
//                             if (beg < 0)
//                             {
//                                 beg = 0;
//                             }
//                             break;
//                         case 113:
//                             flag_for_cycle = 0;
//                             break;
//                     }

//                     // cout << "DEBUG: beg=" << beg << ", cur=" << cur <<
//                     // endl;

//                     // {
//                     //     cout << "You are done " << endl;
//                     //     flag_for_cycle = 0;
//                     // }
//                     system("cls");
//                 }
//                 break;
//             }
//             case '2':
//             {
//                 system("cls");
//                 int beg = 0, cur = 20, flag_for_cycle = 1;
//                 while (flag_for_cycle)
//                 {
//                     cout << endl;
//                     cout << "\n";
//                     table();
//                     for (int j = beg; j < cur; j++)
//                     {
//                         std::cout << std::right << std::setw(4) << j + 1
//                                   << " | " << std::left << std::setw(30)
//                                   << mas3[j].fio << " | " << std::left
//                                   << std::setw(24) << mas3[j].street << " | "
//                                   << std::right << std::setw(6) <<
//                                   mas3[j].house
//                                   << " | " << std::right << std::setw(7)
//                                   << mas3[j].apartment << " | " << std::right
//                                   << std::setw(12) << mas3[j].date_settlement
//                                   << " |" << std::endl;
//                     }
//                     cout << "\n\n" << endl;
//                     print_control();
//                     int count = getch();
//                     cout << endl;
//                     switch (count)
//                     {
//                         case 121:
//                             if (cur < 4000)
//                             {
//                                 beg = cur;
//                                 cur += 20;
//                             }
//                             if (cur > 4000)
//                             {
//                                 cur = 4000;
//                             }
//                             break;
//                         case 110:

//                             cur = beg;
//                             beg -= 20;
//                             if (beg < 0)
//                             {
//                                 beg = 0;
//                             }

//                             break;
//                         case 113:
//                             flag_for_cycle = 0;
//                             break;
//                     }

//                     // cout << "DEBUG: beg=" << beg << ", cur=" << cur <<
//                     // endl;

//                     // {
//                     //     cout << "You are done " << endl;
//                     //     flag_for_cycle = 0;
//                     // }
//                     system("cls");
//                 }
//                 break;
//             }
//             case '3':
//             {
//                 system("cls");

//                 record3 **index_array_point_yearss = new record3 *[4000];
//                 for (int i = 0; i < 4000; i++)
//                 {
//                     index_array_point_yearss[i] = &mas3[i];
//                 }
//                 heapSort_for_array_point_year(index_array_point_yearss,
//                 4000); input(B); int flag_out = 1;

//                 record3 **array_year = new record3 *[1000]();

//                 int values = binary_search2(index_array_point_yearss, 4000,
//                 B); int j = 0; while (flag_out)
//                 {
//                     if (flag_out != 1)
//                     {
//                         return;
//                     }
//                     if (j, values < 4000 &&
//                                compare_by_date_settlement_year_point(
//                                    index_array_point_yearss[values], B) == 0)
//                     {
//                         array_year[j] = index_array_point_yearss[values];
//                         j++;
//                         values++;
//                     }
//                     else
//                     {
//                         flag_out = 0;
//                     }
//                 }
//                 queue *head = NULL;
//                 queue *tail = NULL;
//                 int l = 0;
//                 while (array_year[l] != NULL)
//                 {
//                     add_queue(&head, &tail, array_year[l]);
//                     l++;
//                 };
//                 int count_for_table = 0;
//                 print_queue(head, &count_for_table);
//                 break;
//             }
//             case 'q':
//             {
//                 flag_return = 0;
//                 system("cls");
//                 printf("DONE");
//             }
//         }
//     }
// }
// /*---------------------------------------------------------------------------------------------*/
// /*---------------------------------------------------------------------------------------------*/
// /*---------------------------------------------------------------------------------------------*/

// int main()
// {
//     system("chcp 866 > nul");
//     FILE *fp;
//     int flag_for_read = 1;
//     fp = fopen("testBase4.dat", "rb");
//     if (fp == NULL)
//     {
//         cout << "Ошибка открытия файл !" << endl;
//         flag_for_read = 0;
//     }
//     if (!flag_for_read)
//     {
//         return 1;
//     }
//     record3 **index_array_point = new record3 *[4000];

//     record tt[4000] = {0};
//     record1 mas[4000] = {0};
//     record2 mas2[4000] = {0};
//     record3 *mas3 = new record3[4000];

//     char *B = (char *)malloc(3 * sizeof(char));
//     int *index_search = (int *)calloc(1000, sizeof(int));

//     int *index_array_int = new int[4000];

//     int i = 0, sum = 0;
//     int ch[10];

//     i = fread((record3 *)mas3, sizeof(record3), 4000, fp);
//     for (int i = 0; i < 4000; i++)
//     {
//         index_array_point[i] = &mas3[i];
//     }

//     for (int i = 0; i < 4000; i++)
//     {
//         index_array_int[i] = i;
//     }

//     cout << i << endl;
//     int beg = 0, cur = 20, flag_for_cycle = 1;
//     heapSort(mas3, index_array_int, 4000);
//     heapSort_for_array_point(index_array_point, 4000);
//     menu(mas3, index_array_point, index_array_int, B, index_search);
//     // while (flag_for_cycle)
//     // {
//     //     cout << endl;
//     //     cout << "\n";
//     //     table();
//     //     for (int j = beg; j < cur; j++)
//     //     {
//     //         std::cout << std::right << std::setw(4) << j + 1 << " | "
//     //                   << std::left << std::setw(30)
//     //                   << mas3[index_array_int[j]].fio << " | " <<
//     //                   std::left
//     //                   << std::setw(24) << mas3[index_array_int[j]].street
//     //                   << " | " << std::right << std::setw(6)
//     //                   << mas3[index_array_int[j]].house << " | " <<
//     //                   std::right
//     //                   << std::setw(7) <<
//     //                   mas3[index_array_int[j]].apartment
//     //                   << " | " << std::right << std::setw(12)
//     //                   << mas3[index_array_int[j]].date_settlement << " |"
//     //                   << std::endl;
//     //     }
//     //     cout << "\n\n" << endl;
//     //     cout << endl << "Press Y/y for continue: ";
//     //     int count = getch();
//     //     cout << endl;
//     //     switch (count)
//     //     {
//     //         case 121:
//     //             if (cur < 4000)
//     //             {
//     //                 beg = cur;
//     //                 cur += 20;
//     //             }
//     //             if (cur > 4000)
//     //             {
//     //                 cur = 4000;
//     //             }
//     //             break;
//     //         case 110:

//     //             cur = beg;
//     //             beg -= 20;
//     //             if (beg < 0)
//     //             {
//     //                 beg = 0;
//     //             }

//     //             break;
//     //         case 113:
//     //             flag_for_cycle = 0;
//     //             break;
//     //     }

//     //     // cout << "DEBUG: beg=" << beg << ", cur=" << cur << endl;

//     //     // {
//     //     //     cout << "You are done " << endl;
//     //     //     flag_for_cycle = 0;
//     //     // }
//     //     system("cls");
//     // }

//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas3[i].a<<mas3[i].b<<mas3[i].c<<mas3[i].d<<mas3[i].e<<endl;
//     }

//     */
//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas[i].a<<mas[i].b<<mas[i].c<<mas[i].d<<endl;
//     }
//     */
//     // i=0;
//     /*while((i++)<4000)
//     {
//             //getchar();
//             cout<<mas2[i].a<<mas2[i].b<<mas2[i].c<<mas2[i].d<<endl;
//     }
//     */
//     // cout << sizeof(record) << endl
//     //      << sizeof(record1) << endl
//     //      << sizeof(record2) << endl
//     //      << sizeof(record3) << endl
//     //      << endl;
//     // printf("%d", getch());
//     // getch();
//     delete[] mas3;
//     delete[] index_array_int;
//     delete[] index_array_point;
//     delete[] B;
//     return 0;
// }

// // clang-format off

// // int main()
// // {
// //     system("chcp 866 > nul");
// //     FILE *fp;
// //     int flag_for_read = 1;
// //     fp = fopen("testBase4.dat", "rb");
// //     if (fp == NULL)
// //     {
// //         cout << "Ошибка открытия файл !" << endl;
// //         flag_for_read = 0;
// //     }
// //     if (!flag_for_read)
// //     {
// //         return 1;
// //     }
// //     record3 **index_array = new record3 *[4000];
// //     record tt[4000] = {0};
// //     record1 mas[4000] = {0};
// //     record2 mas2[4000] = {0};
// //     record3 *mas3 = new record3[4000];

// //     int i = 0, sum = 0;
// //     int ch[10];

// //     i = fread((record3 *)mas3, sizeof(record3), 4000, fp);
// //     for (int i = 0; i < 4000; i++)
// //     {
// //         index_array[i] = &mas3[i];
// //     }
// //     cout << i << endl;
// //     int beg = 0, cur = 20, flag_for_cycle = 1;

// //     heapSort(index_array, 4000);

// //     while (flag_for_cycle)
// //     {
// //         cout << endl;

// //         for (int j = beg; j < cur; j++)
// //         {
// //             cout << j + 1 << ": " << index_array[j]->fio << "\t"
// //                  << index_array[j]->street << "\t" <<
// //                  index_array[j]->house
// //                  << "\t" << index_array[j]->apartment << "\t"
// //                  << index_array[j]->settlement << endl;
// //         }
// //         cout << endl << "Press Y/y for continue: ";
// //         int count = getch();
// //         cout << endl;
// //         switch (count)
// //         {
// //             case 121:
// //                 if (cur < 4000)
// //                 {
// //                     beg = cur;
// //                     cur += 20;
// //                 }
// //                 if (cur > 4000)
// //                 {
// //                     cur = 4000;
// //                 }
// //                 break;
// //             case 110:

// //                 cur = beg;
// //                 beg -= 20;
// //                 if (beg < 0)
// //                 {
// //                     beg = 0;
// //                 }

// //                 break;
// //             case 113:
// //                 flag_for_cycle = 0;
// //                 break;
// //         }

// //         // cout << "DEBUG: beg=" << beg << ", cur=" << cur << endl;

// //         // {
// //         //     cout << "You are done " << endl;
// //         //     flag_for_cycle = 0;
// //         // }
// //         system("cls");
// //     }
// //     // i=0;
// //     /*while((i++)<4000)
// //     {
// //             //getchar();
// // cout<<mas3[i].a<<mas3[i].b<<mas3[i].c<<mas3[i].d<<mas3[i].e<<endl;
// //     }

// //     */
// //     // i=0;
// //     /*while((i++)<4000)
// //     {
// //             //getchar();
// //             cout<<mas[i].a<<mas[i].b<<mas[i].c<<mas[i].d<<endl;
// //     }
// //     */
// //     // i=0;
// //     /*while((i++)<4000)
// //     {
// //             //getchar();
// //             cout<<mas2[i].a<<mas2[i].b<<mas2[i].c<<mas2[i].d<<endl;
// //     }
// //     */
// //     //
// //
// cout<<sizeof(record)<<endl<<sizeof(record1)<<endl<<sizeof(record2)<<endl<<sizeof(record3)<<endl<<endl;
// //     // printf("%d",getch());
// //     // getch();
// //     delete[] mas3;
// //     delete[] index_array;
// //     return 0;
// // }

// // clang-format on
