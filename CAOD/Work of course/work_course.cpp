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

const int RECORD_COUNT = 4000;
const int PAGE_SIZE = 20;

enum SortField
{
    COMPOSITE,
    YEAR_ONLY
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

typedef struct queue
{
    record3 data;
    queue* next;
    queue* prev;
} queue;

typedef struct WeightedRecord
{
    record3* data;
    int weight;
} WeightedRecord;

typedef struct TreeIterator
{
    Vertex* current;
    Vertex* stack[100];
    int stack_size;
    int items_printed;
} TreeIterator;

void print_control();
void table();
void table_search();
std::string utf8_to_cp866(const std::string& utf8_str);
void input(char* B);

void print_record_table(record3* record, int index, bool show_index = true);
void print_record_table(const record3& record, int index,
                        bool show_index = true);
template <typename T>
void paginated_display(T* data, int total_items,
                       std::function<void(T*, int)> print_func,
                       const std::string& title = "");
void show_single_record(record3* records, int index, bool show_context = true,
                        const std::string& title = "");

int compare_records(const record3& a, const record3& b, SortField field);
int compare_records(record3* a, record3* b, SortField field);
int compare_by_date_settlement_year_point(record3* arr, const char* target);

template <typename T>
void heapify(T* A, int* index, int L, int R, SortField field);
template <typename T>
void heap_sort(T* A, int* index, int n, SortField field);
void heapSort_for_array_point(record3** A, int n);

void add_queue(queue** head, queue** tail, record3* value);
int length_queue(queue* head);
void print_queue(queue* head_main, queue* tail_main, queue* head, int* k);

void add_to_tree(record3* data, Vertex*& p);
void add_to_tree_with_weight(record3* data, int weight, Vertex*& p);
void ObhodLeftOnRight(Vertex* p, int* count);
void freeTree(Vertex* p);
void initTreeIterator(TreeIterator* iter, Vertex* root);
Vertex* getNextNode(TreeIterator* iter);
void ObhodLeftOnRightByPages(Vertex* root);

queue* binary_search2(record3** A, int size, char* x);
void extractSurname(const char* fio, char* surname, int maxLength);
void searchBySurnamePrefix(Vertex* p, const char* prefix, queue** result_head,
                           queue** result_tail, int* found_count);
void interactiveSurnameSearch(Vertex* tree_root);

WeightedRecord* calculateSurnameWeights(queue* head, int& count);
void heapSortWeightedDesc(WeightedRecord* A, int n);
Vertex* buildTreeA2(WeightedRecord* weightedRecords, int count);
void printSurnameStatistics(queue* head);

void show_sorted_table(record3** index_array_point);
void show_unsorted_table(record3* mas3);
void handle_binary_search(record3* mas3);
void menu(record3* mas3, record3** index_array_point, int* index_array_int,
          char* B, int* index_search);

void print_control()
{
    std::string menu_text =
        "y - Вперед\n"
        "n - Назад\n"
        "q - к Меню\n";

    std::string converted_menu = utf8_to_cp866(menu_text);
    std::cout << converted_menu;
}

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

void input(char* B)
{
    std::string input_str;
    std::getline(std::cin, input_str);

    input_str.erase(0, input_str.find_first_not_of(" \t\n\r"));
    input_str.erase(input_str.find_last_not_of(" \t\n\r") + 1);

    if (input_str.length() >= 2)
    {
        B[0] = input_str[0];
        B[1] = input_str[1];
    }
    else if (input_str.length() == 1)
    {
        B[0] = '0';
        B[1] = input_str[0];
    }
    else
    {
        B[0] = '0';
        B[1] = '0';
    }
    B[2] = '\0';
}

void print_record_table(record3* record, int index, bool show_index)
{
    if (show_index)
    {
        std::cout << std::right << std::setw(4) << index << " | ";
    }

    std::cout << std::left << std::setw(30) << record->fio << " | " << std::left
              << std::setw(24) << record->street << " | " << std::right
              << std::setw(6) << record->house << " | " << std::right
              << std::setw(7) << record->apartment << " | " << std::right
              << std::setw(12) << record->date_settlement << " |" << std::endl;
}

void print_record_table(const record3& record, int index, bool show_index)
{
    if (show_index)
    {
        std::cout << std::right << std::setw(4) << index << " | ";
    }

    std::cout << std::left << std::setw(30) << record.fio << " | " << std::left
              << std::setw(24) << record.street << " | " << std::right
              << std::setw(6) << record.house << " | " << std::right
              << std::setw(7) << record.apartment << " | " << std::right
              << std::setw(12) << record.date_settlement << " |" << std::endl;
}

template <typename T>
void paginated_display(T* data, int total_items,
                       std::function<void(T*, int)> print_func,
                       const std::string& title)
{
    system("cls");
    int beg = 0;
    int flag_for_cycle = 1;

    if (total_items == 0)
    {
        std::string empty_msg = "Нет данных для отображения!";
        std::string converted_empty = utf8_to_cp866(empty_msg);
        printf("%s\n", converted_empty.c_str());
        getch();
        return;
    }

    while (flag_for_cycle)
    {
        cout << endl;
        if (!title.empty())
        {
            std::string converted_title = utf8_to_cp866(title);
            printf("%s\n", converted_title.c_str());
        }
        cout << "\n";
        table();

        for (int j = beg; j < std::min(beg + PAGE_SIZE, total_items); j++)
        {
            print_func(&data[j], j + 1);
        }

        cout << "\n\n";
        print_control();

        int count = getch();
        switch (count)
        {
            case 'y':
                if (beg + PAGE_SIZE < total_items)
                {
                    beg += PAGE_SIZE;
                }
                break;
            case 'n':
                if (beg > 0)
                {
                    beg -= PAGE_SIZE;
                }
                break;
            case 'q':
                flag_for_cycle = 0;
                break;
        }
        system("cls");
    }
}

void show_single_record(record3* records, int index, bool show_context,
                        const std::string& title)
{
    if (!title.empty())
    {
        std::string converted_title = utf8_to_cp866(title);
        printf("%s\n", converted_title.c_str());
    }

    if (show_context)
    {
        int first = (index / PAGE_SIZE) * PAGE_SIZE;
        int last = std::min(first + PAGE_SIZE - 1, RECORD_COUNT - 1);

        table_search();
        for (int i = first; i < index; i++)
        {
            std::cout << std::right << std::setw(6) << i + 1 << "| ";
            print_record_table(records[i], i + 1, false);
        }

        std::cout << "[ " << std::right << std::setw(4) << index + 1 << "| "
                  << std::left << std::setw(30) << records[index].fio << " | "
                  << std::left << std::setw(24) << records[index].street
                  << " | " << std::right << std::setw(6) << records[index].house
                  << " | " << std::right << std::setw(7)
                  << records[index].apartment << " | " << std::right
                  << std::setw(12) << records[index].date_settlement << " |]"
                  << std::endl;

        for (int i = index + 1; i <= last; i++)
        {
            std::cout << std::right << std::setw(6) << i + 1 << "| ";
            print_record_table(records[i], i + 1, false);
        }
    }
    else
    {
        table_search();
        print_record_table(records[index], index + 1);
    }
}

int compare_records(const record3& a, const record3& b, SortField field)
{
    switch (field)
    {
        case COMPOSITE:
        {
            int settlementCompare =
                strcmp(a.date_settlement, b.date_settlement);
            return (settlementCompare != 0) ? settlementCompare
                                            : strcmp(a.street, b.street);
        }
        case YEAR_ONLY:
            return strncmp(a.date_settlement + 6, b.date_settlement + 6, 2);
        default:
            return 0;
    }
}

int compare_records(record3* a, record3* b, SortField field)
{
    return compare_records(*a, *b, field);
}

int compare_by_date_settlement_year_point(record3* arr, const char* target)
{
    return strncmp(arr->date_settlement + 6, target, 2);
}

template <typename T>
void heapify(T* A, int* index, int L, int R, SortField field)
{
    int X_index = index[L];
    int i = L, j;

    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;

        if (j < R && compare_records(A[index[j + 1]], A[index[j]], field) > 0)
        {
            j++;
        }

        if (compare_records(A[X_index], A[index[j]], field) >= 0)
            break;

        index[i] = index[j];
        i = j;
    }
    index[i] = X_index;
}

