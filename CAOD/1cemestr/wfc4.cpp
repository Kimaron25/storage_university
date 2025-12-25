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

/**
 * @brief Максимально возможное количество записей в файле базы данных.
 */
const int RECORD_COUNT = 4000;

/**
 * @brief Размер страницы для постраничного вывода данных в консоль.
 * Обычно 20 записей на страницу.
 */
const int PAGE_SIZE = 20;

/**
 * @brief Максимальный размер стека для итератора обхода дерева.
 * Используется для нерекурсивного обхода (in-order traversal).
 */
const int MAX_TREE_STACK = 100;

/**
 * @brief Максимальная длина фамилии, извлекаемой из поля ФИО.
 */
const int MAX_SUFFIX_LENGTH = 32;

/**
 * @brief Максимальная длина названия улицы.
 */
const int MAX_STREET_LENGTH = 18;

/**
 * @brief Длина поля даты поселения (например, "DD.MM.YY").
 */
const int DATE_LENGTH = 10;

/**
 * @brief Максимальная длина кода Хаффмана в битах.
 */
const int MAX_CODE_LEN = 256;

/**
 * @brief Структура, представляющая одну запись в базе данных.
 * Содержит информацию о жильце и месте поселения.
 */
struct Record {
  /** ФИО жильца (до 32 символов). */
  char fio[32];
  /** Название улицы (до 18 символов). */
  char street[18];
  /** Номер дома. */
  short int house;
  /** Номер квартиры. */
  short int apartment;
  /** Дата поселения в формате DD.MM.YY. */
  char date_settlement[DATE_LENGTH];
};

/**
 * @brief Узел бинарного дерева поиска.
 * Используется для поиска по ФИО.
 */
struct TreeNode {
  /** Указатель на данные записи (Record). */
  Record* data;
  /** Вес узла (используется для построения дерева по частоте фамилий). */
  int weight;
  /** Указатель на левого потомка. */
  TreeNode* left;
  /** Указатель на правого потомка. */
  TreeNode* right;
};

/**
 * @brief Узел двусвязного списка/очереди.
 * Используется для хранения результатов поиска.
 */
struct QueueNode {
  /** Указатель на данные записи (Record). */
  Record* data;
  /** Указатель на следующий узел в списке. */
  QueueNode* next;
  /** Указатель на предыдущий узел в списке. */
  QueueNode* prev;
};

/**
 * @brief Структура для хранения записи с ее весом (частотой).
 * Используется для подготовки данных для взвешенного дерева.
 */
struct WeightedRecord {
  /** Указатель на данные записи (Record). */
  Record* data;
  /** Вес (частота) записи. */
  int weight;
};

/**
 * @brief Структура-итератор для нерекурсивного постраничного обхода дерева.
 * Позволяет отображать большие деревья без переполнения стека.
 */
struct TreeIterator {
  /** Текущий узел обхода. */
  TreeNode* current;
  /** Стек для хранения узлов (для in-order обхода). */
  TreeNode* stack[MAX_TREE_STACK];
  /** Размер стека. */
  int stack_size;
  /** Количество уже выведенных элементов. */
  int items_printed;
};

/**
 * @brief Пространство имен для операций с файлами.
 */
namespace FileOperations {
/**
 * @brief Загружает данные из бинарного файла в память.
 *
 * @param filename Имя файла для загрузки.
 * @param records Указатель на массив всех записей.
 * @param indexArray Указатель на массив указателей на записи (индексный
 * массив).
 * @param count Ссылка на переменную, в которую будет записано фактическое
 * количество загруженных записей.
 * @return true, если данные успешно загружены, false в противном случае.
 */
bool loadDataFromFile(const char* filename, Record*& records,
                      Record**& indexArray, int& count);

/**
 * @brief Очищает динамически выделенную память.
 *
 * @param records Указатель на массив записей.
 * @param indexArray Указатель на индексный массив.
 */
void cleanupMemory(Record* records, Record** indexArray);
}  // namespace FileOperations

/**
 * @brief Пространство имен для функций отображения и ввода/вывода.
 */
namespace DisplayFunctions {
/**
 * @brief Инициализирует консоль, устанавливая кодировку CP866.
 */
void initializeConsole();

/**
 * @brief Конвертирует строку из UTF-8 в CP866 для корректного отображения в
 * консоли Windows.
 *
 * @param utf8_str Входная строка в кодировке UTF-8.
 * @return Строка в кодировке CP866.
 */
string convertToCP866(const string& utf8_str);

/**
 * @brief Отображает меню управления постраничным просмотром.
 */
void displayControlMenu();

/**
 * @brief Отображает заголовок таблицы данных.
 *
 * @param isSearchTable Флаг, указывающий, является ли таблица таблицей
 * результатов поиска.
 */
void displayTableHeader(bool isSearchTable = false);

/**
 * @brief Выводит одну запись в консоль.
 *
 * @param record Запись для отображения.
 * @param index Порядковый номер записи.
 * @param showBrackets Флаг для выделения записи скобками (используется при
 * поиске).
 */
void displayRecord(const Record& record, int index, bool showBrackets = false);

/**
 * @brief Отображает одну страницу данных из массива указателей.
 *
 * @param data Массив указателей на записи.
 * @param start Начальный индекс для отображения.
 * @param end Конечный индекс для отображения.
 * @param showNumbers Флаг для отображения порядковых номеров.
 */
void displayPage(Record** data, int start, int end, bool showNumbers = true);

/**
 * @brief Отображает данные из двусвязного списка (очереди) с постраничным
 * выводом.
 *
 * @param head Указатель на начало списка.
 */
void displayQueue(QueueNode* head);

/**
 * @brief Отображает статистику по частоте фамилий на основе данных из очереди.
 *
 * @param head Указатель на начало списка.
 */
void displaySurnameStatistics(QueueNode* head);

/**
 * @brief Отображает содержимое бинарного дерева поиска с постраничным выводом.
 *
 * @param root Указатель на корень дерева.
 */
void displayTree(TreeNode* root);

/**
 * @brief Получает ввод года для поиска от пользователя.
 *
 * @param yearBuffer Буфер, в который будет записан введенный год (2 символа +
 * '\0').
 */
void getYearInput(char* yearBuffer);

/**
 * @brief Очищает буфер ввода консоли.
 */
void clearInputBuffer();
}  // namespace DisplayFunctions

/**
 * @brief Пространство имен для алгоритмов сортировки.
 */
namespace SortingAlgorithms {
/**
 * @brief Компаратор для сравнения двух записей по составному ключу (дата
 * поселения + улица).
 *
 * @param a Первая запись.
 * @param b Вторая запись.
 * @return Результат сравнения: <0, 0, или >0.
 */
int compareByCompositeKey(const Record& a, const Record& b);

/**
 * @brief Компаратор для сравнения двух записей по году поселения.
 *
 * @param a Первая запись.
 * @param b Вторая запись.
 * @return Результат сравнения: <0, 0, или >0.
 */
int compareByYear(const Record& a, const Record& b);

/**
 * @brief Компаратор для сравнения двух указателей на записи по году поселения.
 *
 * @param a Указатель на первую запись.
 * @param b Указатель на вторую запись.
 * @return Результат сравнения: <0, 0, или >0.
 */
int compareByYearPtr(const Record* a, const Record* b);

/**
 * @brief Процедура "просеивания" для построения/восстановления кучи
 * на основе массива указателей (для сортировки по составному ключу).
 *
 * @param records Массив указателей на записи.
 * @param L Левая граница подотрезка.
 * @param R Правая граница подотрезка.
 */
void heapifyRecordPointers(Record** records, int L, int R);

/**
 * @brief Сортировка кучей (Heap Sort) для массива указателей на записи
 * по составному ключу.
 *
 * @param records Массив указателей на записи.
 * @param n Количество элементов.
 */
void heapSortRecordPointers(Record** records, int n);

/**
 * @brief Процедура "просеивания" для построения/восстановления кучи
 * на основе массива указателей (для сортировки по году).
 *
 * @param records Массив указателей на записи.
 * @param L Левая граница подотрезка.
 * @param R Правая граница подотрезка.
 */
void heapifyByYear(Record** records, int L, int R);

/**
 * @brief Сортировка кучей (Heap Sort) для массива указателей на записи
 * по году поселения.
 *
 * @param records Массив указателей на записи.
 * @param n Количество элементов.
 */
void heapSortByYear(Record** records, int n);
}  // namespace SortingAlgorithms

/**
 * @brief Пространство имен для функций поиска.
 */
