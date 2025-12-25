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

const int RECORD_COUNT = 4000;
const int PAGE_SIZE = 20;
const int MAX_TREE_STACK = 100;
const int MAX_SUFFIX_LENGTH = 32;
const int MAX_STREET_LENGTH = 18;
const int DATE_LENGTH = 10;
const int MAX_CODE_LEN = 256;

struct Record {
    char fio[32];
    char street[18];
    short int house;
    short int apartment;
    char date_settlement[DATE_LENGTH];
};

struct TreeNode {
    Record* data;
    int weight;
    TreeNode* left;
    TreeNode* right;
};

struct QueueNode {
    Record* data;
    QueueNode* next;
    QueueNode* prev;
};

struct WeightedRecord {
    Record* data;
    int weight;
};

struct TreeIterator {
    TreeNode* current;
    TreeNode* stack[MAX_TREE_STACK];
    int stack_size;
    int items_printed;
};

namespace FileOperations {
bool loadDataFromFile(const char* filename, Record*& records, Record**& indexArray, int& count);
void cleanupMemory(Record* records, Record** indexArray);
}  // namespace FileOperations

namespace DisplayFunctions {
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
void clearInputBuffer();
}  // namespace DisplayFunctions

namespace SortingAlgorithms {
int compareByCompositeKey(const Record& a, const Record& b);
int compareByYear(const Record& a, const Record& b);
int compareByYearPtr(const Record* a, const Record* b);

void heapifyRecordPointers(Record** records, int L, int R);
void heapSortRecordPointers(Record** records, int n);

void heapifyByYear(Record** records, int L, int R);
void heapSortByYear(Record** records, int n);
}  // namespace SortingAlgorithms

namespace SearchFunctions {
QueueNode* binarySearchByYear(Record** sortedArray, int size, const char* year);
void searchAndDisplayByYear(Record* records, Record** indexArray);
void searchBySurnamePrefix(TreeNode* root, const char* prefix, QueueNode** resultHead, QueueNode** resultTail, int* foundCount);
}  // namespace SearchFunctions

namespace TreeOperations {
void addToTree(Record* data, TreeNode*& root);
void addToTreeWithWeight(Record* data, int weight, TreeNode*& root);
void traverseTree(TreeNode* node, int* count);
void freeTree(TreeNode* root);
TreeNode* buildWeightedTree(WeightedRecord* weightedRecords, int count);
}  // namespace TreeOperations

namespace QueueOperations {
void enqueue(QueueNode** head, QueueNode** tail, Record* value);
int queueLength(QueueNode* head);
void freeQueue(QueueNode* head);
WeightedRecord* calculateSurnameWeights(QueueNode* head, int& count);
}  // namespace QueueOperations

namespace Utility {
void extractSurname(const char* fio, char* surname, int maxLength);
const char* getSymbolDisplay(unsigned char ch);
string getCP866Symbol(unsigned char ch);
string getFormattedSymbol(unsigned char ch);
string getSymbolForHuffmanTable(unsigned char ch);
}  // namespace Utility

namespace HuffmanCoding {
void analyzeAndBuildHuffmanFromFile(const char* filename);
double calculateEntropy(const double probabilities[], int n);
bool checkKraftInequality(const vector<int>& codeLengths);
double calculateAverageLength(const vector<string>& codes, const vector<double>& probabilities);
string codeToString(const int code[], int length);
bool encodeFile(const char* inputFilename, const char* outputFilename, const vector<unsigned char>& symbols, const vector<string>& codes,
                int n);
bool decodeFile(const char* inputFilename, const char* outputFilename, const vector<unsigned char>& symbols, const vector<string>& codes,
                int n);
void buildHuffmanCodes(const vector<unsigned char>& symbols, const vector<double>& probabilities, vector<string>& codes,
                       vector<int>& lengths);
int Up(int n, double q, double P[]);
void Down(int n, int j, int C[][MAX_CODE_LEN], int L[]);
void Huffman(int n, double P[], int C[][MAX_CODE_LEN], int L[]);
}  // namespace HuffmanCoding

namespace MainMenu {
void mainMenu(Record* records, Record** indexArray);
void showSortedTable(Record** indexArray);
void showUnsortedTable(Record* records);
void searchRecordInUnsortedTable(Record* records);
void searchRecordInSortedTable(Record** indexArray);
void handleTreeOperations(Record* records, Record** indexArray);
}  // namespace MainMenu

namespace ConsoleOutput {
template <typename... Args>
void print(const string& format, Args... args) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), format.c_str(), args...);
    cout << DisplayFunctions::convertToCP866(buffer);
}

void println(const string& text) { cout << DisplayFunctions::convertToCP866(text) << endl; }
void print(const string& text) { cout << DisplayFunctions::convertToCP866(text); }
void printLine(const string& text) { cout << DisplayFunctions::convertToCP866(text) << endl; }

template <typename... Args>
void printLine(const string& format, Args... args) {
    print(format, args...);
    cout << endl;
}
}  // namespace ConsoleOutput

namespace {
const char* CP866_SYMBOLS[] = {
    /* 0x80-0x8F */ "А", "Б", "В", "Г", "Д", "Е", "Ж", "З", "И", "Й", "К", "Л", "М", "Н", "О", "П",
    /* 0x90-0x9F */ "Р", "С", "Т", "У", "Ф", "Х", "Ц", "Ч", "Ш", "Щ", "Ъ", "Ы", "Ь", "Э", "Ю", "Я",
    /* 0xA0-0xAF */ "░", "▒", "▓", "│", "┤", "╡", "╢", "╖", "╕", "╣", "║", "╗", "╝", "╜", "╛", "┐",
    /* 0xB0-0xBF */ "└", "┴", "┬", "├", "─", "┼", "╞", "╟", "╚", "╔", "╩", "╦", "╠", "═", "╬", "╧",
    /* 0xC0-0xCF */ "╨", "╤", "╥", "╙", "╘", "╒", "╓", "╫", "╪", "┘", "┌", "█", "▄", "▌", "▐", "▀",
    /* 0xD0-0xDF */ "р", "с", "т", "у", "ф", "х", "ц", "ч", "ш", "щ", "ъ", "ы", "ь", "э", "ю", "я",
    /* 0xE0-0xEF */ "Ё", "ё", "Є", "є", "Ї", "ї", "Ў", "ў", "°", "∙", "·", "√", "№", "¤", "■", " ",
    /* 0xF0-0xFF */ "≡", "±", "≥", "≤", "⌠", "⌡", "÷", "≈", "°", "∙", "·", "√", "№", "¤", "■", " "};
}
bool FileOperations::loadDataFromFile(const char* filename, Record*& records, Record**& indexArray, int& count) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        ConsoleOutput::printLine("Ошибка открытия файла: %s", filename);
        return false;
    }
    records = new Record[RECORD_COUNT];
    count = fread(records, sizeof(Record), RECORD_COUNT, file);
    fclose(file);
    if (count == 0) {
        ConsoleOutput::printLine("Файл пуст или содержит некорректные данные!");
        delete[] records;
        return false;
    }
    indexArray = new Record*[count];
    for (int i = 0; i < count; i++) {
        indexArray[i] = &records[i];
    }
    return true;
}

