#include <conio.h>
#include <windows.h>

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

// ===================== КОНСТАНТЫ И СТРУКТУРЫ ДАННЫХ =====================
const int RECORD_COUNT = 4000;
const int PAGE_SIZE = 20;
const int MAX_TREE_STACK = 100;
const int MAX_SUFFIX_LENGTH = 32;
const int MAX_STREET_LENGTH = 18;
const int DATE_LENGTH = 10;

// Основная структура записи
struct Record
{
    char fio[32];
    char street[18];
    short int house;
    short int apartment;
    char date_settlement[DATE_LENGTH];  // формат: DD.MM.YY
};

// Структура для двоичного дерева поиска
struct TreeNode
{
    Record* data;
    int weight;
    TreeNode* left;
    TreeNode* right;
};

// Структура для двусвязного списка (очереди)
struct QueueNode
{
    Record* data;
    QueueNode* next;
    QueueNode* prev;
};

// Структура для записей с весом
struct WeightedRecord
{
    Record* data;
    int weight;
};

// Итератор для обхода дерева
struct TreeIterator
{
    TreeNode* current;
    TreeNode* stack[MAX_TREE_STACK];
    int stack_size;
    int items_printed;
};

// ===================== ПРОТОТИПЫ ФУНКЦИЙ =====================

// Модуль: Работа с файлами
namespace FileOperations
{
bool loadDataFromFile(const char* filename, Record*& records,
                      Record**& indexArray, int& count);
void cleanupMemory(Record* records, Record** indexArray,
                   int* indexIntArray = nullptr);
}  // namespace FileOperations

// Модуль: Отображение данных
namespace DisplayFunctions
{
void initializeConsole();
string convertToCP866(const string& utf8_str);
void displayControlMenu();
void displayTableHeader(bool isSearchTable = false);
void displayRecord(const Record& record, int index, bool showBrackets = false);
void displayPage(Record** data, int start, int end, bool showNumbers = true);
void displayQueue(QueueNode* head);
void displaySurnameStatistics(QueueNode* head);
void displayTree(TreeNode* root);
void getYearInput(char* yearBuffer);
}  // namespace DisplayFunctions

// Модуль: Сортировка
namespace SortingAlgorithms
{
int compareByCompositeKey(const Record& a, const Record& b);
int compareByYear(const Record& a, const Record& b);
int compareByYearPtr(const Record* a, const Record* b);

void heapifyRecords(Record* records, int* index, int L, int R);
void heapSortRecords(Record* records, int* index, int n);

void heapifyRecordPointers(Record** records, int L, int R);
void heapSortRecordPointers(Record** records, int n);

void heapifyByYear(Record** records, int L, int R);
void heapSortByYear(Record** records, int n);
}  // namespace SortingAlgorithms

// Модуль: Поиск
namespace SearchFunctions
{
QueueNode* binarySearchByYear(Record** sortedArray, int size, const char* year);
void searchAndDisplayByYear(Record* records, Record** indexArray);
void searchBySurnamePrefix(TreeNode* root, const char* prefix,
                           QueueNode** resultHead, QueueNode** resultTail,
                           int* foundCount);
}  // namespace SearchFunctions

// Модуль: Работа с деревьями
namespace TreeOperations
{
void addToTree(Record* data, TreeNode*& root);
void addToTreeWithWeight(Record* data, int weight, TreeNode*& root);
void traverseTree(TreeNode* node, int* count);
void freeTree(TreeNode* root);
TreeNode* buildWeightedTree(WeightedRecord* weightedRecords, int count);
}  // namespace TreeOperations

// Модуль: Работа с очередями
namespace QueueOperations
{
void enqueue(QueueNode** head, QueueNode** tail, Record* value);
int queueLength(QueueNode* head);
void freeQueue(QueueNode* head);
WeightedRecord* calculateSurnameWeights(QueueNode* head, int& count);
}  // namespace QueueOperations

// Модуль: Вспомогательные функции
namespace Utility
{
void extractSurname(const char* fio, char* surname, int maxLength);
}

// Модуль: Главное меню
namespace MainMenu
{
void mainMenu(Record* records, Record** indexArray);
void showSortedTable(Record** indexArray);
void showUnsortedTable(Record* records);
void searchRecordInUnsortedTable(Record* records);
void searchRecordInSortedTable(Record** indexArray);
void handleTreeOperations(Record* records, Record** indexArray);
}  // namespace MainMenu

