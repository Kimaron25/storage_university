#include <conio.h>
#include <windows.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

void print_control();
void table();

struct record
{
    char author[12];
    char title[32];
    char publisher[16];
    short int year;
    short int num_of_page;
};

struct record1
{
    char a[30];
    short int b;
    char c[22];
    char d[10];
};

struct record2
{
    char a[30];
    unsigned short int b;
    char c[10];
    char d[22];
};

struct record3
{
    char fio[32];
    char street[18];
    short int house;
    short int apartment;
    char date_settlement[10];
};

typedef struct Vertex
{
    record3* data;
    int weight;
    struct Vertex* left;
    struct Vertex* right;
} Vertex;

void add_to_tree(record3* data, Vertex*& p)
{
    if (p == NULL)
    {
        p = (Vertex*)malloc(sizeof(Vertex));
        p->data = data;
        p->weight = 0;
        p->left = NULL;
        p->right = NULL;
    }
    else
    {
        // Сравниваем по ФИО для правильного порядка в дереве
        int cmp = strcmp(data->fio, p->data->fio);
        if (cmp < 0)
        {
            add_to_tree(data, p->left);
        }
        else
        {
            add_to_tree(data, p->right);
        }
    }
}

typedef struct queue
{
    record3 data;
    queue* next;
    queue* prev;
} queue;

void add_queue(queue** head, queue** tail, record3* value)
{
    queue* p = (queue*)malloc(sizeof(queue));
    p->data = (*value);
    p->next = NULL;
    p->prev = NULL;
    if (*head != NULL)
    {
        (*tail)->next = p;
        p->prev = (*tail);
    }
    else
    {
        *head = p;
    }
    *tail = p;
}

void ObhodLeftOnRight(Vertex* p, int* count)
{
    if (p != NULL)
    {
        ObhodLeftOnRight(p->left, count);

        std::cout << std::right << std::setw(4) << (*count) + 1 << " | "
                  << std::left << std::setw(30) << p->data->fio << " | "
                  << std::left << std::setw(24) << p->data->street << " | "
                  << std::right << std::setw(6) << p->data->house << " | "
                  << std::right << std::setw(7) << p->data->apartment << " | "
                  << std::right << std::setw(12) << p->data->date_settlement
                  << " |" << std::endl;
        (*count)++;

        ObhodLeftOnRight(p->right, count);
    }
}

int length_queue(queue* head)
{
    int count = 0;
    while (head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

std::string utf8_to_cp866(const std::string& utf8_str)
{
    int wide_len =
        MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
    std::wstring wide_str(wide_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0],
                        wide_len);

    int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1, nullptr,
                                        0, nullptr, nullptr);
    std::string cp866_str(cp866_len, 0);
    WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0], cp866_len,
                        nullptr, nullptr);

    return cp866_str;
}

void print_queue(queue* head_main, queue* tail_main, queue* head, int* k)
{
    system("cls");
    int beg = 0, cur = 20;
    int flag_for_cycle = 1;
    int total_items = length_queue(head_main);

    if (total_items == 0)
    {
        std::string empty_msg = "Нет данных для отображения!";
        std::string converted_empty = utf8_to_cp866(empty_msg);
        printf("%s\n", converted_empty.c_str());
        getch();
        return;
    }

    queue* current_page_start = head_main;

    while (flag_for_cycle)
    {
        cout << endl;
        cout << "\n";
        table();

        queue* temp = current_page_start;
        int items_printed = 0;

        for (int j = 0; j < 20 && temp != NULL; j++)
        {
            // Проверка на валидность данных
            if (strlen(temp->data.fio) > 0 &&
                strlen(temp->data.date_settlement) > 0)
            {
                std::cout << std::right << std::setw(4) << beg + j + 1 << " | "
                          << std::left << std::setw(30) << temp->data.fio
                          << " | " << std::left << std::setw(24)
                          << temp->data.street << " | " << std::right
                          << std::setw(6) << temp->data.house << " | "
                          << std::right << std::setw(7) << temp->data.apartment
                          << " | " << std::right << std::setw(12)
                          << temp->data.date_settlement << " |" << std::endl;
                items_printed++;
            }
            temp = temp->next;
        }

        if (items_printed == 0)
        {
            std::string no_data_msg = "Нет корректных данных для отображения!";
            std::string converted_no_data = utf8_to_cp866(no_data_msg);
            printf("%s\n", converted_no_data.c_str());
            flag_for_cycle = 0;
            getch();
            break;
        }

        print_control();

        int count = getch();
        switch (count)
        {
            case 'y':
                if (cur < total_items)
                {
                    for (int i = 0; i < 20 && current_page_start != NULL; i++)
                    {
                        current_page_start = current_page_start->next;
                    }
                    beg = cur;
                    cur += 20;
                    if (cur > total_items)
                        cur = total_items;
                }
                break;

            case 'n':
                if (beg > 0)
                {
                    for (int i = 0; i < 20 && current_page_start->prev != NULL;
                         i++)
                    {
                        current_page_start = current_page_start->prev;
                    }
                    cur = beg;
                    beg -= 20;
                    if (beg < 0)
                        beg = 0;
                }
                break;

            case 'q':
                flag_for_cycle = 0;
                break;
        }
        system("cls");
    }
}