void FileOperations::cleanupMemory(Record* records, Record** indexArray) {
    if (records) delete[] records;
    if (indexArray) delete[] indexArray;
}

void DisplayFunctions::initializeConsole() {
    SetConsoleOutputCP(866);
    SetConsoleCP(866);
    system("chcp 866 > nul");
}

string DisplayFunctions::convertToCP866(const string& utf8_str) {
    int wide_len = MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
    wstring wide_str(wide_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0], wide_len);
    int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1, nullptr, 0, nullptr, nullptr);
    string cp866_str(cp866_len, 0);
    WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0], cp866_len, nullptr, nullptr);
    return cp866_str;
}

void DisplayFunctions::displayControlMenu() {
    string menu_text =
        "y - Вперед\n"
        "n - Назад\n"
        "q - к Меню\n";
    ConsoleOutput::print(menu_text);
}

void DisplayFunctions::displayTableHeader(bool isSearchTable) {
    string header, separator;
    if (isSearchTable) {
        header = "    # |           ФИО                   |         Улица            |     Дом| Квартира|Дата поселения|";
        separator = "------|---------------------------------|--------------------------|--------|---------|--------------|";
    } else {
        header = "   # |           ФИО                   |         Улица            |     Дом| Квартира|Дата поселения|";
        separator = "-----|---------------------------------|--------------------------|--------|---------|--------------|";
    }

    ConsoleOutput::println(header);
    ConsoleOutput::println(separator);
}

void DisplayFunctions::displayRecord(const Record& record, int index, bool showBrackets) {
    cout << right;
    if (showBrackets) {
        cout << "[ " << setw(4) << index << "| ";
    } else {
        cout << setw(6) << index << "| ";
    }
    cout << left << setw(30) << record.fio << " | " << left << setw(24) << record.street << " | " << right << setw(6) << record.house
         << " | " << right << setw(7) << record.apartment << " | " << right << setw(12) << record.date_settlement;
    if (showBrackets) {
        cout << " | ]" << endl;
    } else {
        cout << " |" << endl;
    }
}

void DisplayFunctions::displayPage(Record** data, int start, int end, bool showNumbers) {
    for (int j = start; j < end && j < RECORD_COUNT; j++) {
        if (showNumbers) {
            cout << right << setw(4) << j + 1 << " | " << left << setw(30) << data[j]->fio << " | " << left << setw(24) << data[j]->street
                 << " | " << right << setw(6) << data[j]->house << " | " << right << setw(7) << data[j]->apartment << " | " << right
                 << setw(12) << data[j]->date_settlement << " |" << endl;
        } else {
            displayRecord(*data[j], j + 1);
        }
    }
}