namespace SearchFunctions {
/**
 * @brief Бинарный поиск по году поселения в отсортированном массиве указателей.
 *
 * @param sortedArray Массив указателей, отсортированный по году.
 * @param size Размер массива.
 * @param year Год для поиска (2 цифры).
 * @return Указатель на начало двусвязного списка с результатами поиска, или
 * NULL.
 */
QueueNode* binarySearchByYear(Record** sortedArray, int size, const char* year);

/**
 * @brief Выполняет поиск записей по году поселения и отображает результаты.
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив (используется для размера).
 */
void searchAndDisplayByYear(Record* records, Record** indexArray);

/**
 * @brief Рекурсивный обход дерева для поиска записей, чьи фамилии
 * начинаются с заданного префикса.
 *
 * @param root Корень текущего поддерева.
 * @param prefix Искомый префикс (3 символа).
 * @param resultHead Указатель на указатель на голову списка результатов.
 * @param resultTail Указатель на указатель на хвост списка результатов.
 * @param foundCount Указатель на счетчик найденных записей.
 */
void searchBySurnamePrefix(TreeNode* root, const char* prefix,
                           QueueNode** resultHead, QueueNode** resultTail,
                           int* foundCount);
}  // namespace SearchFunctions

/**
 * @brief Пространство имен для операций с бинарным деревом.
 */
namespace TreeOperations {
/**
 * @brief Добавляет запись в бинарное дерево поиска (ключ - ФИО).
 *
 * @param data Указатель на добавляемую запись.
 * @param root Ссылка на указатель на корень текущего поддерева.
 */
void addToTree(Record* data, TreeNode*& root);

/**
 * @brief Добавляет запись с заданным весом в бинарное дерево поиска.
 *
 * @param data Указатель на добавляемую запись.
 * @param weight Вес записи.
 * @param root Ссылка на указатель на корень текущего поддерева.
 */
void addToTreeWithWeight(Record* data, int weight, TreeNode*& root);

/**
 * @brief Рекурсивный обход дерева (in-order) с выводом данных в консоль.
 *
 * @param node Текущий узел.
 * @param count Указатель на счетчик выведенных элементов.
 */
void traverseTree(TreeNode* node, int* count);

/**
 * @brief Рекурсивно освобождает всю память, выделенную для дерева.
 *
 * @param root Корень дерева.
 */
void freeTree(TreeNode* root);

/**
 * @brief Строит бинарное дерево из массива взвешенных записей.
 *
 * @param weightedRecords Массив взвешенных записей.
 * @param count Количество записей.
 * @return Указатель на корень построенного дерева.
 */
TreeNode* buildWeightedTree(WeightedRecord* weightedRecords, int count);
}  // namespace TreeOperations

/**
 * @brief Пространство имен для операций с двусвязным списком/очередью.
 */
namespace QueueOperations {
/**
 * @brief Добавляет элемент в конец очереди (двусвязного списка).
 *
 * @param head Указатель на указатель на голову списка.
 * @param tail Указатель на указатель на хвост списка.
 * @param value Указатель на запись, которую нужно добавить.
 */
void enqueue(QueueNode** head, QueueNode** tail, Record* value);

/**
 * @brief Вычисляет длину очереди/списка.
 *
 * @param head Указатель на голову списка.
 * @return Количество элементов в списке.
 */
int queueLength(QueueNode* head);

/**
 * @brief Освобождает всю память, выделенную для списка/очереди.
 *
 * @param head Указатель на голову списка.
 */
void freeQueue(QueueNode* head);

/**
 * @brief Вычисляет частоту (вес) фамилий в списке и создает массив
 * WeightedRecord.
 *
 * @param head Указатель на голову списка.
 * @param count Ссылка на переменную, в которую будет записано общее количество
 * элементов.
 * @return Массив взвешенных записей.
 */
WeightedRecord* calculateSurnameWeights(QueueNode* head, int& count);
}  // namespace QueueOperations

/**
 * @brief Пространство имен для вспомогательных утилит.
 */
namespace Utility {
/**
 * @brief Извлекает фамилию (первое слово) из полного ФИО.
 *
 * @param fio Строка с полным ФИО.
 * @param surname Буфер для записи извлеченной фамилии.
 * @param maxLength Максимальная длина буфера.
 */
void extractSurname(const char* fio, char* surname, int maxLength);

/**
 * @brief Получает строку для отображения непечатного/служебного символа.
 * Используется в кодировании Хаффмана.
 *
 * @param ch Символ (байт).
 * @return Строка для отображения.
 */
const char* getSymbolDisplay(unsigned char ch);

/**
 * @brief Получает символ CP866 в виде строки.
 *
 * @param ch Символ (байт) в CP866.
 * @return Строка (UTF-8, конвертированная в CP866).
 */
string getCP866Symbol(unsigned char ch);

/**
 * @brief Получает форматированное отображение символа для таблицы Хаффмана.
 *
 * @param ch Символ (байт).
 * @return Строка для отображения.
 */
string getFormattedSymbol(unsigned char ch);

/**
 * @brief Получает строку для отображения символа в таблице Хаффмана.
 *
 * @param ch Символ (байт).
 * @return Строка для отображения.
 */
string getSymbolForHuffmanTable(unsigned char ch);
}  // namespace Utility

/**
 * @brief Пространство имен для функций кодирования Хаффмана.
 */
namespace HuffmanCoding {
/**
 * @brief Анализирует файл, строит код Хаффмана и выводит статистику.
 *
 * @param filename Имя файла для анализа и кодирования.
 */
void analyzeAndBuildHuffmanFromFile(const char* filename);

/**
 * @brief Вычисляет энтропию источника.
 *
 * @param probabilities Массив вероятностей символов.
 * @param n Количество символов.
 * @return Значение энтропии в бит/символ.
 */
double calculateEntropy(const double probabilities[], int n);

/**
 * @brief Проверяет выполнение неравенства Крафта.
 *
 * @param codeLengths Вектор длин кодов.
 * @return true, если неравенство выполняется, false в противном случае.
 */
bool checkKraftInequality(const vector<int>& codeLengths);

/**
 * @brief Вычисляет среднюю длину кодового слова.
 *
 * @param codes Вектор кодовых слов.
 * @param probabilities Вектор вероятностей символов.
 * @return Средняя длина в бит/символ.
 */
double calculateAverageLength(const vector<string>& codes,
                              const vector<double>& probabilities);

/**
 * @brief Конвертирует массив бит (0/1) в строку.
 *
 * @param code Массив бит.
 * @param length Длина массива.
 * @return Строка, представляющая кодовое слово.
 */
string codeToString(const int code[], int length);

/**
 * @brief Кодирует входной файл в выходной, используя коды Хаффмана.
 *
 * @param inputFilename Имя входного файла.
 * @param outputFilename Имя выходного файла.
 * @param symbols Вектор символов.
 * @param codes Вектор кодовых слов.
 * @param n Количество символов.
 * @return true в случае успеха, false в случае ошибки.
 */
bool encodeFile(const char* inputFilename, const char* outputFilename,
                const vector<unsigned char>& symbols,
                const vector<string>& codes, int n);

/**
 * @brief Декодирует входной файл в выходной, используя коды Хаффмана.
 *
 * @param inputFilename Имя закодированного файла.
 * @param outputFilename Имя выходного (декодированного) файла.
 * @param symbols Вектор символов.
 * @param codes Вектор кодовых слов.
 * @param n Количество символов.
 * @return true в случае успеха, false в случае ошибки.
 */
bool decodeFile(const char* inputFilename, const char* outputFilename,
                const vector<unsigned char>& symbols,
                const vector<string>& codes, int n);

/**
 * @brief Основная функция для построения кодов Хаффмана на основе заданных
 * вероятностей.
 *
 * @param symbols Вектор символов.
 * @param probabilities Вектор вероятностей.
 * @param codes Ссылка на вектор для хранения полученных кодов.
 * @param lengths Ссылка на вектор для хранения длин кодов.
 */
void buildHuffmanCodes(const vector<unsigned char>& symbols,
                       const vector<double>& probabilities,
                       vector<string>& codes, vector<int>& lengths);

/**
 * @brief Вспомогательная функция для алгоритма Хаффмана: "подъем" вероятности.
 */
int Up(int n, double q, double P[]);

/**
 * @brief Вспомогательная функция для алгоритма Хаффмана: "опускание" кода.
 */
void Down(int n, int j, int C[][MAX_CODE_LEN], int L[]);

/**
 * @brief Реализация алгоритма Хаффмана для построения оптимального префиксного
 * кода.
 *
 * @param n Количество символов.
 * @param P Массив вероятностей.
 * @param C Матрица для хранения кодовых слов.
 * @param L Массив для хранения длин кодовых слов.
 */
void Huffman(int n, double P[], int C[][MAX_CODE_LEN], int L[]);
}  // namespace HuffmanCoding