void swaps(record3& a, record3& b)
{
    record3 temp = a;
    a = b;
    b = temp;
}

void FillInc(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        A[i] = i;
    }
}

int compareComposite(record3 a, record3 b)
{
    int settlementCompare = strcmp(a.date_settlement, b.date_settlement);
    if (settlementCompare != 0)
    {
        return settlementCompare;
    }
    return strcmp(a.street, b.street);
}

int compare_by_date_settlement_year(record3 arr, const char* target)
{
    return strncmp(arr.date_settlement + 6, target, 2);
}

int binarySearchFirstByYear(record3* arr, int* A, int n,
                            const char* target_year)
{
    int left = 0, right = n - 1;
    int result = -1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        int cmp = compare_by_date_settlement_year(arr[A[mid]], target_year);

        if (cmp == 0)
        {
            result = mid;
            right = mid - 1;
        }
        else if (cmp < 0)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return result;
}

int binarySearchFirstByYearV2(record3* arr, int* A, int size,
                              const char* target_year)
{
    int L = 0;
    int R = size - 1;
    int result = -1;

    while (L <= R)
    {
        int m = L + (R - L) / 2;

        int cmp = compare_by_date_settlement_year(arr[A[m]], target_year);

        if (cmp == 0)
        {
            result = m;
            R = m - 1;
        }
        else if (cmp < 0)
        {
            L = m + 1;
        }
        else
        {
            R = m - 1;
        }
    }

    if (result != -1)
    {
        std::string message = "Найден на позиции " + std::to_string(result);
        std::string converted = utf8_to_cp866(message);
        printf("%s\n", converted.c_str());
        return result;
    }
    else
    {
        std::string converted = utf8_to_cp866("Элемент не найден");
        printf("%s\n", converted.c_str());
        return -1;
    }
}

void input(char* B)
{
    for (int i = 0; i < 3; i++)
    {
        scanf("%c", &B[i]);
    }
}

void find_other_bs(record3* A, int* B, int pozition)
{
    int flag_out = 1;
    while (flag_out)
    {
        if (flag_out == 0)
        {
            return;
        }
    }
}
void Heap(record3* A, int* index, int L, int R)
{
    int X_index = index[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareComposite(A[index[j + 1]], A[index[j]]) > 0)
            j++;
        if (compareComposite(A[X_index], A[index[j]]) >= 0)
            break;
        index[i] = index[j];
        i = j;
    }
    index[i] = X_index;
}