// ===================== РЕАЛИЗАЦИЯ ФУНКЦИЙ =====================

// Модуль: Работа с файлами
bool FileOperations::loadDataFromFile(const char* filename, Record*& records,
                                      Record**& indexArray, int& count)
{
    FILE* file = fopen(filename, "rb");
    if (!file)
    {
        cout << DisplayFunctions::convertToCP866("Ошибка открытия файла: " +
                                                 string(filename))
             << endl;
        return false;
    }

    records = new Record[RECORD_COUNT];
    count = fread(records, sizeof(Record), RECORD_COUNT, file);
    fclose(file);

    if (count == 0)
    {
        cout << DisplayFunctions::convertToCP866(
                    "Файл пуст или содержит некорректные данные!")
             << endl;
        delete[] records;
        return false;
    }

    // Создание индексного массива указателей
    indexArray = new Record*[count];
    for (int i = 0; i < count; i++)
    {
        indexArray[i] = &records[i];
    }

    return true;
}

void FileOperations::cleanupMemory(Record* records, Record** indexArray)
{
    if (records)
        delete[] records;
    if (indexArray)
        delete[] indexArray;
}

// Модуль: Отображение данных
void DisplayFunctions::initializeConsole()
{
    SetConsoleOutputCP(866);
    SetConsoleCP(866);
    system("chcp 866 > nul");
}

string DisplayFunctions::convertToCP866(const string& utf8_str)
{
    int wide_len =
        MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
    wstring wide_str(wide_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0],
                        wide_len);

    int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1, nullptr,
                                        0, nullptr, nullptr);
    string cp866_str(cp866_len, 0);
    WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0], cp866_len,
                        nullptr, nullptr);

    return cp866_str;
}

void DisplayFunctions::displayControlMenu()
{
    string menu_text =
        "y - Вперед\n"
        "n - Назад\n"
        "q - к Меню\n";

    cout << convertToCP866(menu_text);
}

void DisplayFunctions::displayTableHeader(bool isSearchTable)
{
    string header, separator;

    if (isSearchTable)
    {
        header =
            "    # |           ФИО                   |         Улица           "
            " |     Дом| Квартира|Дата поселения|";
        separator =
            "------|---------------------------------|-------------------------"
            "-|--------|---------|--------------|";
    }
    else
    {
        header =
            "   # |           ФИО                   |         Улица            "
            "|     Дом| Квартира|Дата поселения|";
        separator =
            "-----|---------------------------------|--------------------------"
            "|--------|---------|--------------|";
    }

    cout << convertToCP866(header) << endl;
    cout << separator << endl;
}

void DisplayFunctions::displayRecord(const Record& record, int index,
                                     bool showBrackets)
{
    cout << right;
    if (showBrackets)
    {
        cout << "[ " << setw(4) << index << "| ";
    }
    else
    {
        cout << setw(6) << index << "| ";
    }

    cout << left << setw(30) << record.fio << " | " << left << setw(24)
         << record.street << " | " << right << setw(6) << record.house << " | "
         << right << setw(7) << record.apartment << " | " << right << setw(12)
         << record.date_settlement;

    if (showBrackets)
    {
        cout << " | ]" << endl;
    }
    else
    {
        cout << " |" << endl;
    }
}

void DisplayFunctions::displayPage(Record** data, int start, int end,
                                   bool showNumbers)
{
    for (int j = start; j < end && j < RECORD_COUNT; j++)
    {
        if (showNumbers)
        {
            cout << right << setw(4) << j + 1 << " | " << left << setw(30)
                 << data[j]->fio << " | " << left << setw(24) << data[j]->street
                 << " | " << right << setw(6) << data[j]->house << " | "
                 << right << setw(7) << data[j]->apartment << " | " << right
                 << setw(12) << data[j]->date_settlement << " |" << endl;
        }
        else
        {
            displayRecord(*data[j], j + 1);
        }
    }
}

