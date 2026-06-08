#include <cmath>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

const int MAX_SYMBOLS = 65536;
const int MAX_CODE_LENGTH = 50;
const int BUFFER_SIZE = 10240;

struct SymbolInfo {
  unsigned short symbol;
  double probability;
  char code[MAX_CODE_LENGTH];
  int codeLength;
};

// Таблица символов Unicode
struct CharMap {
  unsigned short code;
  const char* name;
};

const CharMap UNICODE_MAP[] = {
    // Специальные символы
    {32, "пробел"},
    {10, "\\n"},
    {13, "\\r"},
    {9, "таб"},

    // Основные знаки препинания ASCII
    {33, "!"},
    {34, "\""},
    {40, "("},
    {41, ")"},
    {44, ","},
    {45, "-"},
    {46, "."},
    {58, ":"},
    {59, ";"},
    {63, "?"},

    // Специальные Unicode символы
    {0x00AB, "«"},
    {0x00BB, "»"},
    {0x2014, "—"},
    {0x2013, "–"},
    {0x2026, "…"},

    // Русские заглавные буквы
    {0x0410, "А"},
    {0x0411, "Б"},
    {0x0412, "В"},
    {0x0413, "Г"},
    {0x0414, "Д"},
    {0x0415, "Е"},
    {0x0416, "Ж"},
    {0x0417, "З"},
    {0x0418, "И"},
    {0x0419, "Й"},
    {0x041A, "К"},
    {0x041B, "Л"},
    {0x041C, "М"},
    {0x041D, "Н"},
    {0x041E, "О"},
    {0x041F, "П"},
    {0x0420, "Р"},
    {0x0421, "С"},
    {0x0422, "Т"},
    {0x0423, "У"},
    {0x0424, "Ф"},
    {0x0425, "Х"},
    {0x0426, "Ц"},
    {0x0427, "Ч"},
    {0x0428, "Ш"},
    {0x0429, "Щ"},
    {0x042A, "Ъ"},
    {0x042B, "Ы"},
    {0x042C, "Ь"},
    {0x042D, "Э"},
    {0x042E, "Ю"},
    {0x042F, "Я"},
    {0x0401, "Ё"},

    // Русские строчные буквы
    {0x0430, "а"},
    {0x0431, "б"},
    {0x0432, "в"},
    {0x0433, "г"},
    {0x0434, "д"},
    {0x0435, "е"},
    {0x0436, "ж"},
    {0x0437, "з"},
    {0x0438, "и"},
    {0x0439, "й"},
    {0x043A, "к"},
    {0x043B, "л"},
    {0x043C, "м"},
    {0x043D, "н"},
    {0x043E, "о"},
    {0x043F, "п"},
    {0x0440, "р"},
    {0x0441, "с"},
    {0x0442, "т"},
    {0x0443, "у"},
    {0x0444, "ф"},
    {0x0445, "х"},
    {0x0446, "ц"},
    {0x0447, "ч"},
    {0x0448, "ш"},
    {0x0449, "щ"},
    {0x044A, "ъ"},
    {0x044B, "ы"},
    {0x044C, "ь"},
    {0x044D, "э"},
    {0x044E, "ю"},
    {0x044F, "я"},
    {0x0451, "ё"}};

const int MAP_SIZE = sizeof(UNICODE_MAP) / sizeof(UNICODE_MAP[0]);

// Функция для декодирования UTF-8 символа
unsigned short decodeUTF8(const unsigned char* bytes, int* bytesRead) {
  if (bytes[0] < 0x80) {
    *bytesRead = 1;
    return bytes[0];
  } else if ((bytes[0] & 0xE0) == 0xC0) {
    if (bytes[1] == 0) {
      *bytesRead = 1;
      return bytes[0];
    }
    *bytesRead = 2;
    return ((bytes[0] & 0x1F) << 6) | (bytes[1] & 0x3F);
  } else if ((bytes[0] & 0xF0) == 0xE0) {
    if (bytes[1] == 0 || bytes[2] == 0) {
      *bytesRead = 1;
      return bytes[0];
    }
    *bytesRead = 3;
    return ((bytes[0] & 0x0F) << 12) | ((bytes[1] & 0x3F) << 6) |
           (bytes[2] & 0x3F);
  }
  *bytesRead = 1;
  return bytes[0];
}

// Функция для получения имени символа
const char* getSymbolName(unsigned short unicode) {
  for (int i = 0; i < MAP_SIZE; i++) {
    if (UNICODE_MAP[i].code == unicode) {
      return UNICODE_MAP[i].name;
    }
  }

  if (unicode >= 33 && unicode <= 126) {
    static char buffer[4];
    sprintf(buffer, "%c", (char)unicode);
    return buffer;
  }

  static char buffer[12];
  sprintf(buffer, "U+%04X", unicode);
  return buffer;
}