/**
 * @brief Пространство имен для функций главного меню программы.
 */
namespace MainMenu {
/**
 * @brief Главная функция меню, управляющая логикой программы.
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив.
 */
void mainMenu(Record* records, Record** indexArray);

/**
 * @brief Отображает отсортированную таблицу данных с постраничным выводом.
 *
 * @param indexArray Отсортированный массив указателей.
 */
void showSortedTable(Record** indexArray);

/**
 * @brief Отображает неотсортированную таблицу данных с постраничным выводом.
 *
 * @param records Массив исходных записей.
 */
void showUnsortedTable(Record* records);

/**
 * @brief Ищет и отображает заданную запись в неотсортированной таблице.
 *
 * @param records Массив исходных записей.
 */
void searchRecordInUnsortedTable(Record* records);

/**
 * @brief Ищет и отображает заданную запись в отсортированной таблице.
 *
 * @param indexArray Отсортированный массив указателей.
 */
void searchRecordInSortedTable(Record** indexArray);

/**
 * @brief Обрабатывает операции, связанные с деревом (поиск по году, построение
 * взвешенного дерева, поиск по префиксу).
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив.
 */
void handleTreeOperations(Record* records, Record** indexArray);
}  // namespace MainMenu

/**
 * @brief Пространство имен для унифицированного вывода в консоль.
 * Автоматически конвертирует UTF-8 в CP866.
 */
namespace ConsoleOutput {
/**
 * @brief Шаблонная функция для форматированного вывода с автоматической
 * конвертацией.
 *
 * @tparam Args Типы аргументов форматирования.
 * @param format Строка формата printf-стиля (UTF-8).
 * @param args Аргументы форматирования.
 */
template <typename... Args>
void print(const string& format, Args... args) {
  char buffer[1024];

  snprintf(buffer, sizeof(buffer), format.c_str(), args...);

  cout << DisplayFunctions::convertToCP866(buffer);
}

/**
 * @brief Выводит строку с символом новой строки в конце.
 *
 * @param text Строка для вывода (UTF-8).
 */
void println(const string& text) {
  cout << DisplayFunctions::convertToCP866(text) << endl;
}

/**
 * @brief Выводит строку без символа новой строки.
 *
 * @param text Строка для вывода (UTF-8).
 */
void print(const string& text) {
  cout << DisplayFunctions::convertToCP866(text);
}

/**
 * @brief Выводит строку с символом новой строки в конце (синоним println).
 *
 * @param text Строка для вывода (UTF-8).
 */
void printLine(const string& text) {
  cout << DisplayFunctions::convertToCP866(text) << endl;
}

/**
 * @brief Шаблонная функция для форматированного вывода с символом новой строки.
 *
 * @tparam Args Типы аргументов форматирования.
 * @param format Строка формата printf-стиля (UTF-8).
 * @param args Аргументы форматирования.
 */
template <typename... Args>
void printLine(const string& format, Args... args) {
  print(format, args...);
  cout << endl;
}
}  // namespace ConsoleOutput

/**
 * @brief Реализация функции загрузки данных из файла.
 *
 * Эта функция открывает бинарный файл, считывает из него записи в динамический
 * массив `records`, а затем создает массив указателей `indexArray`, который
 * будет использоваться для сортировки и поиска.
 *
 * @param filename Имя файла для загрузки.
 * @param records Указатель на массив всех записей.
 * @param indexArray Указатель на массив указателей на записи (индексный
 * массив).
 * @param count Ссылка на переменную, в которую будет записано фактическое
 * количество загруженных записей.
 * @return true, если данные успешно загружены, false в противном случае.
 */
bool FileOperations::loadDataFromFile(const char* filename, Record*& records,
                                      Record**& indexArray, int& count) {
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

/**
 * @brief Реализация функции очистки памяти.
 *
 * Освобождает динамически выделенную память для массива записей и индексного
 * массива. Важно вызывать эту функцию перед завершением программы.
 *
 * @param records Указатель на массив записей.
 * @param indexArray Указатель на индексный массив.
 */
void FileOperations::cleanupMemory(Record* records, Record** indexArray) {
  if (records) delete[] records;

  if (indexArray) delete[] indexArray;
}

/**
 * @brief Инициализация консоли.
 *
 * Устанавливает кодировку консоли в CP866 (DOS-совместимая),
 * что необходимо для корректного отображения кириллицы в консоли Windows
 * для данного проекта.
 */
void DisplayFunctions::initializeConsole() {
  SetConsoleOutputCP(866);
  SetConsoleCP(866);
  system("chcp 866 > nul");
}

/**
 * @brief Конвертация строки из UTF-8 в CP866.
 *
 * Использует WinAPI-функции MultiByteToWideChar и WideCharToMultiByte
 * для корректной обработки кодировок. Это позволяет использовать
 * UTF-8 в исходном коде для русских строк, но выводить их в консоль
 * в требуемой кодировке CP866.
 *
 * @param utf8_str Входная строка в кодировке UTF-8.
 * @return Строка в кодировке CP866.
 */
string DisplayFunctions::convertToCP866(const string& utf8_str) {
  int wide_len =
      MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, nullptr, 0);
  wstring wide_str(wide_len, 0);
  MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wide_str[0], wide_len);

  int cp866_len = WideCharToMultiByte(866, 0, wide_str.c_str(), -1, nullptr, 0,
                                      nullptr, nullptr);
  string cp866_str(cp866_len, 0);
  WideCharToMultiByte(866, 0, wide_str.c_str(), -1, &cp866_str[0], cp866_len,
                      nullptr, nullptr);

  return cp866_str;
}

/**
 * @brief Отображение меню управления постраничным просмотром.
 *
 * Выводит на экран команды для навигации: вперед, назад, выход в меню.
 */
void DisplayFunctions::displayControlMenu() {
  string menu_text =
      "y - Вперед\n"
      "n - Назад\n"
      "q - к Меню\n";

  ConsoleOutput::print(menu_text);
}

/**
 * @brief Отображение заголовка таблицы.
 *
 * Определяет формат заголовка и разделительной линии в зависимости от
 * того, отображается ли полная таблица или результаты поиска.
 *
 * @param isSearchTable Флаг для выбора формата заголовка.
 */
void DisplayFunctions::displayTableHeader(bool isSearchTable) {
  string header, separator;

  if (isSearchTable) {
    header =
        "    # |           ФИО                   |         Улица           "
        " |     Дом| Квартира|Дата поселения|";
    separator =
        "------|---------------------------------|-------------------------"
        "-|--------|---------|--------------|";
  } else {
    header =
        "   # |           ФИО                   |         Улица            "
        "|     Дом| Квартира|Дата поселения|";
    separator =
        "-----|---------------------------------|--------------------------"
        "|--------|---------|--------------|";
  }

  ConsoleOutput::println(header);
  ConsoleOutput::println(separator);
}

/**
 * @brief Вывод одной записи с форматированием.
 *
 * Использует `std::setw` и `std::left`/`std::right` для выравнивания полей,
 * что обеспечивает аккуратный табличный вывод.
 *
 * @param record Запись для отображения.
 * @param index Порядковый номер.
 * @param showBrackets Выделение скобками.
 */
void DisplayFunctions::displayRecord(const Record& record, int index,
                                     bool showBrackets) {
  cout << right;
  if (showBrackets) {
    cout << "[ " << setw(4) << index << "| ";
  } else {
    cout << setw(6) << index << "| ";
  }

  cout << left << setw(30) << record.fio << " | " << left << setw(24)
       << record.street << " | " << right << setw(6) << record.house << " | "
       << right << setw(7) << record.apartment << " | " << right << setw(12)
       << record.date_settlement;

  if (showBrackets) {
    cout << " | ]" << endl;
  } else {
    cout << " |" << endl;
  }
}

/**
 * @brief Отображение страницы данных из массива указателей.
 *
 * Функция используется для вывода страниц из отсортированного массива
 * указателей.
 *
 * @param data Массив указателей на записи.
 * @param start Начальный индекс (включительно).
 * @param end Конечный индекс (не включительно).
 * @param showNumbers Флаг для отображения порядковых номеров.
 */
void DisplayFunctions::displayPage(Record** data, int start, int end,
                                   bool showNumbers) {
  for (int j = start; j < end && j < RECORD_COUNT; j++) {
    if (showNumbers) {
      cout << right << setw(4) << j + 1 << " | " << left << setw(30)
           << data[j]->fio << " | " << left << setw(24) << data[j]->street
           << " | " << right << setw(6) << data[j]->house << " | " << right
           << setw(7) << data[j]->apartment << " | " << right << setw(12)
           << data[j]->date_settlement << " |" << endl;
    } else {
      displayRecord(*data[j], j + 1);
    }
  }
}

