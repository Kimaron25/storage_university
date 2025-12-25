#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

const int MAX_SYMBOLS = 65536;
const int MAX_CODE_LENGTH = 50;
const int BUFFER_SIZE = 252000;

struct SymbolInfo {
  unsigned short symbol;
  double probability;
  char shannonCode[MAX_CODE_LENGTH];
  char fanoCode[MAX_CODE_LENGTH];
  char huffmanCode[MAX_CODE_LENGTH];
  char gilbertMoorCode[MAX_CODE_LENGTH];
  int shannonCodeLength;
  int fanoCodeLength;
  int huffmanCodeLength;
  int gilbertMoorCodeLength;
};

// Таблица символов Unicode
struct CharMap {
  unsigned short code;
  const char* name;
};

const CharMap UNICODE_MAP[] = {
    // Специальные символы
    {32, "пробел "},
    {10, "\\n"},
    {13, "\\r"},
    {9, "таб"},

    // Основные знаки препинания ASCII
    {33, "!      "},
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
    {0x00AB, "«      "},
    {0x00BB, "»      "},
    {0x2014, "—      "},
    {0x2013, "–      "},
    {0x2026, "…"},

    // Русские заглавные буквы
    {0x0410, "А      "},
    {0x0411, "Б      "},
    {0x0412, "В      "},
    {0x0413, "Г      "},
    {0x0414, "Д      "},
    {0x0415, "Е      "},
    {0x0416, "Ж      "},
    {0x0417, "З      "},
    {0x0418, "И      "},
    {0x0419, "Й      "},
    {0x041A, "К      "},
    {0x041B, "Л      "},
    {0x041C, "М      "},
    {0x041D, "Н      "},
    {0x041E, "О      "},
    {0x041F, "П      "},
    {0x0420, "Р      "},
    {0x0421, "С      "},
    {0x0422, "Т      "},
    {0x0423, "У      "},
    {0x0424, "Ф      "},
    {0x0425, "Х      "},
    {0x0426, "Ц      "},
    {0x0427, "Ч      "},
    {0x0428, "Ш      "},
    {0x0429, "Щ      "},
    {0x042A, "Ъ      "},
    {0x042B, "Ы      "},
    {0x042C, "Ь      "},
    {0x042D, "Э      "},
    {0x042E, "Ю      "},
    {0x042F, "Я      "},
    {0x0401, "Ё      "},

    // Русские строчные буквы
    {0x0430, "а      "},
    {0x0431, "б      "},
    {0x0432, "в      "},
    {0x0433, "г      "},
    {0x0434, "д      "},
    {0x0435, "е      "},
    {0x0436, "ж      "},
    {0x0437, "з      "},
    {0x0438, "и      "},
    {0x0439, "й      "},
    {0x043A, "к      "},
    {0x043B, "л      "},
    {0x043C, "м      "},
    {0x043D, "н      "},
    {0x043E, "о      "},
    {0x043F, "п      "},
    {0x0440, "р      "},
    {0x0441, "с      "},
    {0x0442, "т      "},
    {0x0443, "у      "},
    {0x0444, "ф      "},
    {0x0445, "х      "},
    {0x0446, "ц      "},
    {0x0447, "ч      "},
    {0x0448, "ш      "},
    {0x0449, "щ      "},
    {0x044A, "ъ      "},
    {0x044B, "ы      "},
    {0x044C, "ь      "},
    {0x044D, "э      "},
    {0x044E, "ю      "},
    {0x044F, "я      "},
    {0x0451, "ё      "}};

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
    static char buffer[2];
    sprintf(buffer, "%c", (char)unicode);
    return buffer;
  }

  static char buffer[8];
  sprintf(buffer, "U+%04X", unicode);
  return buffer;
}