void heapSort(record3* A, int* index, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        Heap(A, index, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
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

int compareYear_int(record3 a, record3 b)
{
    int compareYear = strncmp(a.date_settlement + 6, b.date_settlement + 6, 2);
    if (compareYear != 0)
    {
        return compareYear;
    }
    return compareYear;
}

void Heap_year(record3* A, int* index, int L, int R)
{
    int X_index = index[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareYear_int(A[index[j + 1]], A[index[j]]) > 0)
            j++;
        if (compareYear_int(A[X_index], A[index[j]]) >= 0)
            break;
        index[i] = index[j];
        i = j;
    }
    index[i] = X_index;
}

void heapSort_year(record3* A, int* index, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        Heap_year(A, index, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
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

int compareYear(record3* a, record3* b)
{
    int yearCompare =
        strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
    if (yearCompare != 0)
    {
        return yearCompare;
    }
    return yearCompare;
}

void Heap_for_array_point_year(record3** A, int L, int R)
{
    record3* X = A[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareYear(A[j + 1], A[j]) > 0)
            j++;
        if (compareYear(X, A[j]) >= 0)
            break;
        A[i] = A[j];
        i = j;
    }
    A[i] = X;
}

void heapSort_for_array_point_year(record3** A, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        Heap_for_array_point_year(A, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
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

int compare_by_date_settlement_year_point(record3* arr, const char* target)
{
    return strncmp(arr->date_settlement + 6, target, 2);
}

queue* binary_search2(record3** A, int size, char* x)
{
    queue* result_head = NULL;
    queue* result_tail = NULL;

    int L = 0;
    int R = size - 1;

    while (L < R)
    {
        int m = (L + R) / 2;
        int cmp = compare_by_date_settlement_year_point(A[m], x);

        if (cmp < 0)
        {
            L = m + 1;
        }
        else
        {
            R = m;
        }
    }

    if (compare_by_date_settlement_year_point(A[L], x) == 0)
    {
        int pos = L;
        while (pos < size &&
               compare_by_date_settlement_year_point(A[pos], x) == 0)
        {
            add_queue(&result_head, &result_tail, A[pos]);
            pos++;
        }
        return result_head;
    }
    else
    {
        return NULL;
    }
}
/*===========================================================================================*/
/*==========================================ТАБЛИЦА==========================================*/
/*===========================================================================================*/

void table()
{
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
void table_search()
{
    std::string header =
        "    # |           ФИО                   |         Улица            "
        "|     Дом| Квартира|Дата поселения|";
    std::string converted_header = utf8_to_cp866(header);
    std::cout << converted_header << std::endl;

    std::string separator =
        "------|---------------------------------|-------------------------"
        "-|--------|---------|--------------|";
    converted_header = utf8_to_cp866(separator);
    std::cout << converted_header << std::endl;
}

/*---------------------------------------------------------------------------------------------*/
/*---------------------------------ФУНКЦИИ-ДЛЯ-ИНДЕКСНОГО-МАССИВА-УКАЗАТЕЛЕЙ-------------------*/
/*---------------------------------------------------------------------------------------------*/

int compareComposite_for_array_point(record3* a, record3* b)
{
    int settlementCompare = strcmp(a->date_settlement, b->date_settlement);
    if (settlementCompare != 0)
    {
        return settlementCompare;
    }
    return strcmp(a->street, b->street);
}

void Heap_for_array_point(record3** A, int L, int R)
{
    record3* X = A[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareComposite_for_array_point(A[j + 1], A[j]) > 0)
            j++;
        if (compareComposite_for_array_point(X, A[j]) >= 0)
            break;
        A[i] = A[j];
        i = j;
    }
    A[i] = X;
}

void heapSort_for_array_point(record3** A, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        Heap_for_array_point(A, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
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

// void searchByYearInTree(Vertex* p, const char* target_year, int* count,
//                         int* found_count)
// {
//     if (p != NULL)
//     {
//         searchByYearInTree(p->left, target_year, count, found_count);

//         if (compare_by_date_settlement_year_point(p->data, target_year) == 0)
//         {
//             if (*found_count == 0)
//             {
//                 cout << endl << "\n";
//                 table();
//             }

//             std::cout << std::right << std::setw(4) << (*count) + 1 << " | "
//                       << std::left << std::setw(30) << p->data->fio << " | "
//                       << std::left << std::setw(24) << p->data->street << " |
//                       "
//                       << std::right << std::setw(6) << p->data->house << " |
//                       "
//                       << std::right << std::setw(7) << p->data->apartment
//                       << " | " << std::right << std::setw(12)
//                       << p->data->date_settlement << " |" << std::endl;
//             (*count)++;
//             (*found_count)++;
//         }

//         searchByYearInTree(p->right, target_year, count, found_count);
//     }
// }

// void collectSearchResults(Vertex* p, const char* target_year,
//                           queue** result_head, queue** result_tail)
// {
//     if (p != NULL)
//     {
//         collectSearchResults(p->left, target_year, result_head, result_tail);

//         if (compare_by_date_settlement_year_point(p->data, target_year) == 0)
//         {
//             add_queue(result_head, result_tail, p->data);
//         }

//         collectSearchResults(p->right, target_year, result_head,
//         result_tail);
//     }
// }

// void process_year(record3** source, int source_size, record3** dest, char*
// year,
//                   int* count)
// {
//     queue* search_results = binary_search2(source, source_size, year);

//     if (search_results == NULL)
//     {
//         *count = 0;
//         return;
//     }

//     queue* current = search_results;
//     int j = 0;
//     while (current != NULL && j < source_size)
//     {
//         dest[j] = &(current->data);
//         j++;
//         current = current->next;
//     }
//     *count = j;

//     // УБРАТЬ ЭТУ СОРТИРОВКУ - она нарушает порядок годов
//     // if (j > 0)
//     // {
//     //     heapSort_for_array_point(dest, j);
//     // }

//     current = search_results;
//     while (current != NULL)
//     {
//         queue* next = current->next;
//         free(current);
//         current = next;
//     }
// }

// void collectAllTreeData(Vertex* p, queue** data_head, queue** data_tail,
//                         int* count)
// {
//     if (p != NULL)
//     {
//         collectAllTreeData(p->left, data_head, data_tail, count);

//         add_queue(data_head, data_tail, p->data);
//         (*count)++;

//         collectAllTreeData(p->right, data_head, data_tail, count);
//     }
// }

// void freeTree(Vertex* p)
// {
//     if (p != NULL)
//     {
//         freeTree(p->left);
//         freeTree(p->right);
//         free(p);
//     }
// }
void print_control()
{
    std::string menu_text =
        "y - Вперед\n"
        "n - Назад\n"
        "q - к Меню\n";

    std::string converted_menu = utf8_to_cp866(menu_text);
    std::cout << converted_menu;
}

/*==============================================================================================*/
/*==============================================================================================*/
/*===============================ФУНКЦИИ=ДЛЯ=РАБОТЫ=С=ДЕРЕВЬЯМИ=================================*/
/*==============================================================================================*/
/*==============================================================================================*/

typedef struct WeightedRecord
{
    record3* data;
    int weight;
} WeightedRecord;

// Функция для поиска самого левого узла (начало обхода)
Vertex* findLeftmost(Vertex* node)
{
    while (node != NULL && node->left != NULL)
    {
        node = node->left;
    }
    return node;
}

// Функция для поиска следующего узла в порядке LNR
Vertex* findNextNode(Vertex* node)
{
    if (node == NULL)
        return NULL;

    // Если есть правое поддерево - идем в него и находим самый левый
    if (node->right != NULL)
    {
        return findLeftmost(node->right);
    }

    // Иначе поднимаемся до первого родителя, где мы в левом поддереве
    // В нашем случае нужно эмулировать это, так как нет parent указателей
    // Используем рекурсивный подход
    return NULL;  // Упростим для демонстрации
}

void extractSurname(const char* fio, char* surname, int maxLength)
{
    int i = 0;
    while (fio[i] != ' ' && fio[i] != '\0' && i < maxLength - 1)
    {
        surname[i] = fio[i];
        i++;
    }
    surname[i] = '\0';
}

WeightedRecord* calculateSurnameWeights(queue* head, int& count)
{
    if (head == NULL)
    {
        count = 0;
        return NULL;
    }

    std::unordered_map<std::string, int> surnameFrequency;
    queue* current = head;
    int totalCount = 0;

    while (current != NULL)
    {
        char surname[32];
        extractSurname(current->data.fio, surname, 32);
        surnameFrequency[std::string(surname)]++;
        totalCount++;
        current = current->next;
    }

    WeightedRecord* weightedRecords = new WeightedRecord[totalCount];
    current = head;
    count = 0;

    while (current != NULL)
    {
        weightedRecords[count].data = &(current->data);

        char surname[32];
        extractSurname(current->data.fio, surname, 32);
        weightedRecords[count].weight = surnameFrequency[std::string(surname)];

        count++;
        current = current->next;
    }

    return weightedRecords;
}

void HeapWeighted(WeightedRecord* A, int L, int R)
{
    WeightedRecord X = A[L];
    int i = L, j;

    while (1)
    {
        j = 2 * i + 1;

        if (j > R)
            break;

        if (j < R && A[j + 1].weight > A[j].weight)
        {
            j++;
        }

        if (X.weight >= A[j].weight)
            break;

        A[i] = A[j];
        i = j;
    }

    A[i] = X;
}

void heapSortWeightedDesc(WeightedRecord* A, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        HeapWeighted(A, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
        WeightedRecord tmp = A[0];
        A[0] = A[R];
        A[R] = tmp;

        R--;

        HeapWeighted(A, 0, R);
    }
}

void add_to_tree_with_weight(record3* data, int weight, Vertex*& p)
{
    if (p == NULL)
    {
        p = (Vertex*)malloc(sizeof(Vertex));
        p->data = data;
        p->weight = weight;
        p->left = NULL;
        p->right = NULL;
    }
    else
    {
        int cmp = strcmp(data->fio, p->data->fio);
        if (cmp < 0)
        {
            add_to_tree_with_weight(data, weight, p->left);
        }
        else
        {
            add_to_tree_with_weight(data, weight, p->right);
        }
    }
}

Vertex* buildTreeA2(WeightedRecord* weightedRecords, int count)
{
    if (count == 0)
        return NULL;

    Vertex* root = NULL;

    for (int i = 0; i < count; i++)
    {
        add_to_tree_with_weight(weightedRecords[i].data,
                                weightedRecords[i].weight, root);
    }

    return root;
}

// Структура для сохранения состояния обхода
typedef struct TreeIterator
{
    Vertex* current;
    Vertex* stack[100];  // стек для симуляции обхода
    int stack_size;
    int items_printed;
} TreeIterator;

// Инициализация итератора
void initTreeIterator(TreeIterator* iter, Vertex* root)
{
    iter->current = root;
    iter->stack_size = 0;
    iter->items_printed = 0;

    // Заполняем стек самыми левыми узлами
    Vertex* node = root;
    while (node != NULL)
    {
        iter->stack[iter->stack_size++] = node;
        node = node->left;
    }
}

// Получение следующего узла в порядке LNR
Vertex* getNextNode(TreeIterator* iter)
{
    if (iter->stack_size == 0)
        return NULL;

    // Берем узел с вершины стека
    Vertex* current = iter->stack[--iter->stack_size];

    // Добавляем правые поддеревья
    Vertex* node = current->right;
    while (node != NULL)
    {
        iter->stack[iter->stack_size++] = node;
        node = node->left;
    }

    return current;
}

void printSurnameStatistics(queue* head)
{
    if (head == NULL)
        return;

    std::unordered_map<std::string, int> surnameStats;
    queue* current = head;

    while (current != NULL)
    {
        char surname[32];
        extractSurname(current->data.fio, surname, 32);
        surnameStats[std::string(surname)]++;
        current = current->next;
    }

    std::vector<std::pair<std::string, int>> sortedStats(surnameStats.begin(),
                                                         surnameStats.end());
    std::sort(sortedStats.begin(), sortedStats.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    std::string stats_header = "Топ-10 самых частых фамилий:";
    std::string converted_header = utf8_to_cp866(stats_header);
    printf("%s\n", converted_header.c_str());

    std::string header = "Фамилия            | Количество | Вес";
    std::string converted_empty = utf8_to_cp866(header);
    printf("%s\n", converted_empty.c_str());

    for (int i = 0; i < std::min(10, (int)sortedStats.size()); i++)
    {
        cout << std::left << std::setw(18) << sortedStats[i].first << " | "
             << std::right << std::setw(10) << sortedStats[i].second << " | "
             << std::setw(3) << sortedStats[i].second << endl;
    }

    std::string str = "\nОбщая статистика:";
    std::string converted_str = utf8_to_cp866(str);
    printf("%s\n", converted_str.c_str());
    str = "Всего записей: ";
    converted_str = utf8_to_cp866(str);
    printf("%s", converted_str.c_str());
    cout << length_queue(head) << endl;
    str = "Уникальных фамилий: ";
    converted_str = utf8_to_cp866(str);
    printf("%s", converted_str.c_str());
    cout << sortedStats.size() << endl;
    str = "Самая частая фамилия: \"";
    converted_str = utf8_to_cp866(str);
    printf("%s", converted_str.c_str());
    cout << sortedStats[0].first << "\"";
    str = " (встречается ";
    converted_str = utf8_to_cp866(str);
    printf("%s", converted_str.c_str());
    str = " раз)";
    converted_str = utf8_to_cp866(str);
    cout << sortedStats[0].second << converted_str.c_str() << endl;
}

void ObhodLeftOnRightWithWeights(Vertex* p, int* count)
{
    if (p != NULL)
    {
        ObhodLeftOnRightWithWeights(p->left, count);

        std::cout << std::right << std::setw(4) << (*count) + 1 << " | "
                  << std::left << std::setw(30) << p->data->fio << " | "
                  << std::left << std::setw(24) << p->data->street << " | "
                  << std::right << std::setw(6) << p->data->house << " | "
                  << std::right << std::setw(7) << p->data->apartment << " | "
                  << std::right << std::setw(12) << p->data->date_settlement
                  << " |" << std::endl;
        (*count)++;

        ObhodLeftOnRightWithWeights(p->right, count);
    }
}

void ObhodLeftOnRightByPages(Vertex* root)
{
    if (root == NULL)
    {
        std::string empty_msg = "Дерево пустое!";
        std::string converted_empty = utf8_to_cp866(empty_msg);
        printf("%s\n", converted_empty.c_str());
        getch();
        return;
    }

    static TreeIterator iter;
    static bool first_call = true;

    if (first_call)
    {
        initTreeIterator(&iter, root);
        first_call = false;
    }

    int flag_for_cycle = 1;

    while (flag_for_cycle)
    {
        system("cls");
        cout << endl;
        std::string header = "Дерево - Страница (записи " +
                             std::to_string(iter.items_printed + 1) + "+):";
        std::string converted_header = utf8_to_cp866(header);
        printf("%s\n", converted_header.c_str());

        cout << "\n";
        table();

        int items_on_page = 0;

        while (items_on_page < 20)
        {
            Vertex* node = getNextNode(&iter);
            if (node == NULL)
                break;

            std::cout << std::right << std::setw(4) << iter.items_printed + 1
                      << " | " << std::left << std::setw(30) << node->data->fio
                      << " | " << std::left << std::setw(24)
                      << node->data->street << " | " << std::right
                      << std::setw(6) << node->data->house << " | "
                      << std::right << std::setw(7) << node->data->apartment
                      << " | " << std::right << std::setw(12)
                      << node->data->date_settlement << " |" << std::endl;

            iter.items_printed++;
            items_on_page++;
        }

        if (items_on_page == 0)
        {
            std::string complete_msg = "Обход завершен!";
            std::string converted_complete = utf8_to_cp866(complete_msg);
            printf("%s\n", converted_complete.c_str());
            first_call = true;
            flag_for_cycle = 0;
            complete_msg = "Нажмите любую клавишу...";
            converted_complete = utf8_to_cp866(complete_msg);
            cout << converted_complete.c_str();
            getch();
            break;
        }

        cout << "\n";
        if (items_on_page == 20)
        {
            std::string menu_text = "y - Следующие 20 записей\nq - Завершить\n";
            std::string converted_menu = utf8_to_cp866(menu_text);
            std::cout << converted_menu;
        }
        else
        {
            std::string menu_text = "q - Завершить (это последняя страница)\n";
            std::string converted_menu = utf8_to_cp866(menu_text);
            std::cout << converted_menu;
        }

        int choice = getch();
        switch (choice)
        {
            case 'y':
                if (items_on_page == 20)
                {
                    // Продолжаем со следующей страницы
                    break;
                }
                else
                {
                    flag_for_cycle = 0;
                    first_call = true;
                }
                break;

            case 'q':
                flag_for_cycle = 0;
                first_call = true;
                break;

            default:
                break;
        }
    }
}

void table_with_weights()
{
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

// Поиск в дереве по первым 3 буквам фамилии
void searchBySurnamePrefix(Vertex* p, const char* prefix, queue** result_head,
                           queue** result_tail, int* found_count)
{
    if (p == NULL)
        return;

    searchBySurnamePrefix(p->left, prefix, result_head, result_tail,
                          found_count);

    char surname[32];
    extractSurname(p->data->fio, surname, 32);

    if (strncmp(surname, prefix, 3) == 0)
    {
        add_queue(result_head, result_tail, p->data);
        (*found_count)++;
    }

    searchBySurnamePrefix(p->right, prefix, result_head, result_tail,
                          found_count);
}

void interactiveSurnameSearch(Vertex* tree_root)
{
    if (tree_root == NULL)
    {
        std::string empty_msg = "Дерево пустое!";
        std::string converted_empty = utf8_to_cp866(empty_msg);
        printf("%s\n", converted_empty.c_str());
        getch();
        return;
    }

    system("cls");
    std::string prompt = "Введите первые 3 буквы фамилии: ";
    std::string converted_prompt = utf8_to_cp866(prompt);
    printf("%s", converted_prompt.c_str());

    char prefix[4];
    scanf("%3s", prefix);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    queue* search_results = NULL;
    queue* search_tail = NULL;
    int found_count = 0;

    searchBySurnamePrefix(tree_root, prefix, &search_results, &search_tail,
                          &found_count);

    // Вывод результатов
    system("cls");
    if (found_count == 0)
    {
        std::string not_found = "Записей с фамилией начинающейся на \"" +
                                std::string(prefix) + "\" не найдено!";
        std::string converted_nf = utf8_to_cp866(not_found);
        printf("%s\n", converted_nf.c_str());
    }
    else
    {
        std::string str;
        std::string converted_str;
        std::string header =
            "Результаты поиска по фамилии \"" + std::string(prefix) + "\":";
        std::string converted_header = utf8_to_cp866(header);
        printf("%s\n", converted_header.c_str());

        cout << "\n";
        table();

        int count = 0;
        queue* current = search_results;
        while (current != NULL)
        {
            std::cout << std::right << std::setw(4) << count + 1 << " | "
                      << std::left << std::setw(30) << current->data.fio
                      << " | " << std::left << std::setw(24)
                      << current->data.street << " | " << std::right
                      << std::setw(6) << current->data.house << " | "
                      << std::right << std::setw(7) << current->data.apartment
                      << " | " << std::right << std::setw(12)
                      << current->data.date_settlement << " |" << std::endl;
            count++;
            current = current->next;
        }

        str = "\nНайдено записей: ";
        converted_str = utf8_to_cp866(str);
        printf("%s\n", converted_str.c_str());
        cout << found_count << endl;

        current = search_results;
        while (current != NULL)
        {
            queue* next = current->next;
            free(current);
            current = next;
        }
    }

    std::string str = "\nНажмите любую клавишу для продолжения...";
    std::string converted_str = utf8_to_cp866(str);
    printf("%s\n", converted_str.c_str());
    cout << getch();
}

void freeTree(Vertex* p)
{
    if (p != NULL)
    {
        freeTree(p->left);
        freeTree(p->right);
        free(p);
    }
}

/*==============================================================================================*/
/*==============================================================================================*/
/*==============================================================================================*/
/*==============================================================================================*/

void menu(record3* mas3, record3** index_array_point, int* index_array_int,
          char* B, int* index_search)
{
    int flag_return = 1;
    while (1)
    {
        if (flag_return != 1)
        {
            return;
        }
        system("cls");
        std::string menu_text =
            "Меню:\n"
            "1 - Показать отсортированную таблицу\n"
            "2 - Показать неотсортированную таблицу\n"
            "3 - Поиск записи в неотсортированной таблице\n"
            "4 - Поиск записи в отсортированной таблице\n"
            "5 - Двоичный поиск\n"
            "6 - Вывод дерева А1\n"
            "q - Выйти из программы\n"
            "Выберите опцию: ";

        std::string converted_menu = utf8_to_cp866(menu_text);
        std::cout << converted_menu;
        int button = getch();
        switch (button)
        {
            case '1':
            {
                system("cls");
                int beg = 0, cur = 20, flag_for_cycle = 1;
                if (flag_for_cycle != 1)
                {
                    return;
                }
                while (flag_for_cycle)
                {
                    cout << endl;
                    cout << "\n";
                    table();
                    for (int j = beg; j < cur; j++)
                    {
                        std::cout
                            << std::right << std::setw(4) << j + 1 << " | "
                            << std::left << std::setw(30)
                            << index_array_point[j]->fio << " | " << std::left
                            << std::setw(24) << index_array_point[j]->street
                            << " | " << std::right << std::setw(6)
                            << index_array_point[j]->house << " | "
                            << std::right << std::setw(7)
                            << index_array_point[j]->apartment << " | "
                            << std::right << std::setw(12)
                            << index_array_point[j]->date_settlement << " |"
                            << std::endl;
                    }
                    cout << "\n\n" << endl;
                    print_control();
                    int count = getch();
                    // cout << endl;
                    switch (count)
                    {
                        case 121:
                            if (cur < 4000)
                            {
                                beg = cur;
                                cur += 20;
                            }
                            if (cur > 4000)
                            {
                                cur = 4000;
                            }
                            break;
                        case 110:

                            cur = beg;
                            beg -= 20;
                            if (beg < 0)
                            {
                                beg = 0;
                            }
                            break;
                        case 113:
                            flag_for_cycle = 0;
                            break;
                    }
                    system("cls");
                }
                break;
            }
            case '2':
            {
                system("cls");
                int beg = 0, cur = 20, flag_for_cycle = 1;
                while (flag_for_cycle)
                {
                    cout << endl;
                    cout << "\n";
                    table();
                    for (int j = beg; j < cur; j++)
                    {
                        std::cout << std::right << std::setw(4) << j + 1
                                  << " | " << std::left << std::setw(30)
                                  << mas3[j].fio << " | " << std::left
                                  << std::setw(24) << mas3[j].street << " | "
                                  << std::right << std::setw(6) << mas3[j].house
                                  << " | " << std::right << std::setw(7)
                                  << mas3[j].apartment << " | " << std::right
                                  << std::setw(12) << mas3[j].date_settlement
                                  << " |" << std::endl;
                    }
                    cout << "\n\n" << endl;
                    print_control();
                    int count = getch();
                    cout << endl;
                    switch (count)
                    {
                        case 121:
                            if (cur < 4000)
                            {
                                beg = cur;
                                cur += 20;
                            }
                            if (cur > 4000)
                            {
                                cur = 4000;
                            }
                            break;
                        case 110:

                            cur = beg;
                            beg -= 20;
                            if (beg < 0)
                            {
                                beg = 0;
                            }

                            break;
                        case 113:
                            flag_for_cycle = 0;
                            break;
                    }

                    system("cls");
                }
                break;
            }
            case '3':
            {
                system("cls");
                int count = 0;
                scanf("%d", &count);
                system("cls");
                int first = (count / 20) * 20 + 1;
                int last = first + 19;
                if (last > 4000)
                {
                    first = 4000 - 19;
                    last = 4000;
                }
                table_search();
                for (int i = first; i < count; i++)
                {
                    std::cout << std::right << std::setw(6) << i << "| "
                              << std::left << std::setw(30) << mas3[i - 1].fio
                              << " | " << std::left << std::setw(24)
                              << mas3[i - 1].street << " | " << std::right
                              << std::setw(6) << mas3[i - 1].house << " | "
                              << std::right << std::setw(7)
                              << mas3[i - 1].apartment << " | " << std::right
                              << std::setw(12) << mas3[i - 1].date_settlement
                              << " | " << std::endl;
                }
                std::cout << std::right << "[ " << std::setw(4) << count << "| "
                          << std::left << std::setw(30) << mas3[count - 1].fio
                          << " | " << std::left << std::setw(24)
                          << mas3[count - 1].street << " | " << std::right
                          << std::setw(6) << mas3[count - 1].house << " | "
                          << std::right << std::setw(7)
                          << mas3[count - 1].apartment << " | " << std::right
                          << std::setw(12) << mas3[count - 1].date_settlement
                          << " | ]" << std::endl;
                for (int i = count + 1; i <= last; i++)
                {
                    std::cout << std::right << std::setw(6) << i << "| "
                              << std::left << std::setw(30) << mas3[i - 1].fio
                              << " | " << std::left << std::setw(24)
                              << mas3[i - 1].street << " | " << std::right
                              << std::setw(6) << mas3[i - 1].house << " | "
                              << std::right << std::setw(7)
                              << mas3[i - 1].apartment << " | " << std::right
                              << std::setw(12) << mas3[i - 1].date_settlement
                              << " | " << std::endl;
                }
                cout << "\n\n" << endl;
                std::string menu_text = "q - к Меню\n";
                std::string converted_menu = utf8_to_cp866(menu_text);
                std::cout << converted_menu;
                int ret = getch();
                switch (ret)
                {
                    case 113:
                        break;
                }
                system("cls");
                break;
            }
            case '4':
            {
                system("cls");
                int count = 0;
                scanf("%d", &count);
                system("cls");
                int first = (count / 20) * 20 + 1;
                int last = first + 19;
                if (last > 4000)
                {
                    first = 4000 - 19;
                    last = 4000;
                }
                table_search();
                for (int i = first; i < count; i++)
                {
                    std::cout
                        << std::right << std::setw(6) << i << "| " << std::left
                        << std::setw(30) << index_array_point[i - 1]->fio
                        << " | " << std::left << std::setw(24)
                        << index_array_point[i - 1]->street << " | "
                        << std::right << std::setw(6)
                        << index_array_point[i - 1]->house << " | "
                        << std::right << std::setw(7)
                        << index_array_point[i - 1]->apartment << " | "
                        << std::right << std::setw(12)
                        << index_array_point[i - 1]->date_settlement << " | "
                        << std::endl;
                }
                std::cout << std::right << "[ " << std::setw(4) << count << "| "
                          << std::left << std::setw(30)
                          << index_array_point[count - 1]->fio << " | "
                          << std::left << std::setw(24)
                          << index_array_point[count - 1]->street << " | "
                          << std::right << std::setw(6)
                          << index_array_point[count - 1]->house << " | "
                          << std::right << std::setw(7)
                          << index_array_point[count - 1]->apartment << " | "
                          << std::right << std::setw(12)
                          << index_array_point[count - 1]->date_settlement
                          << " | ]" << std::endl;
                for (int i = count + 1; i <= last; i++)
                {
                    std::cout
                        << std::right << std::setw(6) << i << "| " << std::left
                        << std::setw(30) << index_array_point[i - 1]->fio
                        << " | " << std::left << std::setw(24)
                        << index_array_point[i - 1]->street << " | "
                        << std::right << std::setw(6)
                        << index_array_point[i - 1]->house << " | "
                        << std::right << std::setw(7)
                        << index_array_point[i - 1]->apartment << " | "
                        << std::right << std::setw(12)
                        << index_array_point[i - 1]->date_settlement << " | "
                        << std::endl;
                }
                cout << "\n\n" << endl;
                std::string menu_text = "q - к Меню\n";
                std::string converted_menu = utf8_to_cp866(menu_text);
                std::cout << converted_menu;
                int ret = getch();
                switch (ret)
                {
                    case 113:
                        break;
                }
                system("cls");
                break;
            }
            case '5':
            {
                system("cls");

                record3** sorted_by_year_array = new record3*[4000];
                for (int i = 0; i < 4000; i++)
                {
                    sorted_by_year_array[i] = &mas3[i];
                }
                heapSort_for_array_point_year(sorted_by_year_array, 4000);

                std::string prompt =
                    "Введите год для поиска (2 цифры, например 93): ";
                std::string converted_prompt = utf8_to_cp866(prompt);
                printf("%s", converted_prompt.c_str());

                char search_year[3];
                input(search_year);

                queue* search_results =
                    binary_search2(sorted_by_year_array, 4000, search_year);

                delete[] sorted_by_year_array;

                if (search_results == NULL)
                {
                    std::string not_found = "Записей за " +
                                            std::string(search_year) +
                                            " год не найдено!";
                    std::string converted_nf = utf8_to_cp866(not_found);
                    printf("%s\n", converted_nf.c_str());
                    getch();
                }
                else
                {
                    int result_count = length_queue(search_results);
                    record3** temp_array = new record3*[result_count];

                    queue* current = search_results;
                    for (int i = 0; i < result_count && current != NULL; i++)
                    {
                        temp_array[i] = &(current->data);
                        current = current->next;
                    }

                    heapSort_for_array_point(temp_array, result_count);

                    queue* sorted_head = NULL;
                    queue* sorted_tail = NULL;
                    for (int i = 0; i < result_count; i++)
                    {
                        add_queue(&sorted_head, &sorted_tail, temp_array[i]);
                    }

                    delete[] temp_array;

                    current = search_results;
                    while (current != NULL)
                    {
                        queue* next = current->next;
                        free(current);
                        current = next;
                    }

                    int count_for_table = 0;
                    print_queue(sorted_head, sorted_tail, sorted_head,
                                &count_for_table);

                    current = sorted_head;
                    while (current != NULL)
                    {
                        queue* next = current->next;
                        free(current);
                        current = next;
                    }
                }
                break;
            }
            case '6':
            {
                int* W = (int*)malloc(5 * sizeof(int));
                char** V = (char**)malloc(5 * sizeof(char*));

                system("cls");

                record3** sorted_by_year_array = new record3*[4000];
                for (int i = 0; i < 4000; i++)
                {
                    sorted_by_year_array[i] = &mas3[i];
                }
                heapSort_for_array_point_year(sorted_by_year_array, 4000);

                std::string prompt =
                    "Введите год для поиска (2 цифры, например 93): ";
                std::string converted_prompt = utf8_to_cp866(prompt);
                printf("%s", converted_prompt.c_str());

                char search_year[3];
                input(search_year);

                queue* search_results =
                    binary_search2(sorted_by_year_array, 4000, search_year);
                delete[] sorted_by_year_array;

                if (search_results == NULL)
                {
                    std::string not_found = "Записей за " +
                                            std::string(search_year) +
                                            " год не найдено!";
                    std::string converted_nf = utf8_to_cp866(not_found);
                    printf("%s\n", converted_nf.c_str());
                    getch();
                }
                else
                {
                    int weightedCount;
                    WeightedRecord* weightedRecords =
                        calculateSurnameWeights(search_results, weightedCount);

                    if (weightedCount > 0)
                    {
                        heapSortWeightedDesc(weightedRecords, weightedCount);

                        printSurnameStatistics(search_results);
                        std::string str =
                            "\nНажмите любую клавишу для продолжения...";
                        std::string converted_str = utf8_to_cp866(str);
                        cout << converted_str.c_str();
                        getch();

                        Vertex* weightedTree =
                            buildTreeA2(weightedRecords, weightedCount);

                        system("cls");
                        std::string header =
                            "Дерево из результатов поиска за " +
                            std::string(search_year) + " год:";
                        std::string converted_header = utf8_to_cp866(header);
                        printf("%s\n", converted_header.c_str());

                        cout << "\n";
                        table();

                        int count_display = 0;
                        ObhodLeftOnRightByPages(weightedTree);

                        str =
                            "\n\nХотите выполнить поиск по фамилии в этом "
                            "дереве? (y/n): ";
                        converted_str = utf8_to_cp866(str);

                        cout << converted_str.c_str();
                        int choice = getch();

                        if (choice == 'y' || choice == 'Y')
                        {
                            interactiveSurnameSearch(weightedTree);
                        }

                        freeTree(weightedTree);
                        delete[] weightedRecords;
                    }

                    queue* temp = search_results;
                    while (temp != NULL)
                    {
                        queue* next = temp->next;
                        free(temp);
                        temp = next;
                    }
                    std::string str =
                        "\nНажмите любую клавишу для возврата в меню...";
                    std::string converted_str = utf8_to_cp866(str);
                    cout << converted_str.c_str();
                    getch();
                }

                for (int i = 0; i < 5; i++)
                {
                    free(V[i]);
                }
                free(V);
                free(W);

                break;
            }
            case 'q':
            {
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

int main()
{
    system("chcp 866 > nul");
    FILE* fp;
    int flag_for_read = 1;
    fp = fopen("testBase4.dat", "rb");
    if (fp == NULL)
    {
        cout << "Ошибка открытия файл !" << endl;
        flag_for_read = 0;
    }
    if (!flag_for_read)
    {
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
    for (int i = 0; i < 4000; i++)
    {
        index_array_point[i] = &mas3[i];
    }

    for (int i = 0; i < 4000; i++)
    {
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