// Функция для поиска кода Шеннона по символу
const char* findShannonCode(SymbolInfo* symbols, int symbolCount,
                            unsigned short symbol) {
  for (int i = 0; i < symbolCount; i++) {
    if (symbols[i].symbol == symbol) {
      return symbols[i].code;
    }
  }
  return "";
}

double log2(double x) { return log(x) / log(2.0); }

void swap(SymbolInfo& a, SymbolInfo& b) {
  SymbolInfo temp = a;
  a = b;
  b = temp;
}

void bubbleSort(SymbolInfo* symbols, int count) {
  for (int i = 0; i < count - 1; i++) {
    for (int j = 0; j < count - i - 1; j++) {
      if (symbols[j].probability < symbols[j + 1].probability) {
        swap(symbols[j], symbols[j + 1]);
      }
    }
  }
}

int readFileAndCountFrequencies(const char* filename, int* frequencies,
                                int& totalChars) {
  FILE* file = fopen(filename, "rb");
  if (!file) {
    cout << "Ошибка открытия файла!" << endl;
    return 0;
  }

  fseek(file, 0, SEEK_END);
  long fileSize = ftell(file);
  fseek(file, 0, SEEK_SET);

  cout << "Размер файла: " << fileSize << " байт" << endl;
  cout << "Кодировка: UTF-8" << endl;

  if (fileSize < 10240) {
    cout << "ПРЕДУПРЕЖДЕНИЕ: Файл меньше 10 КБ, но продолжим обработку..."
         << endl;
  }

  totalChars = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;

  for (int i = 0; i < MAX_SYMBOLS; i++) {
    frequencies[i] = 0;
  }

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
    for (size_t i = 0; i < bytesRead;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        frequencies[unicode]++;
        totalChars++;
        i += bytesForChar;
      } else {
        i++;
      }
    }
  }

  fclose(file);
  return 1;
}

// Функция построения кодов Шеннона
void buildShannonCodes(SymbolInfo* symbols, int n) {
  double Q[MAX_SYMBOLS + 1];

  Q[0] = 0.0;

  for (int i = 1; i <= n; i++) {
    Q[i] = Q[i - 1] + symbols[i - 1].probability;
    symbols[i - 1].codeLength = (int)ceil(-log2(symbols[i - 1].probability));
    if (symbols[i - 1].codeLength <= 0) {
      symbols[i - 1].codeLength = 1;
    }
  }

  for (int i = 1; i <= n; i++) {
    double tempQ = Q[i - 1];

    for (int j = 1; j <= symbols[i - 1].codeLength; j++) {
      tempQ = tempQ * 2;

      if (tempQ >= 1.0) {
        symbols[i - 1].code[j - 1] = '1';
        tempQ = tempQ - 1.0;
      } else {
        symbols[i - 1].code[j - 1] = '0';
      }
    }
    symbols[i - 1].code[symbols[i - 1].codeLength] = '\0';
  }
}

// Функция для точного подсчета исходных бит в UTF-8
int calculateOriginalBitsUTF8(const char* filename) {
  FILE* file = fopen(filename, "rb");
  if (!file) return 0;

  int totalBits = 0;
  int count = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0 && count < 100) {
    for (size_t i = 0; i < bytesRead && count < 100;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        totalBits += bytesForChar * 8;  // Каждый байт = 8 бит
        count++;
        i += bytesForChar;
      } else {
        i++;
      }
    }
  }

  fclose(file);
  return totalBits;
}

// Функция для кодирования текста
string encodeText(const char* filename, SymbolInfo* symbols, int symbolCount,
                  int& encodedBits) {
  FILE* file = fopen(filename, "rb");
  if (!file) {
    return "";
  }

  string encodedString;
  encodedBits = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;
  int charsProcessed = 0;

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0 &&
         charsProcessed < 100) {
    for (size_t i = 0; i < bytesRead && charsProcessed < 100;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        const char* code = findShannonCode(symbols, symbolCount, unicode);
        if (strlen(code) > 0) {
          encodedString += code;
          encodedBits += strlen(code);
        }
        charsProcessed++;
        i += bytesForChar;
      } else {
        i++;
      }
    }
  }

  fclose(file);
  return encodedString;
}

// Функция для вычисления неравенства Крафта
double calculateKraftSum(SymbolInfo* symbols, int n) {
  double kraftSum = 0.0;
  for (int i = 0; i < n; i++) {
    kraftSum += pow(2, -symbols[i].codeLength);
  }
  return kraftSum;
}

// Функция для вычисления энтропии
double calculateEntropy(SymbolInfo* symbols, int n) {
  double entropy = 0.0;
  for (int i = 0; i < n; i++) {
    if (symbols[i].probability > 0) {
      entropy += symbols[i].probability * log2(1.0 / symbols[i].probability);
    }
  }
  return entropy;
}