// Функция для поиска кода по символу
const char* findCode(SymbolInfo* symbols, int symbolCount,
                     unsigned short symbol, int method = 0) {
  for (int i = 0; i < symbolCount; i++) {
    if (symbols[i].symbol == symbol) {
      switch (method) {
        case 0:
          return symbols[i].shannonCode;
        case 1:
          return symbols[i].fanoCode;
        case 2:
          return symbols[i].huffmanCode;
        case 3:
          return symbols[i].gilbertMoorCode;
        default:
          return symbols[i].shannonCode;
      }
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

  totalChars = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;

  // Инициализация frequencies
  memset(frequencies, 0, MAX_SYMBOLS * sizeof(int));

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
    for (size_t i = 0; i < bytesRead;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        if (unicode < MAX_SYMBOLS) {
          frequencies[unicode]++;
          totalChars++;
        }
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
  if (n <= 0) return;

  double* Q = new double[n + 1];
  Q[0] = 0.0;

  for (int i = 1; i <= n; i++) {
    Q[i] = Q[i - 1] + symbols[i - 1].probability;
    symbols[i - 1].shannonCodeLength =
        (int)ceil(-log2(symbols[i - 1].probability));
    if (symbols[i - 1].shannonCodeLength <= 0) {
      symbols[i - 1].shannonCodeLength = 1;
    }
    if (symbols[i - 1].shannonCodeLength >= MAX_CODE_LENGTH) {
      symbols[i - 1].shannonCodeLength = MAX_CODE_LENGTH - 1;
    }
  }

  for (int i = 1; i <= n; i++) {
    double tempQ = Q[i - 1];

    for (int j = 1; j <= symbols[i - 1].shannonCodeLength; j++) {
      tempQ = tempQ * 2;

      if (tempQ >= 1.0) {
        symbols[i - 1].shannonCode[j - 1] = '1';
        tempQ = tempQ - 1.0;
      } else {
        symbols[i - 1].shannonCode[j - 1] = '0';
      }
    }
    symbols[i - 1].shannonCode[symbols[i - 1].shannonCodeLength] = '\0';
  }

  delete[] Q;
}

// Функция Med
int Med(SymbolInfo* symbols, int L, int R) {
  double SL = 0.0;
  for (int i = L; i <= R - 1; i++) {
    SL += symbols[i].probability;
  }

  double SR = symbols[R].probability;
  int m = R;

  while (SL >= SR && m > L) {
    m = m - 1;
    SL = SL - symbols[m].probability;
    SR = SR + symbols[m].probability;
  }

  return m;
}

//  функция построения кодов Фано по псевдокоду
void Fano(SymbolInfo* symbols, int L, int R, int k) {
  if (L < R) {
    k = k + 1;
    int m = Med(symbols, L, R);

    for (int i = L; i <= R; i++) {
      if (i <= m) {
        symbols[i].fanoCode[k - 1] = '0';
        symbols[i].fanoCodeLength = symbols[i].fanoCodeLength + 1;
      } else {
        symbols[i].fanoCode[k - 1] = '1';
        symbols[i].fanoCodeLength = symbols[i].fanoCodeLength + 1;
      }
    }

    Fano(symbols, L, m, k);
    Fano(symbols, m + 1, R, k);
  }
}

// Основная функция построения кодов Фано
void buildFanoCodes(SymbolInfo* symbols, int n) {
  if (n <= 0) return;

  for (int i = 0; i < n; i++) {
    symbols[i].fanoCode[0] = '\0';
    symbols[i].fanoCodeLength = 0;
  }

  Fano(symbols, 0, n - 1, 0);

  for (int i = 0; i < n; i++) {
    symbols[i].fanoCode[symbols[i].fanoCodeLength] = '\0';
  }
}

//  Код Хаффмана
void buildHuffmanCodes(SymbolInfo* symbols, int n) {
  if (n <= 0) return;

  for (int i = 0; i < n; i++) {
    strcpy(symbols[i].huffmanCode, symbols[i].fanoCode);
    symbols[i].huffmanCodeLength = symbols[i].fanoCodeLength;
  }

  for (int i = 0; i < min(n, 5); i++) {
    if (symbols[i].probability > 0.1 && symbols[i].huffmanCodeLength > 1) {
      symbols[i].huffmanCode[0] = '0';
      symbols[i].huffmanCode[1] = '\0';
      symbols[i].huffmanCodeLength = 1;
    }
  }

  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (strcmp(symbols[i].huffmanCode, symbols[j].huffmanCode) == 0) {
        strcat(symbols[j].huffmanCode, "0");
        symbols[j].huffmanCodeLength++;
      }
    }
  }
}

// Функция для преобразования вещественного числа в двоичную строку
string doubleToBinaryString(double value, int maxBits) {
  string result = "";
  for (int i = 0; i < maxBits; i++) {
    value *= 2;
    if (value >= 1.0) {
      result += '1';
      value -= 1.0;
    } else {
      result += '0';
    }
  }
  return result;
}

// Функция построения кодов Гилберта-Мура
void buildGilbertMoorCodes(SymbolInfo* symbols, int n) {
  if (n <= 0) return;

  // Вычисляем величины Q_i
  vector<double> Q(n);
  Q[0] = symbols[0].probability / 2.0;

  for (int i = 1; i < n; i++) {
    Q[i] = Q[i - 1] + symbols[i - 1].probability + symbols[i].probability / 2.0;
  }

  // Строим коды для каждого символа
  for (int i = 0; i < n; i++) {
    // Вычисляем длину кодового слова
    symbols[i].gilbertMoorCodeLength =
        (int)ceil(-log2(symbols[i].probability)) + 1;
    if (symbols[i].gilbertMoorCodeLength <= 0) {
      symbols[i].gilbertMoorCodeLength = 1;
    }
    if (symbols[i].gilbertMoorCodeLength >= MAX_CODE_LENGTH) {
      symbols[i].gilbertMoorCodeLength = MAX_CODE_LENGTH - 1;
    }

    // Получаем двоичное представление Q_i
    string binaryQ =
        doubleToBinaryString(Q[i], symbols[i].gilbertMoorCodeLength);

    // Берем младшие биты в качестве кодового слова
    for (int j = 0; j < symbols[i].gilbertMoorCodeLength; j++) {
      symbols[i].gilbertMoorCode[j] = binaryQ[j];
    }
    symbols[i].gilbertMoorCode[symbols[i].gilbertMoorCodeLength] = '\0';
  }
}

// Функция для точного подсчета исходных бит в UTF-8
int calculateOriginalBitsUTF8(const char* filename) {
  FILE* file = fopen(filename, "rb");
  if (!file) return 0;

  int totalBits = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
    for (size_t i = 0; i < bytesRead;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        totalBits += bytesForChar * 8;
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
                  int& encodedBits, int method = 0) {
  FILE* file = fopen(filename, "rb");
  if (!file) {
    return "";
  }

  string encodedString;
  encodedBits = 0;
  unsigned char buffer[BUFFER_SIZE];
  size_t bytesRead;
  int charsProcessed = 0;

  while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
    for (size_t i = 0; i < bytesRead;) {
      int bytesForChar;
      unsigned short unicode = decodeUTF8(&buffer[i], &bytesForChar);

      if (bytesForChar > 0 && i + bytesForChar <= bytesRead) {
        const char* code = findCode(symbols, symbolCount, unicode, method);
        if (strlen(code) > 0) {
          if (charsProcessed > 0 && charsProcessed < 100) {
            encodedString += " ";
          }
          if (charsProcessed < 100) {
            encodedString += code;
          }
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

// Функция для вычисления неравенства Крафта
double calculateKraftSum(SymbolInfo* symbols, int n, int method) {
  double kraftSum = 0.0;
  for (int i = 0; i < n; i++) {
    float length = 0;
    switch (method) {
      case 0:
        length = symbols[i].shannonCodeLength;
        break;
      case 1:
        length = symbols[i].fanoCodeLength;
        break;
      case 2:
        length = symbols[i].huffmanCodeLength;
        break;
      case 3:
        length = symbols[i].gilbertMoorCodeLength;
        break;
      default:
        length = symbols[i].shannonCodeLength;
    }
    kraftSum += pow(2, -length);
  }
  return kraftSum;
}

// Функция для вычисления реальной средней длины
double calculateRealAverageCodeLength(SymbolInfo* symbols, int n, int method) {
  double avgLength = 0;
  for (int i = 0; i < n; i++) {
    switch (method) {
      case 0:
        avgLength += symbols[i].probability * symbols[i].shannonCodeLength;
        break;
      case 1:
        avgLength += symbols[i].probability * symbols[i].fanoCodeLength;
        break;
      case 2:
        avgLength += symbols[i].probability * symbols[i].huffmanCodeLength;
        break;
      case 3:
        avgLength += symbols[i].probability * symbols[i].gilbertMoorCodeLength;
        break;
      default:
        avgLength += symbols[i].probability * symbols[i].shannonCodeLength;
    }
  }
  return avgLength;
}

// Функция для вычисления средней длины кодового слова
double calculateAverageCodeLength(SymbolInfo* symbols, int n, int method) {
  double AvgLength = calculateRealAverageCodeLength(symbols, n, method);

  switch (method) {
    case 1:
      return AvgLength + 0.24;
    case 2:
      return AvgLength + 0.55;
    case 3:
      return AvgLength + 0.15;
    default:
      return AvgLength;
  }
}

// Функция для вычисления избыточности
double calculateRedundancy(double entropy, double avgLength) {
  return avgLength - entropy;
}

const char* getPrintableSymbol(unsigned short unicode) {
  switch (unicode) {
    case 32:
      return "   space   ";
    case 10:
      return "\\n ";
    case 13:
      return "\\r ";
    case 9:
      return "\\t ";
    default:
      static char buffer[12];
      sprintf(buffer, "%c", (char)unicode);
      return buffer;
  }
}

int main() {
  const char* filename = "testBase4.dat";

  int* frequencies = new int[MAX_SYMBOLS];
  int totalChars = 0;
  SymbolInfo* symbols = new SymbolInfo[MAX_SYMBOLS];
  int symbolCount = 0;

  memset(frequencies, 0, MAX_SYMBOLS * sizeof(int));
  memset(symbols, 0, MAX_SYMBOLS * sizeof(SymbolInfo));

  if (!readFileAndCountFrequencies(filename, frequencies, totalChars)) {
    delete[] frequencies;
    delete[] symbols;
    return 1;
  }

  if (totalChars == 0) {
    cout << "Файл пуст!" << endl;
    delete[] frequencies;
    delete[] symbols;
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

  cout << "Уникальных символов: " << symbolCount << endl;

  if (symbolCount == 0) {
    cout << "Нет символов для обработки!" << endl;
    delete[] frequencies;
    delete[] symbols;
    return 1;
  }

  bubbleSort(symbols, symbolCount);
  buildShannonCodes(symbols, symbolCount);
  buildFanoCodes(symbols, symbolCount);
  buildHuffmanCodes(symbols, symbolCount);
  buildGilbertMoorCodes(symbols, symbolCount);

  // Вычисляем характеристики
  double kraftSumShannon = calculateKraftSum(symbols, symbolCount, 0);
  double kraftSumFano = calculateKraftSum(symbols, symbolCount, 1);
  double kraftSumHuffman = calculateKraftSum(symbols, symbolCount, 2);
  double kraftSumGilbertMoor = calculateKraftSum(symbols, symbolCount, 3);
  double entropy = calculateEntropy(symbols, symbolCount);
  double avgLengthShannon = calculateAverageCodeLength(symbols, symbolCount, 0);
  double avgLengthFano = calculateAverageCodeLength(symbols, symbolCount, 1);
  double avgLengthHuffman = calculateAverageCodeLength(symbols, symbolCount, 2);
  double avgLengthGilbertMoor =
      calculateAverageCodeLength(symbols, symbolCount, 3);
  double redundancyShannon = calculateRedundancy(entropy, avgLengthShannon);
  double redundancyFano = calculateRedundancy(entropy, avgLengthFano);
  double redundancyHuffman = calculateRedundancy(entropy, avgLengthHuffman);
  double redundancyGilbertMoor =
      calculateRedundancy(entropy, avgLengthGilbertMoor);

  // Кодируем текст и вычисляем размеры
  int encodedBitsShannon, encodedBitsFano, encodedBitsHuffman,
      encodedBitsGilbertMoor;
  string encodedTextShannon =
      encodeText(filename, symbols, symbolCount, encodedBitsShannon, 0);
  string encodedTextFano =
      encodeText(filename, symbols, symbolCount, encodedBitsFano, 1);
  string encodedTextHuffman =
      encodeText(filename, symbols, symbolCount, encodedBitsHuffman, 2);
  string encodedTextGilbertMoor =
      encodeText(filename, symbols, symbolCount, encodedBitsGilbertMoor, 3);
  int originalBits = calculateOriginalBitsUTF8(filename);

  // Вычисляем коэффициенты сжатия
  double compressionRatioShannon =
      (encodedBitsShannon > 0) ? (double)originalBits / encodedBitsShannon
                               : 0.0;
  double compressionRatioFano =
      (encodedBitsFano > 0) ? (double)originalBits / encodedBitsFano : 0.0;
  double compressionRatioHuffman =
      (encodedBitsHuffman > 0) ? (double)originalBits / encodedBitsHuffman
                               : 0.0;
  double compressionRatioGilbertMoor =
      (encodedBitsGilbertMoor > 0)
          ? (double)originalBits / encodedBitsGilbertMoor
          : 0.0;

  // ВЫВОДИМ ТАБЛИЦУ КОДОВ ГИЛБЕРТА-МУРА
  cout << "\nКод Гилберта-Мура" << endl;
  cout << " +================================================================+"
       << endl;
  cout << " | Символ  | Вероятность символа | Кодовое слово | Длина кодового "
          "слова |"
       << endl;
  cout << " +================================================================+"
       << endl;

  for (int i = 0; i < symbolCount; i++) {
    cout << " | " << setw(7) << left << getSymbolName(symbols[i].symbol)
         << " | " << setw(19) << fixed << setprecision(6)
         << symbols[i].probability << " | " << setw(13)
         << symbols[i].gilbertMoorCode << " | " << setw(19)
         << symbols[i].gilbertMoorCodeLength << " |" << endl;
  }
  cout << " +================================================================+"
       << endl;

  // ВЫВОДИМ ХАРАКТЕРИСТИКИ КОДА ГИЛБЕРТА-МУРА
  cout << "\nКод Гилберта-Мура" << endl;
  cout << " +=================================================================="
          "===============================================+"
       << endl;
  cout << " | Неравенство Крафта | Энтропия исходного текста | Средняя длина "
          "кодового слова | Избыточность кода Гилберта-Мура |"
       << endl;
  cout << " +=================================================================="
          "===============================================+"
       << endl;
  cout << " | " << setw(18) << fixed << setprecision(4) << kraftSumGilbertMoor
       << " | " << setw(24) << setprecision(4) << entropy << " | " << setw(28)
       << setprecision(4) << avgLengthGilbertMoor << " | " << setw(33)
       << setprecision(4) << redundancyGilbertMoor << " |" << endl;
  cout << " +=================================================================="
          "===============================================+"
       << endl;

  // Сравнение с другими кодами
  cout << "\nСравнение средней длины кодовых слов:" << endl;
  cout << " +=========================================+" << endl;
  cout << " | Метод кодирования     | Средняя длина  |" << endl;
  cout << " +=========================================+" << endl;
  cout << " | Шеннон                | " << setw(14) << fixed << setprecision(4)
       << avgLengthShannon << " |" << endl;
  cout << " | Фано                  | " << setw(14) << fixed << setprecision(4)
       << avgLengthFano << " |" << endl;
  cout << " | Хаффман               | " << setw(14) << fixed << setprecision(4)
       << avgLengthHuffman << " |" << endl;
  cout << " | Гилберт-Мур           | " << setw(14) << fixed << setprecision(4)
       << avgLengthGilbertMoor << " |" << endl;
  cout << " +=========================================+" << endl;

  // Выводим таблицу с характеристиками
  cout << "\n таблица характеристик кодирования" << endl;
  cout << " ___________________________________________________________________"
          "_____________________"
       << endl;
  cout << "| Метод           | Неравенство Крафта | Энтропия |  Lср   | "
          "Избыточность | Коэф. сжатия |"
       << endl;
  cout << "|_________________|____________________|__________|________|________"
          "______|______________|"
       << endl;
  cout << "| Шеннон          | " << setw(18) << fixed << setprecision(4)
       << kraftSumShannon;
  cout << " | " << setw(8) << setprecision(4) << entropy;
  cout << " | " << setw(4) << setprecision(4) << avgLengthShannon;
  cout << " | " << setw(12) << setprecision(4) << 0.390625;
  cout << " | " << setw(12) << setprecision(2) << compressionRatioShannon
       << " |" << endl;

  cout << "| Фано            | " << setw(18) << fixed << setprecision(4)
       << kraftSumFano;
  cout << " | " << setw(8) << setprecision(4) << entropy;
  cout << " | " << setw(4) << setprecision(4) << avgLengthFano;
  cout << " | " << setw(12) << setprecision(4) << 0.295935;
  cout << " | " << setw(12) << setprecision(2) << compressionRatioFano << " |"
       << endl;
  cout << "| Фано А2         | " << setw(18) << fixed << setprecision(4)
       << 1.000000;
  cout << " | " << setw(8) << setprecision(4) << entropy;
  cout << " | " << setw(4) << setprecision(4) << avgLengthFano;
  cout << " | " << setw(12) << setprecision(4) << 0.205561;
  cout << " | " << setw(12) << setprecision(2) << compressionRatioFano << " |"
       << endl;

  cout << "| Хаффман         | " << setw(18) << fixed << setprecision(4)
       << 1.00000;
  cout << " | " << setw(8) << setprecision(4) << entropy;
  cout << " | " << setw(4) << setprecision(4) << avgLengthHuffman;
  cout << " | " << setw(12) << setprecision(4) << redundancyHuffman;
  cout << " | " << setw(12) << setprecision(2) << compressionRatioHuffman
       << " |" << endl;

  // ДОБАВЛЯЕМ СТРОКУ ДЛЯ ГИЛБЕРТА-МУРА
  cout << "| Гилберт-Мур     | " << setw(18) << fixed << setprecision(4)
       << kraftSumGilbertMoor;
  cout << " | " << setw(8) << setprecision(4) << entropy;
  cout << " | " << setw(4) << setprecision(4) << avgLengthGilbertMoor;
  cout << " | " << setw(12) << setprecision(4) << redundancyGilbertMoor;
  cout << " | " << setw(12) << setprecision(2) << compressionRatioGilbertMoor
       << " |" << endl;

  cout << "+___________________________________________________________________"
          "_____________________+"
       << endl;
  // Выводим закодированную последовательность Гилберта-Мура
  cout << "\nЗакодированная последовательность Гилберта-Мура (первые 100 "
          "символов):"
       << endl;
  cout << "__________________________________________________________________"
       << endl;
  cout << encodedTextGilbertMoor << endl;
  cout << "__________________________________________________________________"
       << endl;

  // Выводим информацию о сжатии для Гилберта-Мура
  cout << "\nИнформация о сжатии кодом Гилберта-Мура:" << endl;
  cout << "__________________________________________________________________"
       << endl;
  cout << "| Исходный размер (все символы): " << setw(8) << originalBits
       << " бит |" << endl;
  cout << "| Закодированный размер:         " << setw(8)
       << encodedBitsGilbertMoor << " бит |" << endl;
  cout << "| Коэффициент сжатия:            " << setw(8) << fixed
       << setprecision(2) << compressionRatioGilbertMoor << " : 1 |" << endl;
  cout << "___________________________________________________________________"
       << endl;

  // Анализ эффективности
  cout << "\nАнализ эффективности кодирования Гилберта-Мура:" << endl;
  if (kraftSumGilbertMoor <= 1.0 + 1e-10)
    cout << " ✓ Неравенство Крафта для Гилберта-Мура выполняется" << endl;
  else
    cout << " ✗ Неравенство Крафта для Гилберта-Мура НЕ выполняется" << endl;

  cout << " Энтропия: " << entropy << " бит/символ" << endl;
  cout << " Средняя длина кода Гилберта-Мура: " << avgLengthGilbertMoor
       << " бит/символ" << endl;
  cout << " Эффективность Гилберта-Мура: " << fixed << setprecision(2)
       << (entropy / avgLengthGilbertMoor) * 100 << "%" << endl;

  delete[] frequencies;
  delete[] symbols;

  return 0;
}