/**
 * @brief Отображение содержимого двусвязного списка (очереди) с постраничным
 * выводом.
 *
 * Используется для вывода результатов поиска. Поддерживает навигацию
 * "Вперед" и "Назад".
 *
 * @param head Указатель на голову списка.
 */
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
      if (temp->data && strlen(temp->data->fio) > 0 &&
          strlen(temp->data->date_settlement) > 0) {
        cout << right << setw(4) << beg + j + 1 << " | " << left << setw(30)
             << temp->data->fio << " | " << left << setw(24)
             << temp->data->street << " | " << right << setw(6)
             << temp->data->house << " | " << right << setw(7)
             << temp->data->apartment << " | " << right << setw(12)
             << temp->data->date_settlement << " |" << endl;
        items_printed++;
      }
      temp = temp->next;
    }

    if (items_printed == 0 && total_items > 0 && beg == 0) {
      ConsoleOutput::println("Нет корректных данных для отображения!");
      flag_for_cycle = 0;
      getch();
      break;
    } else if (items_printed == 0 && total_items > 0) {
      ConsoleOutput::println("Конец списка!");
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
          for (int i = 0; i < PAGE_SIZE && current_page_start->prev != NULL;
               i++) {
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

/**
 * @brief Отображает статистику по частоте фамилий.
 *
 * Анализирует список, подсчитывает частоту фамилий, сортирует их и
 * выводит Топ-10, а также общую статистику. Используется в операциях с деревом.
 *
 * @param head Указатель на голову списка.
 */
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

  vector<pair<string, int>> sortedStats(surnameStats.begin(),
                                        surnameStats.end());

  sort(sortedStats.begin(), sortedStats.end(),
       [](const auto& a, const auto& b) { return a.second > b.second; });

  ConsoleOutput::println("Топ-10 самых частых фамилий:");
  ConsoleOutput::println("Фамилия            | Количество | Вес");
  for (int i = 0; i < min(10, (int)sortedStats.size()); i++) {
    cout << left << setw(18) << sortedStats[i].first << " | " << right
         << setw(10) << sortedStats[i].second << " | " << setw(3)
         << sortedStats[i].second << endl;
  }

  ConsoleOutput::println("\nОбщая статистика:");
  ConsoleOutput::printLine("Всего записей: %d",
                           QueueOperations::queueLength(head));
  ConsoleOutput::printLine("Уникальных фамилий: %d", sortedStats.size());
}

/**
 * @brief Отображение содержимого бинарного дерева поиска с постраничным
 * выводом.
 *
 * Использует нерекурсивный in-order обход с помощью явного стека, что
 * позволяет реализовать постраничный вывод. Сохраняет состояние между
 * вызовами через статическую структуру TreeIterator.
 *
 * @param root Указатель на корень дерева.
 */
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
    string header = "Дерево - Страница (записи " +
                    to_string(iter.items_printed + 1) + "+):";
    ConsoleOutput::println(header);

    cout << endl;
    displayTableHeader();

    int items_on_page = 0;

    while (items_on_page < PAGE_SIZE) {
      if (iter.stack_size == 0) break;

      TreeNode* current = iter.stack[--iter.stack_size];

      cout << right << setw(4) << iter.items_printed + 1 << " | " << left
           << setw(30) << current->data->fio << " | " << left << setw(24)
           << current->data->street << " | " << right << setw(6)
           << current->data->house << " | " << right << setw(7)
           << current->data->apartment << " | " << right << setw(12)
           << current->data->date_settlement << " |" << endl;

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

      case 'q':
        flag_for_cycle = 0;
        first_call = true;
        break;
    }
  }
}

/**
 * @brief Очистка буфера ввода.
 *
 * Необходима после использования `cin >> variable` для чтения символа новой
 * строки и других символов, оставшихся в буфере, перед использованием
 * `getline` или `getch`.
 */
void DisplayFunctions::clearInputBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Получение ввода года для поиска.
 *
 * Запрашивает у пользователя две последние цифры года и обрабатывает
 * некорректный или короткий ввод.
 *
 * @param yearBuffer Буфер для хранения двух цифр года + '\0'.
 */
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

/**
 * @brief Компаратор для сортировки по составному ключу (дата поселения +
 * улица).
 *
 * Сначала сравнивается дата поселения, затем, при равенстве, улица.
 *
 * @param a Первая запись.
 * @param b Вторая запись.
 * @return Результат сравнения.
 */
int SortingAlgorithms::compareByCompositeKey(const Record& a, const Record& b) {
  int settlementCompare = strcmp(a.date_settlement, b.date_settlement);

  if (settlementCompare != 0) return settlementCompare;

  return strcmp(a.street, b.street);
}

/**
 * @brief Компаратор для сортировки по году (две последние цифры даты).
 *
 * @param a Первая запись.
 * @param b Вторая запись.
 * @return Результат сравнения.
 */
int SortingAlgorithms::compareByYear(const Record& a, const Record& b) {
  return strncmp(a.date_settlement + 6, b.date_settlement + 6, 2);
}

/**
 * @brief Компаратор для сортировки по году (для указателей).
 *
 * @param a Указатель на первую запись.
 * @param b Указатель на вторую запись.
 * @return Результат сравнения.
 */
int SortingAlgorithms::compareByYearPtr(const Record* a, const Record* b) {
  return strncmp(a->date_settlement + 6, b->date_settlement + 6, 2);
}

/**
 * @brief Процедура "просеивания" для Heap Sort (для составного ключа).
 *
 * @param records Массив указателей.
 * @param L Левая граница.
 * @param R Правая граница.
 */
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

/**
 * @brief Сортировка кучей (Heap Sort) для массива указателей
 * по составному ключу.
 *
 * @param records Массив указателей.
 * @param n Размер массива.
 */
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

/**
 * @brief Процедура "просеивания" для Heap Sort (для года).
 *
 * @param records Массив указателей.
 * @param L Левая граница.
 * @param R Правая граница.
 */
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

/**
 * @brief Сортировка кучей (Heap Sort) для массива указателей
 * по году поселения.
 *
 * @param records Массив указателей.
 * @param n Размер массива.
 */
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

/**
 * @brief Бинарный поиск по году поселения.
 *
 * Находит первую запись с искомым годом, а затем линейно просматривает
 * все соседние записи с тем же годом, добавляя их в двусвязный список.
 *
 * @param sortedArray Отсортированный по году массив указателей.
 * @param size Размер массива.
 * @param year Искомый год (2 цифры).
 * @return Указатель на голову списка результатов.
 */
QueueNode* SearchFunctions::binarySearchByYear(Record** sortedArray, int size,
                                               const char* year) {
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
    while (pos < size &&
           strncmp(sortedArray[pos]->date_settlement + 6, year, 2) == 0) {
      QueueOperations::enqueue(&result_head, &result_tail, sortedArray[pos]);
      pos++;
    }
  }

  return result_head;
}

/**
 * @brief Функция для поиска и отображения записей по году.
 *
 * Выполняет сортировку по году, затем бинарный поиск. Результаты поиска
 * дополнительно сортируются по составному ключу (дата + улица) и выводятся
 * постранично.
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив (используется для размера).
 */
void SearchFunctions::searchAndDisplayByYear(Record* records,
                                             Record** indexArray) {
  system("cls");

  Record** sortedByYear = new Record*[RECORD_COUNT];
  for (int i = 0; i < RECORD_COUNT; i++) {
    sortedByYear[i] = &records[i];
  }

  SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);

  char searchYear[3];
  DisplayFunctions::getYearInput(searchYear);

  QueueNode* searchResults =
      binarySearchByYear(sortedByYear, RECORD_COUNT, searchYear);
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

/**
 * @brief Рекурсивный поиск в дереве по префиксу фамилии.
 *
 * Выполняет in-order обход дерева. Для каждого узла извлекает фамилию
 * и проверяет, совпадает ли она с искомым префиксом (3 символа).
 *
 * @param root Корень текущего поддерева.
 * @param prefix Искомый префикс (3 символа).
 * @param resultHead Указатель на указатель на голову списка результатов.
 * @param resultTail Указатель на указатель на хвост списка результатов.
 * @param foundCount Указатель на счетчик найденных записей.
 */