void DisplayFunctions::displayQueue(QueueNode* head) {
    system("cls");
    int beg = 0, cur = PAGE_SIZE;
    int flag_for_cycle = 1;
    int total_items = QueueOperations::queueLength(head);
    if (total_items == 0) {
        ConsoleOutput::println("Нет данных для отображения!");
        getch();
        return;
    }
    QueueNode* current_page_start = head;
    while (flag_for_cycle) {
        cout << endl << endl;
        displayTableHeader();
        QueueNode* temp = current_page_start;
        int items_printed = 0;
        for (int j = 0; j < PAGE_SIZE && temp != NULL; j++) {
            if (temp->data && strlen(temp->data->fio) > 0 && strlen(temp->data->date_settlement) > 0) {
                cout << right << setw(4) << beg + j + 1 << " | " << left << setw(30) << temp->data->fio << " | " << left << setw(24)
                     << temp->data->street << " | " << right << setw(6) << temp->data->house << " | " << right << setw(7)
                     << temp->data->apartment << " | " << right << setw(12) << temp->data->date_settlement << " |" << endl;
                items_printed++;
            }
            temp = temp->next;
        }
        if (items_printed == 0) {
            ConsoleOutput::println("Нет корректных данных для отображения!");
            flag_for_cycle = 0;
            getch();
            break;
        }
        displayControlMenu();
        int choice = getch();
        switch (choice) {
            case 'y':
                if (cur < total_items) {
                    for (int i = 0; i < PAGE_SIZE && current_page_start != NULL; i++) {
                        current_page_start = current_page_start->next;
                    }
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > total_items) cur = total_items;
                }
                break;
            case 'n':
                if (beg > 0) {
                    for (int i = 0; i < PAGE_SIZE && current_page_start->prev != NULL; i++) {
                        current_page_start = current_page_start->prev;
                    }
                    cur = beg;
                    beg -= PAGE_SIZE;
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

void DisplayFunctions::displaySurnameStatistics(QueueNode* head) {
    if (head == NULL) return;
    unordered_map<string, int> surnameStats;
    QueueNode* current = head;
    while (current != NULL) {
        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        surnameStats[string(surname)]++;
        current = current->next;
    }
    vector<pair<string, int>> sortedStats(surnameStats.begin(), surnameStats.end());
    sort(sortedStats.begin(), sortedStats.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    ConsoleOutput::println("Топ-10 самых частых фамилий:");
    ConsoleOutput::println("Фамилия            | Количество | Вес");
    for (int i = 0; i < min(10, (int)sortedStats.size()); i++) {
        cout << left << setw(18) << sortedStats[i].first << " | " << right << setw(10) << sortedStats[i].second << " | " << setw(3)
             << sortedStats[i].second << endl;
    }
    ConsoleOutput::println("\nОбщая статистика:");
    ConsoleOutput::printLine("Всего записей: %d", QueueOperations::queueLength(head));
    ConsoleOutput::printLine("Уникальных фамилий: %d", sortedStats.size());
}
void DisplayFunctions::displayTree(TreeNode* root) {
    if (root == NULL) {
        ConsoleOutput::println("Дерево пустое!");
        getch();
        return;
    }
    static TreeIterator iter;
    static bool first_call = true;
    if (first_call) {
        iter.current = root;
        iter.stack_size = 0;
        iter.items_printed = 0;
        TreeNode* node = root;
        while (node != NULL) {
            iter.stack[iter.stack_size++] = node;
            node = node->left;
        }
        first_call = false;
    }
    int flag_for_cycle = 1;
    while (flag_for_cycle) {
        system("cls");
        cout << endl;
        string header = "Дерево - Страница (записи " + to_string(iter.items_printed + 1) + "+):";
        ConsoleOutput::println(header);
        cout << endl;
        displayTableHeader();
        int items_on_page = 0;
        while (items_on_page < PAGE_SIZE) {
            if (iter.stack_size == 0) break;
            TreeNode* current = iter.stack[--iter.stack_size];
            cout << right << setw(4) << iter.items_printed + 1 << " | " << left << setw(30) << current->data->fio << " | " << left
                 << setw(24) << current->data->street << " | " << right << setw(6) << current->data->house << " | " << right << setw(7)
                 << current->data->apartment << " | " << right << setw(12) << current->data->date_settlement << " |" << endl;
            iter.items_printed++;
            items_on_page++;

            TreeNode* node = current->right;
            while (node != NULL) {
                iter.stack[iter.stack_size++] = node;
                node = node->left;
            }
        }
        if (items_on_page == 0) {
            ConsoleOutput::println("Обход завершен!");
            first_call = true;
            flag_for_cycle = 0;
            ConsoleOutput::print("Нажмите любую клавишу...");
            getch();
            break;
        }
        cout << endl;
        if (items_on_page == PAGE_SIZE) {
            ConsoleOutput::println("y - Следующие 20 записей\nq - Завершить");
        } else {
            ConsoleOutput::println("q - Завершить (это последняя страница)");
        }
        int choice = getch();
        switch (choice) {
            case 'y':
                if (items_on_page == PAGE_SIZE) break;
                [[fallthrough]];
            case 'q':
                flag_for_cycle = 0;
                first_call = true;
                break;
        }
    }
}
void DisplayFunctions::clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void DisplayFunctions::getYearInput(char* yearBuffer) {
    ConsoleOutput::print("Введите год для поиска (2 цифры, например 93): ");
    string input;
    getline(cin, input);
    if (input.length() >= 2) {
        yearBuffer[0] = input[0];
        yearBuffer[1] = input[1];
    } else if (input.length() == 1) {
        yearBuffer[0] = '0';
        yearBuffer[1] = input[0];
    } else {
        yearBuffer[0] = '0';
        yearBuffer[1] = '0';
    }
    yearBuffer[2] = '\0';
}

int SortingAlgorithms::compareByCompositeKey(const Record& a, const Record& b) {
    int settlementCompare = strcmp(a.date_settlement, b.date_settlement);
    if (settlementCompare != 0) return settlementCompare;
    return strcmp(a.street, b.street);
}

int SortingAlgorithms::compareByYear(const Record& a, const Record& b) { return strncmp(a.date_settlement + 6, b.date_settlement + 6, 2); }

int SortingAlgorithms::compareByYearPtr(const Record* a, const Record* b) {
    return strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
}

void SortingAlgorithms::heapifyRecordPointers(Record** records, int L, int R) {
    Record* X = records[L];
    int i = L, j;
    while (1) {
        j = 2 * i + 1;
        if (j > R) break;
        if (j < R && compareByCompositeKey(*records[j + 1], *records[j]) > 0) j++;
        if (compareByCompositeKey(*X, *records[j]) >= 0) break;
        records[i] = records[j];
        i = j;
    }
    records[i] = X;
}

void SortingAlgorithms::heapSortRecordPointers(Record** records, int n) {
    for (int L = n / 2 - 1; L >= 0; L--) {
        heapifyRecordPointers(records, L, n - 1);
    }
    int R = n - 1;
    while (R > 0) {
        Record* tmp = records[0];
        records[0] = records[R];
        records[R] = tmp;
        R--;
        heapifyRecordPointers(records, 0, R);
    }
}

void SortingAlgorithms::heapifyByYear(Record** records, int L, int R) {
    Record* X = records[L];
    int i = L, j;
    while (1) {
        j = 2 * i + 1;
        if (j > R) break;
        if (j < R && compareByYear(*records[j + 1], *records[j]) > 0) j++;
        if (compareByYear(*X, *records[j]) >= 0) break;
        records[i] = records[j];
        i = j;
    }
    records[i] = X;
}

void SortingAlgorithms::heapSortByYear(Record** records, int n) {
    for (int L = n / 2 - 1; L >= 0; L--) {
        heapifyByYear(records, L, n - 1);
    }
    int R = n - 1;
    while (R > 0) {
        Record* tmp = records[0];
        records[0] = records[R];
        records[R] = tmp;
        R--;
        heapifyByYear(records, 0, R);
    }
}

QueueNode* SearchFunctions::binarySearchByYear(Record** sortedArray, int size, const char* year) {
    QueueNode* result_head = NULL;
    QueueNode* result_tail = NULL;
    int L = 0;
    int R = size - 1;
    while (L < R) {
        int m = (L + R) / 2;
        int cmp = strncmp(sortedArray[m]->date_settlement + 6, year, 2);
        if (cmp < 0) {
            L = m + 1;
        } else {
            R = m;
        }
    }
    if (L < size && strncmp(sortedArray[L]->date_settlement + 6, year, 2) == 0) {
        int pos = L;
        while (pos < size && strncmp(sortedArray[pos]->date_settlement + 6, year, 2) == 0) {
            QueueOperations::enqueue(&result_head, &result_tail, sortedArray[pos]);
            pos++;
        }
    }
    return result_head;
}

void SearchFunctions::searchAndDisplayByYear(Record* records, Record** indexArray) {
    (void)indexArray;
    system("cls");
    Record** sortedByYear = new Record*[RECORD_COUNT];
    for (int i = 0; i < RECORD_COUNT; i++) {
        sortedByYear[i] = &records[i];
    }
    SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);
    char searchYear[3];
    DisplayFunctions::getYearInput(searchYear);
    QueueNode* searchResults = binarySearchByYear(sortedByYear, RECORD_COUNT, searchYear);
    delete[] sortedByYear;
    if (searchResults == NULL) {
        ConsoleOutput::printLine("Записей за %s год не найдено!", searchYear);
        ConsoleOutput::print("Нажмите любую клавишу...");
        getch();
        return;
    }
    int resultCount = QueueOperations::queueLength(searchResults);
    Record** tempArray = new Record*[resultCount];
    QueueNode* current = searchResults;
    for (int i = 0; i < resultCount && current != NULL; i++) {
        tempArray[i] = current->data;
        current = current->next;
    }
    SortingAlgorithms::heapSortRecordPointers(tempArray, resultCount);
    QueueNode* sortedHead = NULL;
    QueueNode* sortedTail = NULL;
    for (int i = 0; i < resultCount; i++) {
        QueueOperations::enqueue(&sortedHead, &sortedTail, tempArray[i]);
    }
    delete[] tempArray;
    QueueOperations::freeQueue(searchResults);
    DisplayFunctions::displayQueue(sortedHead);
    QueueOperations::freeQueue(sortedHead);
}

void SearchFunctions::searchBySurnamePrefix(TreeNode* root, const char* prefix, QueueNode** resultHead, QueueNode** resultTail,
                                            int* foundCount) {
    if (root == NULL) return;
    searchBySurnamePrefix(root->left, prefix, resultHead, resultTail, foundCount);
    char surname[MAX_SUFFIX_LENGTH];
    Utility::extractSurname(root->data->fio, surname, MAX_SUFFIX_LENGTH);
    if (strncmp(surname, prefix, 3) == 0) {
        QueueOperations::enqueue(resultHead, resultTail, root->data);
        (*foundCount)++;
    }
    searchBySurnamePrefix(root->right, prefix, resultHead, resultTail, foundCount);
}

void TreeOperations::addToTree(Record* data, TreeNode*& root) {
    if (root == NULL) {
        root = new TreeNode;
        root->data = data;
        root->weight = 0;
        root->left = NULL;
        root->right = NULL;
    } else {
        int cmp = strcmp(data->fio, root->data->fio);
        if (cmp < 0) {
            addToTree(data, root->left);
        } else {
            addToTree(data, root->right);
        }
    }
}

void TreeOperations::addToTreeWithWeight(Record* data, int weight, TreeNode*& root) {
    if (root == NULL) {
        root = new TreeNode;
        root->data = data;
        root->weight = weight;
        root->left = NULL;
        root->right = NULL;
    } else {
        int cmp = strcmp(data->fio, root->data->fio);
        if (cmp < 0) {
            addToTreeWithWeight(data, weight, root->left);
        } else {
            addToTreeWithWeight(data, weight, root->right);
        }
    }
}

void TreeOperations::traverseTree(TreeNode* node, int* count) {
    if (node != NULL) {
        traverseTree(node->left, count);
        cout << right << setw(4) << (*count) + 1 << " | " << left << setw(30) << node->data->fio << " | " << left << setw(24)
             << node->data->street << " | " << right << setw(6) << node->data->house << " | " << right << setw(7) << node->data->apartment
             << " | " << right << setw(12) << node->data->date_settlement << " |" << endl;
        (*count)++;
        traverseTree(node->right, count);
    }
}

void TreeOperations::freeTree(TreeNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
    }
}

TreeNode* TreeOperations::buildWeightedTree(WeightedRecord* weightedRecords, int count) {
    if (count == 0) return NULL;
    TreeNode* root = NULL;
    for (int i = 0; i < count; i++) {
        addToTreeWithWeight(weightedRecords[i].data, weightedRecords[i].weight, root);
    }
    return root;
}

void QueueOperations::enqueue(QueueNode** head, QueueNode** tail, Record* value) {
    QueueNode* p = new QueueNode;
    p->data = value;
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

int QueueOperations::queueLength(QueueNode* head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

void QueueOperations::freeQueue(QueueNode* head) {
    QueueNode* current = head;
    while (current != NULL) {
        QueueNode* next = current->next;
        delete current;
        current = next;
    }
}

WeightedRecord* QueueOperations::calculateSurnameWeights(QueueNode* head, int& count) {
    if (head == NULL) {
        count = 0;
        return NULL;
    }
    unordered_map<string, int> surnameFrequency;
    QueueNode* current = head;
    int totalCount = 0;
    while (current != NULL) {
        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        surnameFrequency[string(surname)]++;
        totalCount++;
        current = current->next;
    }
    WeightedRecord* weightedRecords = new WeightedRecord[totalCount];
    current = head;
    count = 0;
    while (current != NULL) {
        weightedRecords[count].data = current->data;
        char surname[MAX_SUFFIX_LENGTH];
        Utility::extractSurname(current->data->fio, surname, MAX_SUFFIX_LENGTH);
        weightedRecords[count].weight = surnameFrequency[string(surname)];
        count++;
        current = current->next;
    }
    return weightedRecords;
}

void Utility::extractSurname(const char* fio, char* surname, int maxLength) {
    int i = 0;
    while (fio[i] != ' ' && fio[i] != '\0' && i < maxLength - 1) {
        surname[i] = fio[i];
        i++;
    }
    surname[i] = '\0';
}

const char* Utility::getSymbolDisplay(unsigned char ch) {
    static char buffer[20];
    if (ch == ' ')
        return "[space]";
    else if (ch == '\n')
        return "\\n";
    else if (ch == '\t')
        return "\\t";
    else if (ch == '\r')
        return "\\r";
    else if (ch == 0)
        return "[NULL]";
    else if (ch >= 32 && ch <= 126) {
        buffer[0] = ch;
        buffer[1] = '\0';
        return buffer;
    } else if (ch <= 0x1F) {
        sprintf(buffer, "[0x%02X]", ch);
        return buffer;
    } else if (ch >= 128) {
        static const char* cp866_table[256] = {0};
        static bool table_initialized = false;
        if (!table_initialized) {
            for (int i = 32; i <= 126; i++) {
                cp866_table[i] = "";
            }
            for (int i = 0; i < 128; i++) {
                cp866_table[128 + i] = CP866_SYMBOLS[i];
            }
            for (int i = 0; i < 256; i++) {
                if (cp866_table[i] == 0 && i >= 32 && i <= 126) {
                    static char ascii_chars[256][2];
                    ascii_chars[i][0] = (char)i;
                    ascii_chars[i][1] = '\0';
                    cp866_table[i] = ascii_chars[i];
                }
            }
            table_initialized = true;
        }
        if (cp866_table[ch] != 0 && cp866_table[ch][0] != '\0') {
            return cp866_table[ch];
        }
    }
    sprintf(buffer, "[0x%02X]", ch);
    return buffer;
}
string Utility::getFormattedSymbol(unsigned char ch) {
    static char buffer[32];
    if (ch == ' ') {
        return "\" \"";
    } else if (ch == '\n') {
        return "\\n";
    } else if (ch == '\t') {
        return "\\t";
    } else if (ch == '\r') {
        return "\\r";
    } else if (ch <= 0x1F || ch == 0x7F) {
        return "   ";
    } else if (ch >= 32 && ch <= 126) {
        buffer[0] = (char)ch;
        buffer[1] = '\0';
        return string(buffer);
    } else if (ch >= 128) {
        if ((ch >= 0x80 && ch <= 0xAF) || (ch >= 0xE0 && ch <= 0xEF) || ch == 0xF0 || ch == 0xF1) {
            return string(CP866_SYMBOLS[ch - 0x80]);
        } else {
            return "   ";
        }
    }
    return "   ";
}

string Utility::getSymbolForHuffmanTable(unsigned char ch) {
    static char buffer[32];
    if (ch == ' ') {
        return "\" \"";
    } else if (ch == '\n') {
        return "\\\\n";
    } else if (ch == '\t') {
        return "\\\\t";
    } else if (ch == '\r') {
        return "\\\\r";
    } else if (ch <= 0x1F || ch == 0x7F) {
        return "   ";
    } else if (ch >= 128) {
        if ((ch >= 0x80 && ch <= 0xAF) || (ch >= 0xE0 && ch <= 0xEF) || ch == 0xF0 || ch == 0xF1) {
            return string(CP866_SYMBOLS[ch - 0x80]);
        } else {
            return "   ";
        }
    }
    buffer[0] = (char)ch;
    buffer[1] = '\0';
    return string(buffer);
}

string Utility::getCP866Symbol(unsigned char ch) {
    char buffer[2] = {(char)ch, '\0'};
    return DisplayFunctions::convertToCP866(buffer);
}

int HuffmanCoding::Up(int n, double q, double P[]) {
    int j = 0;
    for (int i = n - 2; i >= 1; i--) {
        if (P[i - 1] <= q) {
            P[i] = P[i - 1];
        } else {
            j = i;
            break;
        }
    }
    P[j] = q;
    return j;
}

void HuffmanCoding::Down(int n, int j, int C[][MAX_CODE_LEN], int L[]) {
    int S[MAX_CODE_LEN];
    int Ls = L[j];
    for (int k = 0; k < Ls; k++) S[k] = C[j][k];
    for (int i = j; i <= n - 3; i++) {
        for (int k = 0; k < L[i + 1]; k++) C[i][k] = C[i + 1][k];
        L[i] = L[i + 1];
    }
    for (int k = 0; k < Ls; k++) {
        C[n - 2][k] = S[k];
        C[n - 1][k] = S[k];
    }
    C[n - 2][Ls] = 0;
    C[n - 1][Ls] = 1;
    L[n - 2] = Ls + 1;
    L[n - 1] = Ls + 1;
}

void HuffmanCoding::Huffman(int n, double P[], int C[][MAX_CODE_LEN], int L[]) {
    if (n == 2) {
        C[0][0] = 0;
        L[0] = 1;
        C[1][0] = 1;
        L[1] = 1;
        return;
    }
    double q = P[n - 2] + P[n - 1];
    int j = Up(n, q, P);
    Huffman(n - 1, P, C, L);
    Down(n, j, C, L);
}

double HuffmanCoding::calculateEntropy(const double probabilities[], int n) {
    double entropy = 0.0;
    for (int i = 0; i < n; i++) {
        if (probabilities[i] > 0) {
            entropy -= probabilities[i] * (log(probabilities[i]) / log(2.0));
        }
    }
    return entropy;
}

bool HuffmanCoding::checkKraftInequality(const vector<int>& codeLengths) {
    double kraftSum = 0.0;
    for (int length : codeLengths) {
        kraftSum += pow(2.0, -double(length));
    }
    return kraftSum <= 1.0 + 1e-10;
}

double HuffmanCoding::calculateAverageLength(const vector<string>& codes, const vector<double>& probabilities) {
    if (codes.size() != probabilities.size() || codes.empty()) {
        return 0.0;
    }
    double avgLength = 0.0;
    for (size_t i = 0; i < codes.size(); i++) {
        avgLength += probabilities[i] * codes[i].length();
    }
    return avgLength;
}

string HuffmanCoding::codeToString(const int code[], int length) {
    string result;
    for (int i = 0; i < length; i++) {
        result += (code[i] == 0) ? '0' : '1';
    }
    return result;
}

void HuffmanCoding::buildHuffmanCodes(const vector<unsigned char>& symbols, const vector<double>& probabilities, vector<string>& codes,
                                      vector<int>& lengths) {
    int n = symbols.size();
    if (n == 0) return;
    vector<double> P = probabilities;
    vector<pair<double, int>> sortedPairs;
    for (int i = 0; i < n; i++) {
        sortedPairs.push_back({P[i], i});
    }
    sort(sortedPairs.begin(), sortedPairs.end(), [](const pair<double, int>& a, const pair<double, int>& b) { return a.first > b.first; });
    vector<double> sortedProbabilities(n);
    vector<int> indexMap(n);
    for (int i = 0; i < n; i++) {
        sortedProbabilities[i] = sortedPairs[i].first;
        indexMap[i] = sortedPairs[i].second;
    }
    int C[MAX_CODE_LEN][MAX_CODE_LEN] = {0};
    int L[MAX_CODE_LEN] = {0};
    Huffman(n, &sortedProbabilities[0], C, L);
    codes.resize(n);
    lengths.resize(n);
    vector<string> tempCodes(n);
    for (int i = 0; i < n; i++) {
        string code = "";
        for (int j = 0; j < L[i]; j++) {
            code += (C[i][j] == 0) ? '0' : '1';
        }
        tempCodes[i] = code;
    }
    for (int i = 0; i < n; i++) {
        int originalIndex = indexMap[i];
        codes[originalIndex] = tempCodes[i];
        lengths[originalIndex] = L[i];
    }
}
bool HuffmanCoding::encodeFile(const char* inputFilename, const char* outputFilename, const vector<unsigned char>& symbols,
                               const vector<string>& codes, int n) {
    FILE* inputFile = fopen(inputFilename, "rb");
    FILE* outputFile = fopen(outputFilename, "wb");
    if (!inputFile || !outputFile) {
        if (inputFile) fclose(inputFile);
        if (outputFile) fclose(outputFile);
        ConsoleOutput::printLine("   Не удалось открыть файлы!");
        return false;
    }
    unordered_map<unsigned char, string> codeMap;
    for (int i = 0; i < n; i++) {
        codeMap[symbols[i]] = codes[i];
    }
    string bitBuffer = "";
    int totalSymbols = 0;
    int c;
    while ((c = fgetc(inputFile)) != EOF) {
        unsigned char ch = (unsigned char)c;
        totalSymbols++;
        if (codeMap.find(ch) != codeMap.end()) {
            string code = codeMap[ch];
            bitBuffer += code;
            while (bitBuffer.length() >= 8) {
                unsigned char outputByte = 0;
                for (int i = 0; i < 8; i++) {
                    outputByte = (outputByte << 1) | (bitBuffer[i] - '0');
                }
                fputc(outputByte, outputFile);
                bitBuffer = bitBuffer.substr(8);
            }
        } else {
            ConsoleOutput::printLine("   Символ 0x%02X не найден в алфавите!", ch);
            fclose(inputFile);
            fclose(outputFile);
            return false;
        }
    }
    fclose(inputFile);
    if (!bitBuffer.empty()) {
        int paddingBits = 8 - bitBuffer.length();
        for (int i = 0; i < paddingBits; i++) {
            bitBuffer += '0';
        }
        unsigned char outputByte = 0;
        for (int i = 0; i < 8; i++) {
            outputByte = (outputByte << 1) | (bitBuffer[i] - '0');
        }
        fputc(outputByte, outputFile);
        ConsoleOutput::printLine("   Добавлено padding бит: %d", paddingBits);
    }
    fclose(outputFile);
    ConsoleOutput::printLine("   Закодировано символов: %d", totalSymbols);
    return true;
}

bool HuffmanCoding::decodeFile(const char* inputFilename, const char* outputFilename, const vector<unsigned char>& symbols,
                               const vector<string>& codes, int n) {
    struct DecodeNode {
        unsigned char symbol;
        bool isLeaf;
        DecodeNode* zero;
        DecodeNode* one;

        DecodeNode() : symbol(0), isLeaf(false), zero(nullptr), one(nullptr) {}
    };
    DecodeNode* root = new DecodeNode();
    for (int i = 0; i < n; i++) {
        DecodeNode* currentNode = root;
        const string& code = codes[i];
        for (char bit : code) {
            if (bit == '0') {
                if (!currentNode->zero) currentNode->zero = new DecodeNode();
                currentNode = currentNode->zero;
            } else {
                if (!currentNode->one) currentNode->one = new DecodeNode();
                currentNode = currentNode->one;
            }
        }
        currentNode->isLeaf = true;
        currentNode->symbol = symbols[i];
    }
    FILE* inputFile = fopen(inputFilename, "rb");
    if (!inputFile) {
        function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node) {
            if (!node) return;
            deleteTree(node->zero);
            deleteTree(node->one);
            delete node;
        };
        deleteTree(root);
        ConsoleOutput::printLine("   Не удалось открыть входной файл!");
        return false;
    }
    fseek(inputFile, 0, SEEK_END);
    long fileSize = ftell(inputFile);
    fseek(inputFile, 0, SEEK_SET);
    if (fileSize == 0) {
        fclose(inputFile);
        function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node) {
            if (!node) return;
            deleteTree(node->zero);
            deleteTree(node->one);
            delete node;
        };
        deleteTree(root);
        ConsoleOutput::printLine("   Входной файл пуст!");
        return false;
    }
    FILE* outputFile = fopen(outputFilename, "wb");
    if (!outputFile) {
        fclose(inputFile);
        function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node) {
            if (!node) return;
            deleteTree(node->zero);
            deleteTree(node->one);
            delete node;
        };
        deleteTree(root);
        ConsoleOutput::printLine("   Не удалось создать выходной файл!");
        return false;
    }
    string bitBuffer = "";
    int decodedChars = 0;
    for (long bytePos = 0; bytePos < fileSize; bytePos++) {
        int c = fgetc(inputFile);
        if (c == EOF) break;
        unsigned char byte = (unsigned char)c;
        for (int i = 7; i >= 0; i--) {
            bitBuffer += ((byte >> i) & 1) ? '1' : '0';
        }
        while (true) {
            DecodeNode* currentNode = root;
            bool found = false;
            size_t bitsUsed = 0;
            for (size_t i = 0; i < bitBuffer.length(); i++) {
                if (bitBuffer[i] == '0') {
                    if (!currentNode->zero) break;
                    currentNode = currentNode->zero;
                } else {
                    if (!currentNode->one) break;
                    currentNode = currentNode->one;
                }
                bitsUsed++;
                if (currentNode->isLeaf) {
                    fputc(currentNode->symbol, outputFile);
                    decodedChars++;
                    if (bitsUsed <= bitBuffer.length()) {
                        bitBuffer = bitBuffer.substr(bitsUsed);
                    } else {
                        bitBuffer.clear();
                    }
                    found = true;
                    break;
                }
            }
            if (!found) break;
        }
    }
    fclose(inputFile);
    fclose(outputFile);
    function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node) {
        if (!node) return;
        deleteTree(node->zero);
        deleteTree(node->one);
        delete node;
    };
    deleteTree(root);
    ConsoleOutput::printLine("   Декодировано символов: %d", decodedChars - 1);
    return true;
}
void HuffmanCoding::analyzeAndBuildHuffmanFromFile(const char* filename) {
    system("cls");
    system("chcp 866 > nul");
    FILE* file = fopen(filename, "rb");
    if (!file) {
        ConsoleOutput::printLine("Ошибка открытия файла: %s", filename);
        getch();
        return;
    }
    unordered_map<unsigned char, int> charFrequency;
    int totalChars = 0;
    ConsoleOutput::printLine("Анализирую все байты в файле %s...", filename);
    int c;
    while ((c = fgetc(file)) != EOF) {
        unsigned char ch = (unsigned char)c;
        charFrequency[ch]++;
        totalChars++;
    }
    fclose(file);
    if (totalChars == 0) {
        ConsoleOutput::printLine("Файл пустой или не содержит символов!");
        getch();
        return;
    }
    ConsoleOutput::printLine("Проанализировано байт: %d", totalChars);
    ConsoleOutput::printLine("Уникальных байт: %d\n", charFrequency.size());
    vector<pair<unsigned char, double>> charProbs;
    for (const auto& pair : charFrequency) {
        if (pair.second > 0) {
            charProbs.push_back({pair.first, (double)pair.second / totalChars});
        }
    }
    sort(charProbs.begin(), charProbs.end(),
         [](const pair<unsigned char, double>& a, const pair<unsigned char, double>& b) { return a.second > b.second; });
    int n = charProbs.size();
    if (n < 2) {
        ConsoleOutput::printLine("Недостаточно уникальных символов для построения кода Хаффмана!");
        getch();
        return;
    }
    vector<double> probabilities(n);
    vector<unsigned char> symbols(n);
    for (int i = 0; i < n; i++) {
        symbols[i] = charProbs[i].first;
        probabilities[i] = charProbs[i].second;
    }
    vector<string> huffmanCodes;
    vector<int> codeLengths;
    ConsoleOutput::println("Построение кода Хаффмана...");
    buildHuffmanCodes(symbols, probabilities, huffmanCodes, codeLengths);
    double entropy = calculateEntropy(&probabilities[0], n);
    double avgLength = calculateAverageLength(huffmanCodes, probabilities);
    double kraftSum = 0.0;
    for (int length : codeLengths) {
        kraftSum += pow(2.0, -double(length));
    }
    double redundancy = avgLength - entropy;
    ConsoleOutput::printLine("\nКод Хаффмана (%d символов)", n);
    string table_top =
        "======================================================================"
        "================================";
    ConsoleOutput::println(table_top);
    string table_bar = "| #  | Символ       | Вероятность | Кодовое слово   | Длина |";
    ConsoleOutput::println(table_bar);
    ConsoleOutput::println("======================================================================================================");
    int displayedCount = 1;
    for (int i = 0; i < n; i++) {
        string displayStr = Utility::getFormattedSymbol(symbols[i]);
        if (displayStr.empty()) {
            continue;
        }
        cout << "| " << setw(3) << left << displayedCount << "| " << setw(13) << left << DisplayFunctions::convertToCP866(displayStr)
             << " | " << setw(11) << fixed << setprecision(6) << probabilities[i] << " | " << setw(15) << left << huffmanCodes[i] << " | "
             << setw(5) << left << codeLengths[i] << " |" << endl;
        displayedCount++;
    }
    string table_top2 = "============================================================";
    ConsoleOutput::println(table_top2);
    double prob = 0;
    for (int i = 0; i < n; i++) {
        prob += probabilities[i];
    }
    ConsoleOutput::printLine("\nСумма вероятностей : %f", prob);
    ConsoleOutput::println("\n");
    string table2_top = "===================================================================";
    ConsoleOutput::println(table2_top);
    string table2_header = "| Неравенство Крафта |  Энтропия | Средняя длина  | Избыточность  |";
    ConsoleOutput::println(table2_header);
    ConsoleOutput::println(table2_top);
    cout << "| " << setw(18) << left << kraftSum << " | " << setw(9) << fixed << setprecision(6) << entropy << " | " << setw(14) << fixed
         << setprecision(6) << avgLength << " | " << setw(13) << fixed << setprecision(6) << redundancy << " |" << endl;
    ConsoleOutput::printLine("%s\n", table2_top.c_str());
    ConsoleOutput::println("Статистика:");
    ConsoleOutput::printLine("Всего байт в файле: %d", totalChars);
    ConsoleOutput::printLine("Уникальных байт: %d", n);
    ConsoleOutput::printLine("Энтропия: %.6f бит/символ", entropy);
    ConsoleOutput::printLine("Средняя длина кода: %.6f бит/символ", avgLength);
    ConsoleOutput::printLine("Избыточность: %.6f бит/символ", redundancy);
    ConsoleOutput::printLine("Сумма Крафта: %.10f", kraftSum);
    if (avgLength > 0) {
        double efficiency = (entropy / avgLength) * 100.0;
        ConsoleOutput::printLine("Эффективность кодирования: %.2f%%", efficiency);
    }
    ConsoleOutput::println("\nРаспределение длин кодов:");
    unordered_map<int, int> lengthDistribution;
    int maxLen = 0, minLen = INT_MAX;
    for (int len : codeLengths) {
        lengthDistribution[len]++;
        if (len > maxLen) maxLen = len;
        if (len < minLen) minLen = len;
    }
    ConsoleOutput::printLine("Минимальная длина: %d", minLen);
    ConsoleOutput::printLine("Максимальная длина: %d", maxLen);
    for (int len = minLen; len <= maxLen; len++) {
        if (lengthDistribution.count(len)) {
            ConsoleOutput::printLine("  Длина %d: %d символов (%.1f%%)", len, lengthDistribution[len],
                                     (double)lengthDistribution[len] / n * 100.0);
        }
    }
    ConsoleOutput::println("\nПример закодированных данных (первые 20 байт файла):");
    file = fopen(filename, "rb");
    if (file) {
        ConsoleOutput::print("Закодированный текст: ");
        int charsToShow = 20;
        for (int i = 0; i < charsToShow; i++) {
            int c = fgetc(file);
            if (c == EOF) break;
            unsigned char ch = (unsigned char)c;
            for (int j = 0; j < n; j++) {
                if (symbols[j] == ch) {
                    cout << huffmanCodes[j] << " ";
                    break;
                }
            }
        }
        fclose(file);
        cout << endl;
    }
    ConsoleOutput::println("\n\nКОДИРОВАНИЕ ФАЙЛА И АНАЛИЗ СЖАТИЯ");
    ConsoleOutput::println("======================================\n");
    ConsoleOutput::print(
        "Хотите закодировать файл %s с использованием построенного кода "
        "Хаффмана? (y/n): ",
        filename);
    string choiceInput;
    getline(cin, choiceInput);
    char choice = choiceInput.empty() ? 'n' : choiceInput[0];
    cout << choice << "\n\n";
    if (choice == 'y' || choice == 'Y') {
        const char* encodedFilename = "testBase4cod.txt";
        const char* decodedFilename = "testBase4decoded.dat";
        ConsoleOutput::println("1. Кодирование файла...");
        if (encodeFile(filename, encodedFilename, symbols, huffmanCodes, n)) {
            ConsoleOutput::println("2. Проверка корректности кодирования...");
            if (decodeFile(encodedFilename, decodedFilename, symbols, huffmanCodes, n)) {
                ConsoleOutput::println("3. Сравнение файлов...");
                bool filesIdentical = true;
                FILE* origFile = fopen(filename, "rb");
                FILE* decFile = fopen(decodedFilename, "rb");
                if (origFile && decFile) {
                    int c1, c2;
                    int charCount = 0;
                    bool file1Ended = false;
                    bool file2Ended = false;
                    while (true) {
                        c1 = fgetc(origFile);
                        c2 = fgetc(decFile);
                        if (c1 == EOF) file1Ended = true;
                        if (c2 == EOF) file2Ended = true;
                        if (file1Ended && file2Ended) break;
                        charCount++;
                    }
                    if (filesIdentical) {
                        ConsoleOutput::printLine("   ✓ Файлы идентичны! Всего символов: %d", charCount - 1);
                    }
                    fclose(origFile);
                    fclose(decFile);
                    remove(decodedFilename);
                }
                FILE* encodedFile = fopen(encodedFilename, "rb");
                fseek(encodedFile, 0, SEEK_END);
                long encodedSize = ftell(encodedFile);
                fclose(encodedFile);
                ConsoleOutput::println("\n4. Результаты кодирования:");
                ConsoleOutput::println("   -----------------------");
                double originalSize = totalChars;
                double compressionRatio = (1.0 - encodedSize / originalSize) * 100.0;
                double bitsPerSymbol = (encodedSize * 8.0) / totalChars;
                ConsoleOutput::printLine("   Исходный файл: %s", filename);
                ConsoleOutput::printLine("   Закодированный файл: %s", encodedFilename);
                ConsoleOutput::printLine("   Размер исходного файла: %.0f байт", originalSize);
                ConsoleOutput::printLine("   Размер закодированного файла: %ld байт", encodedSize);
                ConsoleOutput::printLine("   Коэффициент сжатия: %.2f%%", compressionRatio);
                ConsoleOutput::printLine("   Бит на символ: %.4f", bitsPerSymbol);
                ConsoleOutput::printLine("   Теоретический предел (энтропия): %.4f бит/символ", entropy);
                ConsoleOutput::printLine("   Эффективность: %.2f%%", (entropy / bitsPerSymbol) * 100.0);
                ConsoleOutput::printLine("   Степень сжатия: %.2f:1", originalSize / encodedSize);
                if (filesIdentical) {
                    ConsoleOutput::println("   Кодирование выполнено корректно!");
                } else {
                    ConsoleOutput::println("   Ошибка кодирования! Файлы отличаются.");
                }
            } else {
                ConsoleOutput::println("Ошибка декодирования файла!");
            }
        } else {
            ConsoleOutput::println("Ошибка кодирования файла!");
        }
    } else {
        ConsoleOutput::println("Кодирование файла отменено.");
    }
    ConsoleOutput::println("\n\nНажмите любую клавишу для продолжения...");
    getch();
}