void DisplayFunctions::displayQueue(QueueNode* head)
{
    system("cls");
    int beg = 0, cur = PAGE_SIZE;
    int flag_for_cycle = 1;
    int total_items = QueueOperations::queueLength(head);

    if (total_items == 0)
    {
        cout << convertToCP866("Нет данных для отображения!") << endl;
        getch();
        return;
    }

    QueueNode* current_page_start = head;

    while (flag_for_cycle)
    {
        cout << endl << endl;
        displayTableHeader();

        QueueNode* temp = current_page_start;
        int items_printed = 0;

        for (int j = 0; j < PAGE_SIZE && temp != NULL; j++)
        {
            if (temp->data && strlen(temp->data->fio) > 0 &&
                strlen(temp->data->date_settlement) > 0)
            {
                cout << right << setw(4) << beg + j + 1 << " | " << left
                     << setw(30) << temp->data->fio << " | " << left << setw(24)
                     << temp->data->street << " | " << right << setw(6)
                     << temp->data->house << " | " << right << setw(7)
                     << temp->data->apartment << " | " << right << setw(12)
                     << temp->data->date_settlement << " |" << endl;
                items_printed++;
            }
            temp = temp->next;
        }

        if (items_printed == 0)
        {
            cout << convertToCP866("Нет корректных данных для отображения!")
                 << endl;
            flag_for_cycle = 0;
            getch();
            break;
        }

        displayControlMenu();

        int choice = getch();
        switch (choice)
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

void DisplayFunctions::displaySurnameStatistics(QueueNode* head)
{
    if (head == NULL)
        return;

    unordered_map<string, int> surnameStats;
    QueueNode* current = head;

    // Сбор статистики
    while (current != NULL)
    {
        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        surnameStats[string(surname)]++;
        current = current->next;
    }

    // Сортировка по убыванию частоты
    vector<pair<string, int>> sortedStats(surnameStats.begin(),
                                          surnameStats.end());
    sort(sortedStats.begin(), sortedStats.end(),
         [](const auto& a, const auto& b) { return a.second > b.second; });

    // Вывод топ-10
    cout << convertToCP866("Топ-10 самых частых фамилий:") << endl;
    cout << convertToCP866("Фамилия            | Количество | Вес") << endl;

    for (int i = 0; i < min(10, (int)sortedStats.size()); i++)
    {
        cout << left << setw(18) << sortedStats[i].first << " | " << right
             << setw(10) << sortedStats[i].second << " | " << setw(3)
             << sortedStats[i].second << endl;
    }

    // Общая статистика
    cout << convertToCP866("\nОбщая статистика:") << endl;
    cout << convertToCP866("Всего записей: ")
         << QueueOperations::queueLength(head) << endl;
    cout << convertToCP866("Уникальных фамилий: ") << sortedStats.size()
         << endl;

    if (!sortedStats.empty())
    {
        cout << convertToCP866("Самая частая фамилия: \"")
             << sortedStats[0].first << "\" (встречается "
             << sortedStats[0].second << " раз)" << endl;
    }
}

void DisplayFunctions::displayTree(TreeNode* root)
{
    if (root == NULL)
    {
        cout << convertToCP866("Дерево пустое!") << endl;
        getch();
        return;
    }

    static TreeIterator iter;
    static bool first_call = true;

    if (first_call)
    {
        iter.current = root;
        iter.stack_size = 0;
        iter.items_printed = 0;

        // Инициализация стека (левый обход)
        TreeNode* node = root;
        while (node != NULL)
        {
            iter.stack[iter.stack_size++] = node;
            node = node->left;
        }
        first_call = false;
    }

    int flag_for_cycle = 1;

    while (flag_for_cycle)
    {
        system("cls");
        cout << endl;
        string header = "Дерево - Страница (записи " +
                        to_string(iter.items_printed + 1) + "+):";
        cout << convertToCP866(header) << endl;

        cout << endl;
        displayTableHeader();

        int items_on_page = 0;

        while (items_on_page < PAGE_SIZE)
        {
            if (iter.stack_size == 0)
                break;

            TreeNode* current = iter.stack[--iter.stack_size];

            cout << right << setw(4) << iter.items_printed + 1 << " | " << left
                 << setw(30) << current->data->fio << " | " << left << setw(24)
                 << current->data->street << " | " << right << setw(6)
                 << current->data->house << " | " << right << setw(7)
                 << current->data->apartment << " | " << right << setw(12)
                 << current->data->date_settlement << " |" << endl;

            iter.items_printed++;
            items_on_page++;

            // Добавление правого поддерева в стек
            TreeNode* node = current->right;
            while (node != NULL)
            {
                iter.stack[iter.stack_size++] = node;
                node = node->left;
            }
        }

        if (items_on_page == 0)
        {
            cout << convertToCP866("Обход завершен!") << endl;
            first_call = true;
            flag_for_cycle = 0;
            cout << convertToCP866("Нажмите любую клавишу...");
            getch();
            break;
        }

        cout << endl;
        if (items_on_page == PAGE_SIZE)
        {
            cout << convertToCP866("y - Следующие 20 записей\nq - Завершить\n");
        }
        else
        {
            cout << convertToCP866("q - Завершить (это последняя страница)\n");
        }

        int choice = getch();
        switch (choice)
        {
            case 'y':
                if (items_on_page == PAGE_SIZE)
                    break;
                // fall through
            case 'q':
                flag_for_cycle = 0;
                first_call = true;
                break;
        }
    }
}

void DisplayFunctions::getYearInput(char* yearBuffer)
{
    cout << convertToCP866("Введите год для поиска (2 цифры, например 93): ");
    for (int i = 0; i < 3; i++)
    {
        scanf("%c", &yearBuffer[i]);
    }
}

// Модуль: Сортировка
int SortingAlgorithms::compareByCompositeKey(const Record& a, const Record& b)
{
    int settlementCompare = strcmp(a.date_settlement, b.date_settlement);
    if (settlementCompare != 0)
        return settlementCompare;
    return strcmp(a.street, b.street);
}

int SortingAlgorithms::compareByYear(const Record& a, const Record& b)
{
    return strncmp(a.date_settlement + 6, b.date_settlement + 6, 2);
}

int SortingAlgorithms::compareByYearPtr(const Record* a, const Record* b)
{
    return strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
}

void SortingAlgorithms::heapifyRecordPointers(Record** records, int L, int R)
{
    Record* X = records[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareByCompositeKey(*records[j + 1], *records[j]) > 0)
            j++;
        if (compareByCompositeKey(*X, *records[j]) >= 0)
            break;
        records[i] = records[j];
        i = j;
    }
    records[i] = X;
}

void SortingAlgorithms::heapSortRecordPointers(Record** records, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        heapifyRecordPointers(records, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
        Record* tmp = records[0];
        records[0] = records[R];
        records[R] = tmp;
        R--;
        heapifyRecordPointers(records, 0, R);
    }
}

void SortingAlgorithms::heapifyByYear(Record** records, int L, int R)
{
    Record* X = records[L];
    int i = L, j;
    while (1)
    {
        j = 2 * i + 1;
        if (j > R)
            break;
        if (j < R && compareByYear(*records[j + 1], *records[j]) > 0)
            j++;
        if (compareByYear(*X, *records[j]) >= 0)
            break;
        records[i] = records[j];
        i = j;
    }
    records[i] = X;
}

void SortingAlgorithms::heapSortByYear(Record** records, int n)
{
    for (int L = n / 2 - 1; L >= 0; L--)
    {
        heapifyByYear(records, L, n - 1);
    }

    int R = n - 1;
    while (R > 0)
    {
        Record* tmp = records[0];
        records[0] = records[R];
        records[R] = tmp;
        R--;
        heapifyByYear(records, 0, R);
    }
}

// Модуль: Поиск
QueueNode* SearchFunctions::binarySearchByYear(Record** sortedArray, int size,
                                               const char* year)
{
    QueueNode* result_head = NULL;
    QueueNode* result_tail = NULL;

    int L = 0;
    int R = size - 1;

    // Поиск первого вхождения
    while (L < R)
    {
        int m = (L + R) / 2;
        int cmp = strncmp(sortedArray[m]->date_settlement + 6, year, 2);

        if (cmp < 0)
        {
            L = m + 1;
        }
        else
        {
            R = m;
        }
    }

    // Проверка найденного элемента и сбор всех записей с таким годом
    if (L < size && strncmp(sortedArray[L]->date_settlement + 6, year, 2) == 0)
    {
        int pos = L;
        while (pos < size &&
               strncmp(sortedArray[pos]->date_settlement + 6, year, 2) == 0)
        {
            QueueOperations::enqueue(&result_head, &result_tail,
                                     sortedArray[pos]);
            pos++;
        }
    }

    return result_head;
}

void SearchFunctions::searchAndDisplayByYear(Record* records,
                                             Record** indexArray)
{
    system("cls");

    // Создание временного массива для сортировки по году
    Record** sortedByYear = new Record*[RECORD_COUNT];
    for (int i = 0; i < RECORD_COUNT; i++)
    {
        sortedByYear[i] = &records[i];
    }
    SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);

    // Ввод года для поиска
    char searchYear[3];
    DisplayFunctions::getYearInput(searchYear);

    // Выполнение двоичного поиска
    QueueNode* searchResults =
        binarySearchByYear(sortedByYear, RECORD_COUNT, searchYear);
    delete[] sortedByYear;

    if (searchResults == NULL)
    {
        string message =
            "Записей за " + string(searchYear) + " год не найдено!";
        cout << DisplayFunctions::convertToCP866(message) << endl;
        getch();
        return;
    }

    // Подсчет результатов
    int resultCount = QueueOperations::queueLength(searchResults);

    // Создание временного массива для сортировки результатов
    Record** tempArray = new Record*[resultCount];
    QueueNode* current = searchResults;
    for (int i = 0; i < resultCount && current != NULL; i++)
    {
        tempArray[i] = current->data;
        current = current->next;
    }

    // Сортировка результатов
    SortingAlgorithms::heapSortRecordPointers(tempArray, resultCount);

    // Создание отсортированной очереди
    QueueNode* sortedHead = NULL;
    QueueNode* sortedTail = NULL;
    for (int i = 0; i < resultCount; i++)
    {
        QueueOperations::enqueue(&sortedHead, &sortedTail, tempArray[i]);
    }

    // Очистка временных структур
    delete[] tempArray;
    QueueOperations::freeQueue(searchResults);

    // Отображение результатов
    DisplayFunctions::displayQueue(sortedHead);

    // Очистка отсортированной очереди
    QueueOperations::freeQueue(sortedHead);
}