void SearchFunctions::searchBySurnamePrefix(TreeNode* root, const char* prefix,
                                            QueueNode** resultHead,
                                            QueueNode** resultTail,
                                            int* foundCount) {
  if (root == NULL) return;

  searchBySurnamePrefix(root->left, prefix, resultHead, resultTail, foundCount);

  char surname[MAX_SUFFIX_LENGTH];
  Utility::extractSurname(root->data->fio, surname, MAX_SUFFIX_LENGTH);

  if (strncmp(surname, prefix, 3) == 0) {
    QueueOperations::enqueue(resultHead, resultTail, root->data);
    (*foundCount)++;
  }

  searchBySurnamePrefix(root->right, prefix, resultHead, resultTail,
                        foundCount);
}

/**
 * @brief Рекурсивное добавление записи в бинарное дерево поиска (ключ - ФИО).
 *
 * @param data Указатель на добавляемую запись.
 * @param root Ссылка на указатель на корень текущего поддерева.
 */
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

/**
 * @brief Рекурсивное добавление записи с весом в бинарное дерево поиска.
 *
 * Используется для построения взвешенного дерева на основе частоты фамилий.
 *
 * @param data Указатель на добавляемую запись.
 * @param weight Вес записи (частота).
 * @param root Ссылка на указатель на корень текущего поддерева.
 */
void TreeOperations::addToTreeWithWeight(Record* data, int weight,
                                         TreeNode*& root) {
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

/**
 * @brief Рекурсивный in-order обход дерева с выводом в консоль (без
 * постраничного вывода).
 *
 * @param node Текущий узел.
 * @param count Указатель на счетчик выведенных элементов.
 */
void TreeOperations::traverseTree(TreeNode* node, int* count) {
  if (node != NULL) {
    traverseTree(node->left, count);

    cout << right << setw(4) << (*count) + 1 << " | " << left << setw(30)
         << node->data->fio << " | " << left << setw(24) << node->data->street
         << " | " << right << setw(6) << node->data->house << " | " << right
         << setw(7) << node->data->apartment << " | " << right << setw(12)
         << node->data->date_settlement << " |" << endl;
    (*count)++;

    traverseTree(node->right, count);
  }
}

/**
 * @brief Рекурсивное освобождение памяти дерева (Post-order обход).
 *
 * @param root Корень дерева.
 */
void TreeOperations::freeTree(TreeNode* root) {
  if (root != NULL) {
    freeTree(root->left);
    freeTree(root->right);
    delete root;
  }
}

/**
 * @brief Построение бинарного дерева из массива взвешенных записей.
 *
 * Итеративно вызывает `addToTreeWithWeight`.
 *
 * @param weightedRecords Массив взвешенных записей.
 * @param count Количество записей.
 * @return Указатель на корень построенного дерева.
 */
TreeNode* TreeOperations::buildWeightedTree(WeightedRecord* weightedRecords,
                                            int count) {
  if (count == 0) return NULL;

  TreeNode* root = NULL;
  for (int i = 0; i < count; i++) {
    addToTreeWithWeight(weightedRecords[i].data, weightedRecords[i].weight,
                        root);
  }

  return root;
}

/**
 * @brief Добавление элемента в конец двусвязного списка.
 *
 * @param head Указатель на указатель на голову.
 * @param tail Указатель на указатель на хвост.
 * @param value Указатель на запись.
 */
void QueueOperations::enqueue(QueueNode** head, QueueNode** tail,
                              Record* value) {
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

/**
 * @brief Вычисление длины списка.
 *
 * @param head Указатель на голову списка.
 * @return Длина списка.
 */
int QueueOperations::queueLength(QueueNode* head) {
  int count = 0;
  while (head != NULL) {
    count++;
    head = head->next;
  }
  return count;
}

/**
 * @brief Освобождение памяти списка.
 *
 * @param head Указатель на голову списка.
 */
void QueueOperations::freeQueue(QueueNode* head) {
  QueueNode* current = head;
  while (current != NULL) {
    QueueNode* next = current->next;
    delete current;
    current = next;
  }
}

/**
 * @brief Вычисление частоты фамилий и создание массива WeightedRecord.
 *
 * @param head Указатель на голову списка.
 * @param count Ссылка на переменную для возврата общего количества элементов.
 * @return Динамический массив взвешенных записей.
 */
WeightedRecord* QueueOperations::calculateSurnameWeights(QueueNode* head,
                                                         int& count) {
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

/**
 * @brief Извлечение фамилии (первого слова) из ФИО.
 *
 * Идет по строке до первого пробела или конца строки.
 *
 * @param fio Полное ФИО.
 * @param surname Буфер для фамилии.
 * @param maxLength Максимальная длина буфера.
 */
void Utility::extractSurname(const char* fio, char* surname, int maxLength) {
  int i = 0;
  while (fio[i] != ' ' && fio[i] != '\0' && i < maxLength - 1) {
    surname[i] = fio[i];
    i++;
  }
  surname[i] = '\0';
}

/**
 * @brief Получение строки для отображения символа.
 *
 * Используется в таблице кодирования Хаффмана для корректного отображения
 * управляющих и расширенных символов.
 *
 * @param ch Символ (байт).
 * @return Статическая строка.
 */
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
  }

  else if (ch <= 0x1F) {
    sprintf(buffer, "[0x%02X]", ch);
    return buffer;
  }

  else if (ch >= 128 && ch <= 255) {
    static const char* cp866_table[256] = {0};
    static bool table_initialized = false;

    if (!table_initialized) {
      for (int i = 32; i <= 126; i++) {
        cp866_table[i] = "";
      }

      const char* cp866_chars[] = {/* 0x80-0x8F */ "А",
                                   "Б",
                                   "В",
                                   "Г",
                                   "Д",
                                   "Е",
                                   "Ж",
                                   "З",
                                   "И",
                                   "Й",
                                   "К",
                                   "Л",
                                   "М",
                                   "Н",
                                   "О",
                                   "П",
                                   /* 0x90-0x9F */ "Р",
                                   "С",
                                   "Т",
                                   "У",
                                   "Ф",
                                   "Х",
                                   "Ц",
                                   "Ч",
                                   "Ш",
                                   "Щ",
                                   "Ъ",
                                   "Ы",
                                   "Ь",
                                   "Э",
                                   "Ю",
                                   "Я",
                                   /* 0xA0-0xAF */ "░",
                                   "▒",
                                   "▓",
                                   "│",
                                   "┤",
                                   "╡",
                                   "╢",
                                   "╖",
                                   "╕",
                                   "╣",
                                   "║",
                                   "╗",
                                   "╝",
                                   "╜",
                                   "╛",
                                   "┐",
                                   /* 0xB0-0xBF */ "└",
                                   "┴",
                                   "┬",
                                   "├",
                                   "─",
                                   "┼",
                                   "╞",
                                   "╟",
                                   "╚",
                                   "╔",
                                   "╩",
                                   "╦",
                                   "╠",
                                   "═",
                                   "╬",
                                   "╧",
                                   /* 0xC0-0xCF */ "╨",
                                   "╤",
                                   "╥",
                                   "╙",
                                   "╘",
                                   "╒",
                                   "╓",
                                   "╫",
                                   "╪",
                                   "┘",
                                   "┌",
                                   "█",
                                   "▄",
                                   "▌",
                                   "▐",
                                   "▀",
                                   /* 0xD0-0xDF */ "р",
                                   "с",
                                   "т",
                                   "у",
                                   "ф",
                                   "х",
                                   "ц",
                                   "ч",
                                   "ш",
                                   "щ",
                                   "ъ",
                                   "ы",
                                   "ь",
                                   "э",
                                   "ю",
                                   "я",
                                   /* 0xE0-0xEF */ "Ё",
                                   "ё",
                                   "Є",
                                   "є",
                                   "Ї",
                                   "ї",
                                   "Ў",
                                   "ў",
                                   "°",
                                   "∙",
                                   "·",
                                   "√",
                                   "№",
                                   "¤",
                                   "■",
                                   " ",
                                   /* 0xF0-0xFF */ "≡",
                                   "±",
                                   "≥",
                                   "≤",
                                   "⌠",
                                   "⌡",
                                   "÷",
                                   "≈",
                                   "°",
                                   "∙",
                                   "·",
                                   "√",
                                   "№",
                                   "¤",
                                   "■",
                                   " "};

      for (int i = 0; i < 128; i++) {
        cp866_table[128 + i] = cp866_chars[i];
      }

      table_initialized = true;
    }

    if (cp866_table[ch]) {
      return cp866_table[ch];
    }

    sprintf(buffer, "[0x%02X]", ch);
    return buffer;
  }

  sprintf(buffer, "[0x%02X]", ch);
  return buffer;
}

/**
 * @brief Получает CP866 символ в виде строки, конвертированной для вывода.
 *
 * @param ch Символ (байт).
 * @return Сконвертированная строка (CP866 -> UTF-8 -> CP866).
 */
string Utility::getCP866Symbol(unsigned char ch) {
  char buffer[2] = {(char)ch, '\0'};

  return DisplayFunctions::convertToCP866(buffer);
}

/**
 * @brief Получает форматированное отображение символа для таблицы Хаффмана.
 *
 * @param ch Символ (байт).
 * @return Форматированная строка.
 */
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
  } else if (ch == 0) {
    return "[NULL]";
  } else if (ch >= 32 && ch <= 126) {
    buffer[0] = (char)ch;
    buffer[1] = '\0';
    return string(buffer);
  } else {
    sprintf(buffer, "0x%02X", ch);
    return string(buffer);
  }
}