template <typename T>
void heap_sort(T* A, int* index, int n, SortField field)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        heapify(A, index, L, n - 1, field);
    }

    int R = n - 1;
    while (R > 0)
    {
        std::swap(index[0], index[R]);
        R--;
        heapify(A, index, 0, R, field);
    }
}

void Heap(record3* A, int* index, int L, int R)
{
    heapify(A, index, L, R, COMPOSITE);
}

void heapSort(record3* A, int* index, int n)
{
    heap_sort(A, index, n, COMPOSITE);
}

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

void print_queue(queue* head_main, queue* tail_main, queue* head, int* k)
{
    system("cls");
    int beg = 0, cur = PAGE_SIZE;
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

        for (int j = 0; j < PAGE_SIZE && temp != NULL; j++)
        {
            if (strlen(temp->data.fio) > 0 &&
                strlen(temp->data.date_settlement) > 0)
            {
                print_record_table(temp->data, beg + j + 1);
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
                    for (int i = 0; i < PAGE_SIZE && current_page_start != NULL;
                         i++)
                    {
                        current_page_start = current_page_start->next;
                    }
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > total_items)
                        cur = total_items;
                }
                break;

            case 'n':
                if (beg > 0)
                {
                    for (int i = 0;
                         i < PAGE_SIZE && current_page_start->prev != NULL; i++)
                    {
                        current_page_start = current_page_start->prev;
                    }
                    cur = beg;
                    beg -= PAGE_SIZE;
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

void ObhodLeftOnRight(Vertex* p, int* count)
{
    if (p != NULL)
    {
        ObhodLeftOnRight(p->left, count);
        print_record_table(p->data, (*count) + 1);
        (*count)++;
        ObhodLeftOnRight(p->right, count);
    }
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

void initTreeIterator(TreeIterator* iter, Vertex* root)
{
    iter->current = root;
    iter->stack_size = 0;
    iter->items_printed = 0;

    Vertex* node = root;
    while (node != NULL)
    {
        iter->stack[iter->stack_size++] = node;
        node = node->left;
    }
}

Vertex* getNextNode(TreeIterator* iter)
{
    if (iter->stack_size == 0)
        return NULL;

    Vertex* current = iter->stack[--iter->stack_size];

    Vertex* node = current->right;
    while (node != NULL)
    {
        iter->stack[iter->stack_size++] = node;
        node = node->left;
    }

    return current;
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

        while (items_on_page < PAGE_SIZE)
        {
            Vertex* node = getNextNode(&iter);
            if (node == NULL)
                break;

            print_record_table(node->data, iter.items_printed + 1);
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
        if (items_on_page == PAGE_SIZE)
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
                if (items_on_page == PAGE_SIZE)
                {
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
    std::string prompt = "Введите фамилию: ";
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

    system("cls");
    if (found_count == 0)
    {
        std::string not_found = "Записей с фамилией начинающейся не найдено!";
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
            print_record_table(current->data, count + 1);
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
    getch();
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

void Heap_for_array_point_year(record3** A, int L, int R)
{
    record3* X = A[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compare_records(A[j + 1], A[j], YEAR_ONLY) > 0)
            j++;
        if (compare_records(X, A[j], YEAR_ONLY) >= 0)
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

int compareComposite_for_array_point(record3* a, record3* b)
{
    return compare_records(a, b, COMPOSITE);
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

void show_sorted_table(record3** index_array_point)
{
    auto print_func = [](record3** record, int index)
    { print_record_table(*record, index); };

    paginated_display<record3*>(index_array_point, RECORD_COUNT, print_func,
                                "Отсортированная таблица");
}

void show_unsorted_table(record3* mas3)
{
    auto print_func = [](record3* record, int index)
    { print_record_table(record, index); };

    paginated_display<record3>(mas3, RECORD_COUNT, print_func,
                               "Неотсортированная таблица");
}

void handle_binary_search(record3* mas3)
{
    system("cls");

    record3** sorted_by_year_array = new record3*[RECORD_COUNT];
    for (int i = 0; i < RECORD_COUNT; i++)
    {
        sorted_by_year_array[i] = &mas3[i];
    }
    heapSort_for_array_point_year(sorted_by_year_array, RECORD_COUNT);

    std::string prompt = "Введите год для поиска (2 цифры, например 93): ";
    std::string converted_prompt = utf8_to_cp866(prompt);
    printf("%s", converted_prompt.c_str());

    char search_year[3];
    input(search_year);

    std::cout << "Ищем год: '" << search_year[0] << search_year[1] << "'"
              << std::endl;

    queue* search_results =
        binary_search2(sorted_by_year_array, RECORD_COUNT, search_year);

    delete[] sorted_by_year_array;

    if (search_results == NULL)
    {
        std::string not_found =
            "Записей за " + std::string(search_year) + " год не найдено!";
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
        print_queue(sorted_head, sorted_tail, sorted_head, &count_for_table);

        current = sorted_head;
        while (current != NULL)
        {
            queue* next = current->next;
            free(current);
            current = next;
        }
    }
}

void menu(record3* mas3, record3** index_array_point, char* B,
          int* index_search)
{
    int flag_return = 1;

    while (flag_return)
    {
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
                show_sorted_table(index_array_point);
                break;

            case '2':
                show_unsorted_table(mas3);
                break;

            case '3':
            case '4':
            {
                system("cls");
                std::string prompt = "Введите номер записи (1-4000): ";
                std::string converted_prompt = utf8_to_cp866(prompt);
                printf("%s", converted_prompt.c_str());

                int record_num;
                scanf("%d", &record_num);

                if (record_num < 1 || record_num > RECORD_COUNT)
                {
                    std::string error_msg = "Неверный номер записи!";
                    std::string converted_error = utf8_to_cp866(error_msg);
                    printf("%s\n", converted_error.c_str());
                    getch();
                    break;
                }

                system("cls");
                if (button == '3')
                {
                    show_single_record(mas3, record_num - 1, true,
                                       "Неотсортированная таблица - Запись " +
                                           std::to_string(record_num));
                }
                else
                {
                    record3* temp_records = new record3[RECORD_COUNT];
                    for (int i = 0; i < RECORD_COUNT; i++)
                    {
                        temp_records[i] = *index_array_point[i];
                    }
                    show_single_record(temp_records, record_num - 1, true,
                                       "Отсортированная таблица - Запись " +
                                           std::to_string(record_num));
                    delete[] temp_records;
                }

                std::string menu_text = "\nq - к Меню\n";
                std::string converted_menu = utf8_to_cp866(menu_text);
                std::cout << converted_menu;
                getch();
                break;
            }

            case '5':
                handle_binary_search(mas3);
                break;

            case '6':
            {
                int* W = (int*)malloc(5 * sizeof(int));
                char** V = (char**)malloc(5 * sizeof(char*));

                system("cls");

                record3** sorted_by_year_array = new record3*[RECORD_COUNT];
                for (int i = 0; i < RECORD_COUNT; i++)
                {
                    sorted_by_year_array[i] = &mas3[i];
                }
                heapSort_for_array_point_year(sorted_by_year_array,
                                              RECORD_COUNT);

                std::string prompt =
                    "Введите год для поиска (2 цифры, например 93): ";
                std::string converted_prompt = utf8_to_cp866(prompt);
                printf("%s", converted_prompt.c_str());

                char search_year[3];
                input(search_year);

                queue* search_results = binary_search2(
                    sorted_by_year_array, RECORD_COUNT, search_year);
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
                flag_return = 0;
                system("cls");
                printf("DONE");
                break;
        }
    }
}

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
    record3** index_array_point = new record3*[RECORD_COUNT];
    record3* mas3 = new record3[RECORD_COUNT];

    char* B = (char*)malloc(3 * sizeof(char));
    int* index_search = (int*)calloc(1000, sizeof(int));

    int* index_array_int = new int[RECORD_COUNT];

    int i = 0, sum = 0;
    int ch[10];

    i = fread((record3*)mas3, sizeof(record3), RECORD_COUNT, fp);
    for (int i = 0; i < RECORD_COUNT; i++)
    {
        index_array_point[i] = &mas3[i];
    }

    for (int i = 0; i < RECORD_COUNT; i++)
    {
        index_array_int[i] = i;
    }

    cout << i << endl;
    heapSort(mas3, index_array_int, RECORD_COUNT);
    heapSort_for_array_point(index_array_point, RECORD_COUNT);
    menu(mas3, index_array_point, B, index_search);

    delete[] mas3;
    delete[] index_array_int;
    delete[] index_array_point;
    free(B);
    free(index_search);
    return 0;
}