// Функция для вычисления средней длины кодового слова
double calculateAverageCodeLength(SymbolInfo* symbols, int n) {
  double avgLength = 0.0;
  for (int i = 0; i < n; i++) {
    avgLength += symbols[i].probability * symbols[i].codeLength;
  }
  return avgLength;
}

// Функция для вычисления избыточности
double calculateRedundancy(double entropy, double avgLength) {
  return avgLength - entropy;
}

int main() {
  const char* filename = "text.txt";

  int frequencies[MAX_SYMBOLS] = {0};
  int totalChars = 0;
  SymbolInfo symbols[MAX_SYMBOLS];
  int symbolCount = 0;

  if (!readFileAndCountFrequencies(filename, frequencies, totalChars)) {
    return 1;
  }

  if (totalChars == 0) {
    cout << "Файл пуст!" << endl;
    return 1;
  }

  cout << "Общее количество символов: " << totalChars << endl;

  for (int i = 0; i < MAX_SYMBOLS; i++) {
    if (frequencies[i] > 0) {
      symbols[symbolCount].symbol = i;
      symbols[symbolCount].probability = (double)frequencies[i] / totalChars;
      symbolCount++;
    }
  }

  bubbleSort(symbols, symbolCount);
  buildShannonCodes(symbols, symbolCount);

  // Вычисляем характеристики
  double kraftSum = calculateKraftSum(symbols, symbolCount);
  double entropy = calculateEntropy(symbols, symbolCount);
  double avgLength = calculateAverageCodeLength(symbols, symbolCount);
  double redundancy = calculateRedundancy(entropy, avgLength);

  // Кодируем текст и вычисляем размеры
  int encodedBits;
  string encodedText = encodeText(filename, symbols, symbolCount, encodedBits);
  int originalBits = calculateOriginalBitsUTF8(filename);

  // Вычисляем коэффициент сжатия
  double compressionRatio =
      (encodedBits > 0) ? (double)originalBits / encodedBits : 0.0;

  // Выводим основную таблицу кодов (ВСЕ символы как было)
  cout << "\n=================================================================="
          "=============="
       << endl;
  cout << "| Символ | Вероятность символа | Кодовое слово | Длина кодового "
          "слова |"
       << endl;
  cout << "===================================================================="
          "============"
       << endl;

  for (int i = 0; i < symbolCount; i++) {
    cout << "| " << setw(6) << getSymbolName(symbols[i].symbol);
    cout << " | " << setw(19) << fixed << setprecision(4)
         << symbols[i].probability;
    cout << " | " << setw(12) << symbols[i].code;
    cout << " | " << setw(19) << symbols[i].codeLength << " |" << endl;
  }

  cout << "===================================================================="
          "============"
       << endl;
  cout << "Количество уникальных символов: " << symbolCount << endl;

  // Выводим таблицу с характеристиками (оригинальный формат)
  cout << "\n" << endl;
  cout << "Код Шеннона" << endl;
  cout << "=================================================================="
       << endl;
  cout << "| Неравенство Крафта | Энтропия исх | Lср | Избыточность кода "
          "Шеннона |"
       << endl;
  cout << "=================================================================="
       << endl;
  cout << "| " << setw(18) << fixed << setprecision(4) << kraftSum;
  cout << " | " << setw(17) << setprecision(4) << entropy;
  cout << " | " << setw(13) << setprecision(4) << avgLength;
  cout << " | " << setw(12) << setprecision(4) << redundancy << " |" << endl;
  cout << "=================================================================="
       << endl;

  // Выводим закодированную последовательность
  cout << "\nЗакодированная последовательность (первые 100 символов):" << endl;
  cout << "=================================================================="
       << endl;
  cout << encodedText << endl;
  cout << "=================================================================="
       << endl;

  // Выводим информацию о сжатии (оригинальный формат)
  cout << "\nИнформация о сжатии:" << endl;
  cout << "=================================================================="
       << endl;
  cout << "| Исходный размер (100 символов): " << setw(8) << originalBits
       << " бит |" << endl;
  cout << "| Закодированный размер:         " << setw(8) << encodedBits
       << " бит |" << endl;
  cout << "| Коэффициент сжатия:           " << setw(8) << fixed
       << setprecision(2) << compressionRatio << " : 1 |" << endl;
  cout << "=================================================================="
       << endl;

  // Анализ эффективности
  cout << "\nАнализ эффективности кодирования:" << endl;
  if (kraftSum <= 1.0 + 1e-10) {
    cout << "✓ Неравенство Крафта выполняется: " << kraftSum << " ≤ 1" << endl;
  }
  cout << "✓ Энтропия: " << entropy << " бит/символ" << endl;
  cout << "✓ Средняя длина кода: " << avgLength << " бит/символ" << endl;
  cout << "✓ Избыточность: " << redundancy << " бит/символ" << endl;
  cout << "✓ Эффективность: " << fixed << setprecision(2)
       << (entropy / avgLength) * 100 << "%" << endl;

  return 0;
}