/**
 * @brief Получает строку для отображения символа в таблице Хаффмана.
 *
 * @param ch Символ (байт).
 * @return Строка для отображения.
 */
string Utility::getSymbolForHuffmanTable(unsigned char ch) {
  static char buffer[32];

  if (ch == ' ') {
    return "\" \"";
  } else if (ch == '\n') {
    return "\\n";
  } else if (ch == '\t') {
    return "\\t";
  } else if (ch == '\r') {
    return "\\r";
  } else if (ch == 0) {
    return "[NULL]";
  } else if (ch >= 32 && ch <= 126) {
    buffer[0] = (char)ch;
    buffer[1] = '\0';
    return string(buffer);
  } else {
    static const char* cp866_symbols[] = {
        /* ... (пропущенный код инициализации) ... */ "р",
        "с",
        "т",
        "у",
        "ф",
        "х",
        "ц",
        "ч",
        "ш",
        "щ",
        "ъ",
        "ы",
        "ь",
        "э",
        "ю",
        "я",
        "Ё",
        "ё",
        "Є",
        "є",
        "Ї",
        "ї",
        "Ў",
        "ў",
        "°",
        "∙",
        "·",
        "√",
        "№",
        "¤",
        "■",
        " "};

    if (ch >= 0x80 && ch <= 0xFF) {
      return string(Utility::getSymbolDisplay(ch));
    } else {
      sprintf(buffer, "0x%02X", ch);
      return string(buffer);
    }
  }
}

/**
 * @brief Вычисляет энтропию источника.
 *
 * @param probabilities Массив вероятностей символов.
 * @param n Количество символов.
 * @return Значение энтропии.
 */
double HuffmanCoding::calculateEntropy(const double probabilities[], int n) {
  double entropy = 0.0;
  for (int i = 0; i < n; i++) {
    if (probabilities[i] > 0) {
      entropy += probabilities[i] * log2(probabilities[i]);
    }
  }
  return -entropy;
}

/**
 * @brief Проверяет выполнение неравенства Крафта.
 *
 * @param codeLengths Вектор длин кодов.
 * @return true, если неравенство выполняется.
 */
bool HuffmanCoding::checkKraftInequality(const vector<int>& codeLengths) {
  double kraftSum = 0.0;
  for (int length : codeLengths) {
    kraftSum += pow(2.0, -double(length));
  }

  return kraftSum <= 1.0 + 1e-9;
}

/**
 * @brief Вычисляет среднюю длину кодового слова.
 *
 * @param codes Вектор кодовых слов.
 * @param probabilities Вектор вероятностей.
 * @return Средняя длина.
 */
double HuffmanCoding::calculateAverageLength(
    const vector<string>& codes, const vector<double>& probabilities) {
  double avgLength = 0.0;
  for (size_t i = 0; i < codes.size(); i++) {
    avgLength += codes[i].length() * probabilities[i];
  }
  return avgLength;
}

/**
 * @brief Конвертирует массив бит (0/1) в строку.
 *
 * @param code Массив бит.
 * @param length Длина массива.
 * @return Строка, представляющая кодовое слово.
 */
string HuffmanCoding::codeToString(const int code[], int length) {
  string result = "";
  for (int i = 0; i < length; i++) {
    result += (code[i] == 0) ? '0' : '1';
  }
  return result;
}

/**
 * @brief Вспомогательная функция для алгоритма Хаффмана: "подъем" вероятности.
 *
 * Перемещает вероятности P[0...n-2] вправо на одну позицию, чтобы освободить
 * место для новой вероятности q, сохраняя массив отсортированным.
 */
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

/**
 * @brief Вспомогательная функция для алгоритма Хаффмана: "опускание" кода.
 *
 * Копирует код с позиции j на две последние позиции n-2 и n-1,
 * добавляя к ним '0' и '1' соответственно.
 */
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

/**
 * @brief Реализация алгоритма Хаффмана (динамическое программирование).
 *
 * @param n Количество символов.
 * @param P Массив вероятностей.
 * @param C Матрица для хранения кодовых слов.
 * @param L Массив для хранения длин кодовых слов.
 */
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

  for (int i = 1; i < n - j; i++) {
    P[j] = P[j + 1];
    j++;
  }
}

/**
 * @brief Построение кодов Хаффмана.
 *
 * Сортирует входные вероятности и вызывает основной алгоритм `Huffman`.
 *
 * @param symbols Вектор символов.
 * @param probabilities Вектор вероятностей.
 * @param codes Ссылка на вектор для хранения кодов.
 * @param lengths Ссылка на вектор для хранения длин.
 */