void SearchFunctions::searchBySurnamePrefix(TreeNode* root, const char* prefix,
                                            QueueNode** resultHead,
                                            QueueNode** resultTail,
                                            int* foundCount)
{
    if (root == NULL)
        return;

    searchBySurnamePrefix(root->left, prefix, resultHead, resultTail,
                          foundCount);

    char surname[MAX_SUFFIX_LENGTH];
    Utility::extractSurname(root->data->fio, surname, MAX_SUFFIX_LENGTH);

    if (strncmp(surname, prefix, 3) == 0)
    {
        QueueOperations::enqueue(resultHead, resultTail, root->data);
        (*foundCount)++;
    }

    searchBySurnamePrefix(root->right, prefix, resultHead, resultTail,
                          foundCount);
}

// Модуль: Работа с деревьями
void TreeOperations::addToTree(Record* data, TreeNode*& root)
{
    if (root == NULL)
    {
        root = new TreeNode;
        root->data = data;
        root->weight = 0;
        root->left = NULL;
        root->right = NULL;
    }
    else
    {
        int cmp = strcmp(data->fio, root->data->fio);
        if (cmp < 0)
        {
            addToTree(data, root->left);
        }
        else
        {
            addToTree(data, root->right);
        }
    }
}

void TreeOperations::addToTreeWithWeight(Record* data, int weight,
                                         TreeNode*& root)
{
    if (root == NULL)
    {
        root = new TreeNode;
        root->data = data;
        root->weight = weight;
        root->left = NULL;
        root->right = NULL;
    }
    else
    {
        int cmp = strcmp(data->fio, root->data->fio);
        if (cmp < 0)
        {
            addToTreeWithWeight(data, weight, root->left);
        }
        else
        {
            addToTreeWithWeight(data, weight, root->right);
        }
    }
}