void MainMenu::showSortedTable(Record** indexArray) {
    system("cls");
    int beg = 0, cur = PAGE_SIZE, flag_for_cycle = 1;
    while (flag_for_cycle) {
        cout << endl << endl;
        DisplayFunctions::displayTableHeader();
        DisplayFunctions::displayPage(indexArray, beg, cur, true);
        cout << endl << endl;
        DisplayFunctions::displayControlMenu();
        int page_choice = getch();
        switch (page_choice) {
            case 'y':
                if (cur < RECORD_COUNT) {
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > RECORD_COUNT) cur = RECORD_COUNT;
                }
                break;
            case 'n':
                if (beg > 0) {
                    cur = beg;
                    beg -= PAGE_SIZE;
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

void MainMenu::showUnsortedTable(Record* records) {
    system("cls");
    int beg = 0, cur = PAGE_SIZE, flag_for_cycle = 1;
    while (flag_for_cycle) {
        cout << endl << endl;
        DisplayFunctions::displayTableHeader();
        for (int j = beg; j < cur && j < RECORD_COUNT; j++) {
            cout << right << setw(4) << j + 1 << " | " << left << setw(30) << records[j].fio << " | " << left << setw(24)
                 << records[j].street << " | " << right << setw(6) << records[j].house << " | " << right << setw(7) << records[j].apartment
                 << " | " << right << setw(12) << records[j].date_settlement << " |" << endl;
        }
        cout << endl << endl;
        DisplayFunctions::displayControlMenu();
        int page_choice = getch();
        switch (page_choice) {
            case 'y':
                if (cur < RECORD_COUNT) {
                    beg = cur;
                    cur += PAGE_SIZE;
                    if (cur > RECORD_COUNT) cur = RECORD_COUNT;
                }
                break;

            case 'n':
                if (beg > 0) {
                    cur = beg;
                    beg -= PAGE_SIZE;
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

void MainMenu::searchRecordInUnsortedTable(Record* records) {
    system("cls");
    ConsoleOutput::print("Введите номер записи (1-4000): ");
    int record_num;
    cin >> record_num;
    DisplayFunctions::clearInputBuffer();
    if (record_num < 1 || record_num > RECORD_COUNT) {
        ConsoleOutput::println("Неверный номер записи!");
        getch();
        return;
    }
    system("cls");
    int first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    int last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT) {
        first = RECORD_COUNT - PAGE_SIZE + 1;
        last = RECORD_COUNT;
    }
    DisplayFunctions::displayTableHeader(true);
    for (int i = first; i < record_num; i++) {
        DisplayFunctions::displayRecord(records[i - 1], i);
    }
    DisplayFunctions::displayRecord(records[record_num - 1], record_num, true);
    for (int i = record_num + 1; i <= last; i++) {
        DisplayFunctions::displayRecord(records[i - 1], i);
    }
    ConsoleOutput::println("\nq - к Меню");
    getch();
}

void MainMenu::searchRecordInSortedTable(Record** indexArray) {
    system("cls");
    ConsoleOutput::print("Введите номер записи (1-4000): ");
    int record_num;
    cin >> record_num;
    DisplayFunctions::clearInputBuffer();
    if (record_num < 1 || record_num > RECORD_COUNT) {
        ConsoleOutput::println("Неверный номер записи!");
        getch();
        return;
    }
    system("cls");
    int first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    int last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT) {
        first = RECORD_COUNT - PAGE_SIZE + 1;
        last = RECORD_COUNT;
    }
    DisplayFunctions::displayTableHeader(true);
    for (int i = first; i < record_num; i++) {
        DisplayFunctions::displayRecord(*indexArray[i - 1], i);
    }
    DisplayFunctions::displayRecord(*indexArray[record_num - 1], record_num, true);
    for (int i = record_num + 1; i <= last; i++) {
        DisplayFunctions::displayRecord(*indexArray[i - 1], i);
    }
    ConsoleOutput::println("\nq - к Меню");
    getch();
}

void MainMenu::handleTreeOperations(Record* records, Record** indexArray) {
    (void)indexArray;
    system("cls");
    Record** sortedByYear = new Record*[RECORD_COUNT];
    for (int i = 0; i < RECORD_COUNT; i++) {
        sortedByYear[i] = &records[i];
    }
    SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);
    char searchYear[3];
    DisplayFunctions::getYearInput(searchYear);
    QueueNode* searchResults = SearchFunctions::binarySearchByYear(sortedByYear, RECORD_COUNT, searchYear);
    delete[] sortedByYear;
    if (searchResults == NULL) {
        ConsoleOutput::printLine("Записей за %s год не найдено!", searchYear);
        ConsoleOutput::print("Нажмите любую клавишу...");
        getch();
        return;
    }
    int weightedCount;
    WeightedRecord* weightedRecords = QueueOperations::calculateSurnameWeights(searchResults, weightedCount);
    if (weightedCount > 0) {
        DisplayFunctions::displaySurnameStatistics(searchResults);
        ConsoleOutput::print("\nНажмите любую клавишу для продолжения...");
        getch();
        TreeNode* weightedTree = TreeOperations::buildWeightedTree(weightedRecords, weightedCount);
        system("cls");
        ConsoleOutput::printLine("Дерево из результатов поиска за %s год:", searchYear);
        cout << endl;
        DisplayFunctions::displayTableHeader();
        DisplayFunctions::displayTree(weightedTree);
        ConsoleOutput::print("\nХотите выполнить поиск по фамилии в этом дереве? (y/n): ");
        int searchChoice = getch();
        cout << (char)searchChoice << endl;
        if (searchChoice == 'y' || searchChoice == 'Y') {
            system("cls");
            ConsoleOutput::print("Введите фамилию: ");
            char prefix[4];
            string input;
            getline(cin, input);
            strncpy(prefix, input.c_str(), 3);
            prefix[3] = '\0';
            QueueNode* searchResults2 = NULL;
            QueueNode* searchTail2 = NULL;
            int foundCount = 0;
            SearchFunctions::searchBySurnamePrefix(weightedTree, prefix, &searchResults2, &searchTail2, &foundCount);
            system("cls");
            if (foundCount == 0) {
                ConsoleOutput::printLine("Записей с фамилией начинающейся на \"%s\" не найдено!", prefix);
            } else {
                cout << endl;
                DisplayFunctions::displayTableHeader();

                int count = 0;
                QueueNode* current = searchResults2;
                while (current != NULL) {
                    cout << right << setw(4) << count + 1 << " | " << left << setw(30) << current->data->fio << " | " << left << setw(24)
                         << current->data->street << " | " << right << setw(6) << current->data->house << " | " << right << setw(7)
                         << current->data->apartment << " | " << right << setw(12) << current->data->date_settlement << " |" << endl;
                    count++;
                    current = current->next;
                }
                ConsoleOutput::printLine("\nНайдено записей: %d", foundCount);
                QueueOperations::freeQueue(searchResults2);
            }
            ConsoleOutput::print("\nНажмите любую клавишу для продолжения...");
            getch();
        }
        TreeOperations::freeTree(weightedTree);
        delete[] weightedRecords;
    }
    QueueOperations::freeQueue(searchResults);
    ConsoleOutput::print("\nНажмите любую клавишу для возврата в меню...");
    getch();
}

void MainMenu::mainMenu(Record* records, Record** indexArray) {
    int flag_return = 1;
    while (flag_return) {
        system("cls");
        ConsoleOutput::println("Меню:");
        ConsoleOutput::println("1 - Показать отсортированную таблицу");
        ConsoleOutput::println("2 - Показать неотсортированную таблицу");
        ConsoleOutput::println("3 - Поиск записи в неотсортированной таблице");
        ConsoleOutput::println("4 - Поиск записи в отсортированной таблице");
        ConsoleOutput::println("5 - Двоичный поиск по году");
        ConsoleOutput::println("6 - Вывод дерева с весами фамилий");
        ConsoleOutput::println("7 - Анализ файла и построение кода Хаффмана");
        ConsoleOutput::println("q - Выйти из программы");
        ConsoleOutput::print("Выберите опцию: ");
        int choice = getch();
        cout << (char)choice << endl;
        switch (choice) {
            case '1':
                showSortedTable(indexArray);
                break;
            case '2':
                showUnsortedTable(records);
                break;
            case '3':
                searchRecordInUnsortedTable(records);
                break;
            case '4':
                searchRecordInSortedTable(indexArray);
                break;
            case '5':
                SearchFunctions::searchAndDisplayByYear(records, indexArray);
                break;
            case '6':
                handleTreeOperations(records, indexArray);
                break;
            case '7':
                HuffmanCoding::analyzeAndBuildHuffmanFromFile("testBase4.dat");
                break;
            case 'q':
                flag_return = 0;
                system("cls");
                ConsoleOutput::println("Программа завершена.");
                break;
            default:
                ConsoleOutput::println("Неверный выбор! Нажмите любую клавишу...");
                getch();
                break;
        }
    }
}

int main() {
    DisplayFunctions::initializeConsole();
    Record* records = nullptr;
    Record** indexArray = nullptr;
    int recordCount = 0;
    if (!FileOperations::loadDataFromFile("testBase4.dat", records, indexArray, recordCount)) {
        return 1;
    }
    ConsoleOutput::printLine("Загружено записей: %d", recordCount);
    SortingAlgorithms::heapSortRecordPointers(indexArray, recordCount);
    MainMenu::mainMenu(records, indexArray);
    FileOperations::cleanupMemory(records, indexArray);
    return 0;
}