void HuffmanCoding::buildHuffmanCodes(const vector<unsigned char>& symbols,
                                      const vector<double>& probabilities,
                                      vector<string>& codes,
                                      vector<int>& lengths) {
  int n = symbols.size();
  if (n == 0) return;

  vector<double> P = probabilities;
  vector<pair<double, int>> sortedPairs;
  for (int i = 0; i < n; i++) {
    sortedPairs.push_back({P[i], i});
  }

  sort(sortedPairs.begin(), sortedPairs.end(),
       [](const pair<double, int>& a, const pair<double, int>& b) {
         return a.first > b.first;
       });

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

/**
 * @brief Кодирует входной файл в выходной, используя коды Хаффмана.
 *
 * @param inputFilename Имя входного файла.
 * @param outputFilename Имя выходного файла.
 * @param symbols Вектор символов.
 * @param codes Вектор кодовых слов.
 * @param n Количество символов.
 * @return true в случае успеха.
 */
bool HuffmanCoding::encodeFile(const char* inputFilename,
                               const char* outputFilename,
                               const vector<unsigned char>& symbols,
                               const vector<string>& codes, int n) {
  FILE* inputFile = fopen(inputFilename, "rb");
  FILE* outputFile = fopen(outputFilename, "wb");

  if (!inputFile || !outputFile) {
    if (inputFile) fclose(inputFile);
    if (outputFile) fclose(outputFile);
    ConsoleOutput::printLine(" ✗ Не удалось открыть файлы!");
    return false;
  }

  unordered_map<unsigned char, string> codeMap;
  for (int i = 0; i < n; i++) {
    codeMap[symbols[i]] = codes[i];
  }

  int c;
  string bitBuffer = "";
  int totalSymbols = 0;

  int paddingPlaceholder = 0;
  fwrite(&paddingPlaceholder, sizeof(char), 1, outputFile);

  while ((c = fgetc(inputFile)) != EOF) {
    unsigned char ch = (unsigned char)c;
    totalSymbols++;

    if (codeMap.count(ch)) {
      bitBuffer += codeMap[ch];
    }

    while (bitBuffer.length() >= 8) {
      string byteString = bitBuffer.substr(0, 8);
      unsigned char outputByte = 0;

      for (int i = 0; i < 8; i++) {
        outputByte = (outputByte << 1) | (byteString[i] - '0');
      }

      fputc(outputByte, outputFile);
      bitBuffer = bitBuffer.substr(8);
    }
  }

  int paddingBits = 0;
  if (bitBuffer.length() > 0) {
    paddingBits = 8 - bitBuffer.length();
    for (int i = 0; i < paddingBits; i++) {
      bitBuffer += '0';
    }

    unsigned char outputByte = 0;
    for (int i = 0; i < 8; i++) {
      outputByte = (outputByte << 1) | (bitBuffer[i] - '0');
    }
    fputc(outputByte, outputFile);

    fseek(outputFile, 0, SEEK_SET);
    fputc((unsigned char)paddingBits, outputFile);
  } else {
  }

  fclose(inputFile);
  fclose(outputFile);

  ConsoleOutput::printLine(" Закодировано символов: %d", totalSymbols);

  return true;
}

/**
 * @brief Декодирует входной файл в выходной, используя коды Хаффмана.
 *
 * @param inputFilename Имя закодированного файла.
 * @param outputFilename Имя выходного (декодированного) файла.
 * @param symbols Вектор символов.
 * @param codes Вектор кодовых слов.
 * @param n Количество символов.
 * @return true в случае успеха.
 */
bool HuffmanCoding::decodeFile(const char* inputFilename,
                               const char* outputFilename,
                               const vector<unsigned char>& symbols,
                               const vector<string>& codes, int n) {
  struct DecodeNode {
    unsigned char symbol;
    bool isLeaf;
    DecodeNode* zero;
    DecodeNode* one;
    DecodeNode() : symbol(0), isLeaf(false), zero(nullptr), one(nullptr) {}
  };

  DecodeNode* root = new DecodeNode();

  function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node) {
    if (!node) return;
    deleteTree(node->zero);
    deleteTree(node->one);
    delete node;
  };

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
    deleteTree(root);
    ConsoleOutput::printLine(" ✗ Не удалось открыть входной файл!");
    return false;
  }

  fseek(inputFile, 0, SEEK_END);
  long fileSize = ftell(inputFile);
  fseek(inputFile, 0, SEEK_SET);

  if (fileSize == 0) {
    fclose(inputFile);
    deleteTree(root);
    ConsoleOutput::printLine(" ✗ Входной файл пуст!");
    return false;
  }

  FILE* outputFile = fopen(outputFilename, "wb");
  if (!outputFile) {
    fclose(inputFile);
    deleteTree(root);
    ConsoleOutput::printLine(" ✗ Не удалось создать выходной файл!");
    return false;
  }

  int paddingBits = fgetc(inputFile);
  if (paddingBits == EOF) {
    fclose(inputFile);
    fclose(outputFile);
    deleteTree(root);
    ConsoleOutput::printLine(" ✗ Ошибка чтения информации о padding!");
    return false;
  }

  string bitBuffer = "";
  int decodedChars = 0;
  DecodeNode* currentNode = root;

  for (long bytePos = 1; bytePos < fileSize; bytePos++) {
    int c = fgetc(inputFile);
    if (c == EOF) break;

    unsigned char byte = (unsigned char)c;
    string byteBits = "";

    for (int i = 0; i < 8; i++) {
      byteBits += ((byte >> (7 - i)) & 1) ? '1' : '0';
    }

    if (bytePos == fileSize - 1) {
      if (paddingBits < 8) {
        byteBits = byteBits.substr(0, 8 - paddingBits);
      } else {
        byteBits = "";
      }
    }

    bitBuffer += byteBits;

    bool found = false;
    while (bitBuffer.length() > 0) {
      found = false;
      for (size_t i = 0; i < bitBuffer.length(); i++) {
        char bit = bitBuffer[i];
        if (bit == '0') {
          currentNode = currentNode->zero;
        } else {
          currentNode = currentNode->one;
        }

        if (!currentNode) {
          currentNode = root;
          break;
        }

        if (currentNode->isLeaf) {
          fputc(currentNode->symbol, outputFile);
          decodedChars++;

          int bitsUsed = i + 1;
          if (bitBuffer.length() > (size_t)bitsUsed) {
            bitBuffer = bitBuffer.substr(bitsUsed);
          } else {
            bitBuffer.clear();
          }

          currentNode = root;
          found = true;
          break;
        }
      }
      if (!found) break;
    }
  }

  fclose(inputFile);
  fclose(outputFile);

  deleteTree(root);

  ConsoleOutput::printLine(" Декодировано символов: %d", decodedChars);

  return true;
}

/**
 * @brief Анализ файла, построение кода Хаффмана и вывод статистики.
 *
 * @param filename Имя файла для анализа.
 */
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

  sort(
      charProbs.begin(), charProbs.end(),
      [](const pair<unsigned char, double>& a,
         const pair<unsigned char, double>& b) { return a.second > b.second; });

  int n = charProbs.size();
  if (n < 2) {
    ConsoleOutput::printLine(
        "Недостаточно уникальных символов для построения кода Хаффмана!");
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
  string table_top1 =
      "============================================================";
  ConsoleOutput::println(table_top1);
  ConsoleOutput::println("| Символ | Код | Длина | Частота | Вероятность |");
  ConsoleOutput::println(table_top1);

  for (int i = 0; i < n; i++) {
    cout << "| " << left << setw(6) << Utility::getFormattedSymbol(symbols[i])
         << " | " << left << setw(MAX_CODE_LEN) << huffmanCodes[i] << " | "
         << right << setw(5) << codeLengths[i] << " | " << right << setw(7)
         << charFrequency[symbols[i]] << " | " << fixed << setprecision(6)
         << setw(11) << probabilities[i] << " |" << endl;
  }

  string table_top2 =
      "============================================================";
  ConsoleOutput::println(table_top2);

  double prob = 0;
  for (int i = 0; i < n; i++) {
    prob += probabilities[i];
  }
  ConsoleOutput::printLine("\nСумма вероятностей : %f", prob);

  ConsoleOutput::println("\n");
  string table2_top =
      "===================================================================";
  ConsoleOutput::println(table2_top);
  string table2_header =
      "| Неравенство Крафта | Энтропия | Средняя длина | Избыточность |";
  ConsoleOutput::println(table2_header);
  ConsoleOutput::println(table2_top);

  cout << "| " << setw(18) << left << fixed << setprecision(10) << kraftSum
       << " | " << setw(9) << fixed << setprecision(6) << entropy << " | "
       << setw(14) << fixed << setprecision(6) << avgLength << " | " << setw(13)
       << fixed << setprecision(6) << redundancy << " |" << endl;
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
      ConsoleOutput::printLine(" Длина %d: %d символов (%.1f%%)", len,
                               lengthDistribution[len],
                               (double)lengthDistribution[len] / n * 100.0);
    }
  }

  ConsoleOutput::println(
      "\nПример закодированных данных (первые 20 байт файла):");
  file = fopen(filename, "rb");
  if (file) {
    ConsoleOutput::print("Закодированный текст: ");
    int count = 0;
    int max_bytes = 20;
    string encoded_sample = "";
    while ((c = fgetc(file)) != EOF && count < max_bytes) {
      unsigned char ch = (unsigned char)c;
      if (charFrequency.count(ch)) {
        for (int i = 0; i < n; i++) {
          if (symbols[i] == ch) {
            encoded_sample += huffmanCodes[i];
            break;
          }
        }
      }
      count++;
    }
    fclose(file);

    if (encoded_sample.length() > 100) {
      ConsoleOutput::printLine("%s...", encoded_sample.substr(0, 100).c_str());
    } else {
      ConsoleOutput::printLine("%s", encoded_sample.c_str());
    }
  }

  ConsoleOutput::println("\n--- Проверка кодирования и декодирования ---");

  const char* encodedFilename = "encoded.bin";
  const char* decodedFilename = "decoded.dat";

  ConsoleOutput::println("1. Кодирование файла...");

  if (encodeFile(filename, encodedFilename, symbols, huffmanCodes, n)) {
    ConsoleOutput::println("2. Проверка корректности кодирования...");

    if (decodeFile(encodedFilename, decodedFilename, symbols, huffmanCodes,
                   n)) {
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

          if (c1 != c2) {
            filesIdentical = false;
            break;
          }
          charCount++;
        }

        if (filesIdentical) {
          ConsoleOutput::printLine(" ✓ Файлы идентичны! Всего символов: %d",
                                   charCount);
        } else {
          ConsoleOutput::printLine(" ✗ Файлы НЕ идентичны!");
        }

        fclose(origFile);
        fclose(decFile);
        remove(decodedFilename);
      }

      FILE* encodedFile = fopen(encodedFilename, "rb");
      fseek(encodedFile, 0, SEEK_END);
      long encodedSize = ftell(encodedFile) - 1;
      fclose(encodedFile);

      double originalSize = totalChars;
      double compressionRatio =
          (1.0 - (double)encodedSize / originalSize) * 100.0;
      double bitsPerSymbol = (encodedSize * 8.0) / totalChars;

      ConsoleOutput::println("\n4. Результаты кодирования:");
      ConsoleOutput::println(" -----------------------");
      ConsoleOutput::printLine(" Исходный файл: %s", filename);
      ConsoleOutput::printLine(" Закодированный файл: %s", encodedFilename);
      ConsoleOutput::printLine(" Размер исходного файла: %.0f байт",
                               originalSize);
      ConsoleOutput::printLine(
          " Размер закодированного файла (без padding): %ld байт", encodedSize);
      ConsoleOutput::printLine(" Коэффициент сжатия: %.2f%%", compressionRatio);
      ConsoleOutput::printLine(" Бит на символ: %.4f", bitsPerSymbol);
      ConsoleOutput::printLine(
          " Теоретический предел (энтропия): %.4f бит/символ", entropy);
      if (bitsPerSymbol > 0) {
        ConsoleOutput::printLine(" Эффективность: %.2f%%",
                                 (entropy / bitsPerSymbol) * 100.0);
      }
      ConsoleOutput::printLine(" Степень сжатия: %.2f:1",
                               originalSize / encodedSize);

      if (filesIdentical) {
        ConsoleOutput::println(" Кодирование выполнено корректно!");
      }
    }
  }

  ConsoleOutput::print("\nНажмите любую клавишу для возврата в меню...");
  getch();
}