void TreeOperations::traverseTree(TreeNode* node, int* count)
{
    if (node != NULL)
    {
        traverseTree(node->left, count);

        cout << right << setw(4) << (*count) + 1 << " | " << left << setw(30)
             << node->data->fio << " | " << left << setw(24)
             << node->data->street << " | " << right << setw(6)
             << node->data->house << " | " << right << setw(7)
             << node->data->apartment << " | " << right << setw(12)
             << node->data->date_settlement << " |" << endl;
        (*count)++;

        traverseTree(node->right, count);
    }
}

void TreeOperations::freeTree(TreeNode* root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
    }
}

TreeNode* TreeOperations::buildWeightedTree(WeightedRecord* weightedRecords,
                                            int count)
{
    if (count == 0)
        return NULL;

    TreeNode* root = NULL;
    for (int i = 0; i < count; i++)
    {
        addToTreeWithWeight(weightedRecords[i].data, weightedRecords[i].weight,
                            root);
    }

    return root;
}

// Модуль: Работа с очередями
void QueueOperations::enqueue(QueueNode** head, QueueNode** tail, Record* value)
{
    QueueNode* p = new QueueNode;
    p->data = value;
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

int QueueOperations::queueLength(QueueNode* head)
{
    int count = 0;
    while (head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

void QueueOperations::freeQueue(QueueNode* head)
{
    QueueNode* current = head;
    while (current != NULL)
    {
        QueueNode* next = current->next;
        delete current;
        current = next;
    }
}

WeightedRecord* QueueOperations::calculateSurnameWeights(QueueNode* head,
                                                         int& count)
{
    if (head == NULL)
    {
        count = 0;
        return NULL;
    }

    unordered_map<string, int> surnameFrequency;
    QueueNode* current = head;
    int totalCount = 0;

    // Подсчет частоты фамилий
    while (current != NULL)
    {
        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        surnameFrequency[string(surname)]++;
        totalCount++;
        current = current->next;
    }

    // Создание массива взвешенных записей
    WeightedRecord* weightedRecords = new WeightedRecord[totalCount];
    current = head;
    count = 0;

    while (current != NULL)
    {
        weightedRecords[count].data = current->data;

        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        weightedRecords[count].weight = surnameFrequency[string(surname)];

        count++;
        current = current->next;
    }

    return weightedRecords;
}

// Модуль: Вспомогательные функции
void Utility::extractSurname(const char* fio, char* surname, int maxLength)
{
    int i = 0;
    while (fio[i] != ' ' && fio[i] != '\0' && i < maxLength - 1)
    {
        surname[i] = fio[i];
        i++;
    }
    surname[i] = '\0';
}

// Модуль: Главное меню
void MainMenu::showSortedTable(Record** indexArray)
{
    system("cls");
    int beg = 0, cur = PAGE_SIZE, flag_for_cycle = 1;

    while (flag_for_cycle)
    {
        cout << endl << endl;
        DisplayFunctions::displayTableHeader();
        DisplayFunctions::displayPage(indexArray, beg, cur, true);

        cout << endl << endl;
        DisplayFunctions::displayControlMenu();

        int page_choice = getch();
        switch (page_choice)
        {
            case 'y':
                if (cur < RECORD_COUNT)
                {
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > RECORD_COUNT)
                        cur = RECORD_COUNT;
                }
                break;

            case 'n':
                if (beg > 0)
                {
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

void MainMenu::showUnsortedTable(Record* records)
{
    system("cls");
    int beg = 0, cur = PAGE_SIZE, flag_for_cycle = 1;

    while (flag_for_cycle)
    {
        cout << endl << endl;
        DisplayFunctions::displayTableHeader();

        for (int j = beg; j < cur && j < RECORD_COUNT; j++)
        {
            cout << right << setw(4) << j + 1 << " | " << left << setw(30)
                 << records[j].fio << " | " << left << setw(24)
                 << records[j].street << " | " << right << setw(6)
                 << records[j].house << " | " << right << setw(7)
                 << records[j].apartment << " | " << right << setw(12)
                 << records[j].date_settlement << " |" << endl;
        }

        cout << endl << endl;
        DisplayFunctions::displayControlMenu();

        int page_choice = getch();
        switch (page_choice)
        {
            case 'y':
                if (cur < RECORD_COUNT)
                {
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > RECORD_COUNT)
                        cur = RECORD_COUNT;
                }
                break;

            case 'n':
                if (beg > 0)
                {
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

void MainMenu::searchRecordInUnsortedTable(Record* records)
{
    system("cls");
    cout << DisplayFunctions::convertToCP866("Введите номер записи (1-4000): ");
    int record_num;
    cin >> record_num;

    if (record_num < 1 || record_num > RECORD_COUNT)
    {
        cout << DisplayFunctions::convertToCP866("Неверный номер записи!")
             << endl;
        getch();
        return;
    }

    system("cls");

    // Определение диапазона для отображения
    int first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    int last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT)
    {
        first = RECORD_COUNT - PAGE_SIZE + 1;
        last = RECORD_COUNT;
    }

    DisplayFunctions::displayTableHeader(true);

    // Отображение записей до искомой
    for (int i = first; i < record_num; i++)
    {
        DisplayFunctions::displayRecord(records[i - 1], i);
    }

    // Выделение искомой записи
    DisplayFunctions::displayRecord(records[record_num - 1], record_num, true);

    // Отображение записей после искомой
    for (int i = record_num + 1; i <= last; i++)
    {
        DisplayFunctions::displayRecord(records[i - 1], i);
    }

    cout << endl << DisplayFunctions::convertToCP866("q - к Меню") << endl;
    getch();
}

void MainMenu::searchRecordInSortedTable(Record** indexArray)
{
    system("cls");
    cout << DisplayFunctions::convertToCP866("Введите номер записи (1-4000): ");
    int record_num;
    cin >> record_num;

    if (record_num < 1 || record_num > RECORD_COUNT)
    {
        cout << DisplayFunctions::convertToCP866("Неверный номер записи!")
             << endl;
        getch();
        return;
    }

    system("cls");

    // Определение диапазона для отображения
    int first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    int last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT)
    {
        first = RECORD_COUNT - PAGE_SIZE + 1;
        last = RECORD_COUNT;
    }

    DisplayFunctions::displayTableHeader(true);

    // Отображение записей до искомой
    for (int i = first; i < record_num; i++)
    {
        DisplayFunctions::displayRecord(*indexArray[i - 1], i);
    }

    // Выделение искомой записи
    DisplayFunctions::displayRecord(*indexArray[record_num - 1], record_num,
                                    true);

    // Отображение записей после искомой
    for (int i = record_num + 1; i <= last; i++)
    {
        DisplayFunctions::displayRecord(*indexArray[i - 1], i);
    }

    cout << endl << DisplayFunctions::convertToCP866("q - к Меню") << endl;
    getch();
}

void MainMenu::handleTreeOperations(Record* records, Record** indexArray)
{
    system("cls");

    // Создание временного массива для сортировки по году
    Record** sortedByYear = new Record*[RECORD_COUNT];
    for (int i = 0; i < RECORD_COUNT; i++)
    {
        sortedByYear[i] = &records[i];
    }
    SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);

    // Ввод года для поиска
    char searchYear[3];
    DisplayFunctions::getYearInput(searchYear);

    // Выполнение двоичного поиска
    QueueNode* searchResults = SearchFunctions::binarySearchByYear(
        sortedByYear, RECORD_COUNT, searchYear);
    delete[] sortedByYear;

    if (searchResults == NULL)
    {
        string message =
            "Записей за " + string(searchYear) + " год не найдено!";
        cout << DisplayFunctions::convertToCP866(message) << endl;
        getch();
        return;
    }

    // Расчет весов фамилий и построение дерева
    int weightedCount;
    WeightedRecord* weightedRecords =
        QueueOperations::calculateSurnameWeights(searchResults, weightedCount);

    if (weightedCount > 0)
    {
        // Вывод статистики
        DisplayFunctions::displaySurnameStatistics(searchResults);
        cout << DisplayFunctions::convertToCP866(
            "\nНажмите любую клавишу для продолжения...");
        getch();

        // Построение дерева с весами
        TreeNode* weightedTree =
            TreeOperations::buildWeightedTree(weightedRecords, weightedCount);

        system("cls");
        string header =
            "Дерево из результатов поиска за " + string(searchYear) + " год:";
        cout << DisplayFunctions::convertToCP866(header) << endl;

        cout << endl;
        DisplayFunctions::displayTableHeader();

        // Отображение дерева
        DisplayFunctions::displayTree(weightedTree);

        // Предложение поиска по фамилии
        cout << DisplayFunctions::convertToCP866(
            "\nХотите выполнить поиск по фамилии в этом дереве? (y/n): ");
        int searchChoice = getch();

        if (searchChoice == 'y' || searchChoice == 'Y')
        {
            system("cls");
            cout << DisplayFunctions::convertToCP866(
                "Введите первые 3 буквы фамилии: ");
            char prefix[4];
            scanf("%3s", prefix);

            // Очистка буфера ввода
            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            // Поиск по префиксу
            QueueNode* searchResults2 = NULL;
            QueueNode* searchTail2 = NULL;
            int foundCount = 0;

            SearchFunctions::searchBySurnamePrefix(weightedTree, prefix,
                                                   &searchResults2,
                                                   &searchTail2, &foundCount);

            system("cls");
            if (foundCount == 0)
            {
                string msg = "Записей с фамилией начинающейся на \"" +
                             string(prefix) + "\" не найдено!";
                cout << DisplayFunctions::convertToCP866(msg) << endl;
            }
            else
            {
                string header2 =
                    "Результаты поиска по фамилии \"" + string(prefix) + "\":";
                cout << DisplayFunctions::convertToCP866(header2) << endl;

                cout << endl;
                DisplayFunctions::displayTableHeader();

                int count = 0;
                QueueNode* current = searchResults2;
                while (current != NULL)
                {
                    cout << right << setw(4) << count + 1 << " | " << left
                         << setw(30) << current->data->fio << " | " << left
                         << setw(24) << current->data->street << " | " << right
                         << setw(6) << current->data->house << " | " << right
                         << setw(7) << current->data->apartment << " | "
                         << right << setw(12) << current->data->date_settlement
                         << " |" << endl;
                    count++;
                    current = current->next;
                }

                cout << DisplayFunctions::convertToCP866("\nНайдено записей: ")
                     << foundCount << endl;

                QueueOperations::freeQueue(searchResults2);
            }

            cout << DisplayFunctions::convertToCP866(
                "\nНажмите любую клавишу для продолжения...");
            getch();
        }

        // Очистка памяти
        TreeOperations::freeTree(weightedTree);
        delete[] weightedRecords;
    }

    QueueOperations::freeQueue(searchResults);
    cout << DisplayFunctions::convertToCP866(
        "\nНажмите любую клавишу для возврата в меню...");
    getch();
}

void MainMenu::mainMenu(Record* records, Record** indexArray)
{
    int flag_return = 1;

    while (flag_return)
    {
        system("cls");
        string menu_text =
            "Меню:\n"
            "1 - Показать отсортированную таблицу\n"
            "2 - Показать неотсортированную таблицу\n"
            "3 - Поиск записи в неотсортированной таблице\n"
            "4 - Поиск записи в отсортированной таблице\n"
            "5 - Двоичный поиск по году\n"
            "6 - Вывод дерева с весами фамилий\n"
            "7 - Анализ файла и построение кода Хаффмана\n"
            "q - Выйти из программы\n"
            "Выберите опцию: ";

        cout << DisplayFunctions::convertToCP866(menu_text);

        int choice = getch();
        cout << (char)choice << endl;

        switch (choice)
        {
            case '1':  // Показать отсортированную таблицу
                showSortedTable(indexArray);
                break;

            case '2':  // Показать неотсортированную таблицу
                showUnsortedTable(records);
                break;

            case '3':  // Поиск записи в неотсортированной таблице
                searchRecordInUnsortedTable(records);
                break;

            case '4':  // Поиск записи в отсортированной таблице
                searchRecordInSortedTable(indexArray);
                break;

            case '5':  // Двоичный поиск по году
                SearchFunctions::searchAndDisplayByYear(records, indexArray);
                break;

            case '6':  // Вывод дерева с весами фамилий
                handleTreeOperations(records, indexArray);
                break;

            case '7':  // Анализ файла и построение кода Хаффмана
                system("cls");
                cout << DisplayFunctions::convertToCP866(
                            "Выполняю анализ файла testBase4.dat и построение "
                            "кода Хаффмана...")
                     << endl
                     << endl;
                cout << DisplayFunctions::convertToCP866(
                            "Функция кодирования Хаффмана будет реализована "
                            "отдельно.")
                     << endl;
                cout << DisplayFunctions::convertToCP866(
                    "\nНажмите любую клавишу для продолжения...");
                getch();
                break;

            case 'q':  // Выход из программы
                flag_return = 0;
                system("cls");
                cout << DisplayFunctions::convertToCP866("Программа завершена.")
                     << endl;
                break;

            default:
                cout << DisplayFunctions::convertToCP866(
                            "Неверный выбор! Нажмите любую клавишу...")
                     << endl;
                getch();
                break;
        }
    }
}

// ===================== ГЛАВНАЯ ФУНКЦИЯ =====================
int main()
{
    // Инициализация консоли
    DisplayFunctions::initializeConsole();

    // Загрузка данных из файла
    Record* records = nullptr;
    Record** indexArray = nullptr;
    int recordCount = 0;

    if (!FileOperations::loadDataFromFile("testBase4.dat", records, indexArray,
                                          recordCount))
    {
        return 1;
    }

    cout << DisplayFunctions::convertToCP866("Загружено записей: ")
         << recordCount << endl;

    // int* indexIntArray = new int[recordCount];
    // for (int i = 0; i < recordCount; i++)
    // {
    //     indexIntArray[i] = i;
    // }
    SortingAlgorithms::heapSortRecordPointers(indexArray, recordCount);

    // Запуск главного меню
    MainMenu::mainMenu(records, indexArray);

    // Очистка памяти
    FileOperations::cleanupMemory(records, indexArray);

    return 0;
}