/**
 * @brief Функция для отображения отсортированной таблицы.
 *
 * @param indexArray Отсортированный массив указателей.
 */
void MainMenu::showSortedTable(Record** indexArray) {
  system("cls");
  int beg = 0, cur = PAGE_SIZE;
  int flag_for_cycle = 1;

  while (flag_for_cycle) {
    cout << endl << endl;
    DisplayFunctions::displayTableHeader();

    for (int j = beg; j < cur && j < RECORD_COUNT; j++) {
      cout << right << setw(4) << j + 1 << " | " << left << setw(30)
           << indexArray[j]->fio << " | " << left << setw(24)
           << indexArray[j]->street << " | " << right << setw(6)
           << indexArray[j]->house << " | " << right << setw(7)
           << indexArray[j]->apartment << " | " << right << setw(12)
           << indexArray[j]->date_settlement << " |" << endl;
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

/**
 * @brief Функция для отображения неотсортированной таблицы.
 *
 * @param records Массив исходных записей.
 */
void MainMenu::showUnsortedTable(Record* records) {
  system("cls");
  int beg = 0, cur = PAGE_SIZE;
  int flag_for_cycle = 1;

  while (flag_for_cycle) {
    cout << endl << endl;
    DisplayFunctions::displayTableHeader();

    for (int j = beg; j < cur && j < RECORD_COUNT; j++) {
      cout << right << setw(4) << j + 1 << " | " << left << setw(30)
           << records[j].fio << " | " << left << setw(24) << records[j].street
           << " | " << right << setw(6) << records[j].house << " | " << right
           << setw(7) << records[j].apartment << " | " << right << setw(12)
           << records[j].date_settlement << " |" << endl;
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

/**
 * @brief Поиск и отображение записи в неотсортированной таблице.
 *
 * Выводит страницу, на которой находится искомая запись, выделяя ее.
 *
 * @param records Массив исходных записей.
 */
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
    if (first < 1) first = 1;
    last = RECORD_COUNT;
  }

  if (record_num < first) {
    first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT) last = RECORD_COUNT;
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

/**
 * @brief Поиск и отображение записи в отсортированной таблице.
 *
 * Выводит страницу, на которой находится искомая запись, выделяя ее.
 *
 * @param indexArray Отсортированный массив указателей.
 */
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
    if (first < 1) first = 1;
    last = RECORD_COUNT;
  }

  if (record_num < first) {
    first = ((record_num - 1) / PAGE_SIZE) * PAGE_SIZE + 1;
    last = first + PAGE_SIZE - 1;
    if (last > RECORD_COUNT) last = RECORD_COUNT;
  }

  DisplayFunctions::displayTableHeader(true);

  for (int i = first; i < record_num; i++) {
    DisplayFunctions::displayRecord(*indexArray[i - 1], i);
  }

  DisplayFunctions::displayRecord(*indexArray[record_num - 1], record_num,
                                  true);

  for (int i = record_num + 1; i <= last; i++) {
    DisplayFunctions::displayRecord(*indexArray[i - 1], i);
  }

  ConsoleOutput::println("\nq - к Меню");
  getch();
}

/**
 * @brief Обработка операций, связанных с деревом.
 *
 * Включает поиск по году, построение взвешенного дерева на основе результатов
 * поиска и поиск по префиксу фамилии в этом дереве.
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив.
 */
void MainMenu::handleTreeOperations(Record* records, Record** indexArray) {
  system("cls");

  Record** sortedByYear = new Record*[RECORD_COUNT];
  for (int i = 0; i < RECORD_COUNT; i++) {
    sortedByYear[i] = &records[i];
  }
  SortingAlgorithms::heapSortByYear(sortedByYear, RECORD_COUNT);

  char searchYear[3];
  DisplayFunctions::getYearInput(searchYear);

  QueueNode* searchResults = SearchFunctions::binarySearchByYear(
      sortedByYear, RECORD_COUNT, searchYear);
  delete[] sortedByYear;

  if (searchResults == NULL) {
    ConsoleOutput::printLine("Записей за %s год не найдено!", searchYear);
    ConsoleOutput::print("Нажмите любую клавишу...");
    getch();
    return;
  }

  int weightedCount;
  WeightedRecord* weightedRecords =
      QueueOperations::calculateSurnameWeights(searchResults, weightedCount);

  if (weightedCount > 0) {
    DisplayFunctions::displaySurnameStatistics(searchResults);
    ConsoleOutput::print("\nНажмите любую клавишу для продолжения...");
    getch();

    TreeNode* weightedTree =
        TreeOperations::buildWeightedTree(weightedRecords, weightedCount);
    delete[] weightedRecords;

    system("cls");
    ConsoleOutput::printLine("Дерево из результатов поиска за %s год:",
                             searchYear);
    cout << endl;
    DisplayFunctions::displayTableHeader();

    DisplayFunctions::displayTree(weightedTree);

    ConsoleOutput::print(
        "\nХотите выполнить поиск по фамилии в этом дереве? (y/n): ");
    int searchChoice = getch();
    cout << (char)searchChoice << endl;

    if (searchChoice == 'y' || searchChoice == 'Y') {
      system("cls");
      ConsoleOutput::print("Введите фамилию (первые 3 символа): ");
      char prefix[4];
      string input;
      getline(cin, input);

      strncpy(prefix, input.c_str(), 3);
      prefix[3] = '\0';

      QueueNode* searchResults2 = NULL;
      QueueNode* searchTail2 = NULL;
      int foundCount = 0;

      SearchFunctions::searchBySurnamePrefix(
          weightedTree, prefix, &searchResults2, &searchTail2, &foundCount);

      if (foundCount > 0) {
        ConsoleOutput::printLine("\nНайдено записей по префиксу '%s': %d",
                                 prefix, foundCount);
        ConsoleOutput::print("\nНажмите любую клавишу для просмотра...");
        getch();

        DisplayFunctions::displayQueue(searchResults2);
        QueueOperations::freeQueue(searchResults2);
      } else {
        ConsoleOutput::printLine("\nЗаписи по префиксу '%s' не найдены!",
                                 prefix);
        ConsoleOutput::print("Нажмите любую клавишу...");
        getch();
      }
    }

    TreeOperations::freeTree(weightedTree);
  } else {
    delete[] weightedRecords;
    ConsoleOutput::printLine("Записей за %s год не найдено!", searchYear);
    ConsoleOutput::print("Нажмите любую клавишу...");
    getch();
  }

  QueueOperations::freeQueue(searchResults);
}

/**
 * @brief Главное меню программы.
 *
 * @param records Массив исходных записей.
 * @param indexArray Индексный массив.
 */
void MainMenu::mainMenu(Record* records, Record** indexArray) {
  int flag_return = 1;

  while (flag_return) {
    system("cls");

    ConsoleOutput::println("Главное меню:");
    ConsoleOutput::println("1 - Просмотреть отсортированную таблицу");
    ConsoleOutput::println("2 - Просмотреть неотсортированную таблицу");
    ConsoleOutput::println("3 - Найти запись в неотсортированной таблице");
    ConsoleOutput::println("4 - Найти запись в отсортированной таблице");
    ConsoleOutput::println("5 - Поиск по году заселения (бинарный поиск)");
    ConsoleOutput::println("6 - Операции с деревом");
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

/**
 * @brief Основная функция программы.
 */
int main() {
  DisplayFunctions::initializeConsole();

  Record* records = nullptr;
  Record** indexArray = nullptr;
  int recordCount = 0;

  if (!FileOperations::loadDataFromFile("testBase4.dat", records, indexArray,
                                        recordCount)) {
    return 1;
  }

  ConsoleOutput::printLine("Загружено записей: %d", recordCount);

  SortingAlgorithms::heapSortRecordPointers(indexArray, recordCount);

  MainMenu::mainMenu(records, indexArray);

  FileOperations::cleanupMemory(records, indexArray);

  return 0;
}