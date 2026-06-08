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

void print_control();
void table();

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

// ================ ПОЛЬЗОВАТЕЛЬСКИЙ АЛФАВИТ CP866 ================
struct CustomSymbol
{
    unsigned short hexCode;   // Шестнадцатеричный код символа
    const char* displayName;  // ОДИН символ для отображения из CP866
    const char* customCode;   // Двоичный код из вашей таблицы
    int codeLength;           // Длина кода
    double probability;       // Вероятность
};

// ================ ПОЛНЫЙ АЛФАВИТ CP866 ================
// ВНИМАНИЕ: Файл должен быть сохранен в кодировке CP866!
struct HuffmanSymbol
{
    unsigned short hexCode;      // Шестнадцатеричный код в CP866
    const char* graphicDisplay;  // Графическое отображение (1 символ CP866)
    const char* huffmanCode;     // Кодовое слово Хаффмана
    int codeLength;              // Длина кода
    double probability;          // Вероятность
};

const HuffmanSymbol CP866_ALPHABET[] = {
    // Управляющие символы (0-31)
    {0x00, "☺", "1110", 4, 0.078125},
    {0x01, "☻", "111101101", 9, 0.002672},
    {0x02, "♥", "111111010", 9, 0.002770},
    {0x03, "♦", "111101110", 9, 0.002703},
    {0x04, "♣", "111101111", 9, 0.002754},
    {0x05, "♠", "111111011", 9, 0.002910},
    {0x06, "•", "0110011010000", 13, 0.000117},
    {0x07, "◘", "0001111001000", 13, 0.000094},
    {0x08, "○", "0001111001001", 13, 0.000094},
    {0x09, "◙", "0011011110100", 13, 0.000109},
    {0x0A, "♂", "1111011001111", 13, 0.000168},
    {0x0B, "♀", "0001111001100", 13, 0.000102},
    {0x0C, "♪", "0111011001011", 13, 0.000129},
    {0x0D, "♫", "1111011001001", 13, 0.000164},
    {0x0E, "☼", "11110110011101", 14, 0.000086},
    {0x0F, "►", "0011011111011", 13, 0.000113},

    {0x10, "◄", "1111011000000", 13, 0.000156},
    {0x11, "↕", "0111011100010", 13, 0.000133},
    {0x12, "‼", "1111011000110", 13, 0.000160},
    {0x13, "¶", "1111000101010", 13, 0.000148},
    {0x14, "§", "1111000100101", 13, 0.000145},
    {0x15, "▬", "0110011011000", 13, 0.000121},
    {0x16, "↨", "0110011011011", 13, 0.000121},
    {0x17, "↑", "000111100011", 12, 0.000184},
    {0x18, "↓", "0111011100011", 13, 0.000137},
    {0x19, "→", "0001111000100", 13, 0.000086},
    {0x1A, "←", "11110110011100", 14, 0.000082},
    {0x1B, "∟", "11110110011101", 14, 0.000082},
    {0x1C, "↔", "0111011100010", 13, 0.000133},
    {0x1D, "▲", "0111011001111", 13, 0.000133},
    {0x1E, "▼", "0111011001100", 13, 0.000133},
    {0x1F, " ", "0111011001101", 13, 0.000133},

    // Печатаемые ASCII (32-127)
    {0x20, " ", "10", 2, 0.253816},  // Пробел
    {0x21, "!", "0111011100100", 13, 0.000137},
    {0x22, "\"", "0110011010101", 13, 0.000117},
    {0x23, "#", "1111000101101", 13, 0.000152},
    {0x24, "$", "0111011100111", 13, 0.000141},
    {0x25, "%", "1111000100011", 13, 0.000141},
    {0x26, "&", "1111011001010", 13, 0.000168},
    {0x27, "'", "0011011111110", 13, 0.000113},
    {0x28, "(", "1111011000010", 13, 0.000156},
    {0x29, ")", "0110011011110", 13, 0.000121},
    {0x2A, "*", "0001111001001", 13, 0.000094},
    {0x2B, "+", "0001111000101", 13, 0.000094},
    {0x2C, ",", "1111011000011", 13, 0.000156},
    {0x2D, "-", "01101", 5, 0.031422},
    {0x2E, ".", "0011011110111", 13, 0.000109},
    {0x2F, "/", "0011011110101", 13, 0.000109},

    // Цифры 0-9
    {0x30, "0", "110101", 6, 0.019676},
    {0x31, "1", "011000", 6, 0.013828},
    {0x32, "2", "0111010", 7, 0.007902},
    {0x33, "3", "0011010", 7, 0.006469},
    {0x34, "4", "0000101", 7, 0.005898},
    {0x35, "5", "0001101", 7, 0.006086},
    {0x36, "6", "0011001", 7, 0.006285},
    {0x37, "7", "0000110", 7, 0.005965},
    {0x38, "8", "01100111", 8, 0.003852},
    {0x39, "9", "110100", 6, 0.019070},

    // Продолжение ASCII
    {0x3A, ":", "0001111001111", 13, 0.000105},
    {0x3B, ";", "0110011011100", 13, 0.000121},
    {0x3C, "<", "0001111001110", 13, 0.000105},
    {0x3D, "=", "0111011000110", 13, 0.000129},
    {0x3E, ">", "0011011110001", 13, 0.000105},
    {0x3F, "?", "0110011011101", 13, 0.000121},

    // Буквы A-Z
    {0x40, "@", "0111011100000", 13, 0.000133},
    {0x41, "A", "1111011001100", 13, 0.000168},
    {0x42, "B", "0111011001000", 13, 0.000129},
    {0x43, "C", "0110011010110", 13, 0.000117},
    {0x44, "D", "0110011011010", 13, 0.000121},
    {0x45, "E", "0011011110011", 13, 0.000109},
    {0x46, "F", "0110011010010", 13, 0.000117},
    {0x47, "G", "1111011000100", 13, 0.000160},
    {0x48, "H", "0111011000111", 13, 0.000129},
    {0x49, "I", "1111000101001", 13, 0.000148},
    {0x4A, "J", "0111011001101", 13, 0.000133},
    {0x4B, "K", "1111000100110", 13, 0.000148},
    {0x4C, "L", "1111000100111", 13, 0.000148},
    {0x4D, "M", "0110011010111", 13, 0.000121},
    {0x4E, "N", "0111011000001", 13, 0.000125},
    {0x4F, "O", "0110011011001", 13, 0.000121},

    {0x50, "P", "0011011111101", 13, 0.000113},
    {0x51, "Q", "0111011000010", 13, 0.000125},
    {0x52, "R", "0011011110000", 13, 0.000105},
    {0x53, "S", "1111000100010", 13, 0.000141},
    {0x54, "T", "0011011110110", 13, 0.000109},
    {0x55, "U", "1111000100000", 13, 0.000141},
    {0x56, "V", "0001111001101", 13, 0.000102},
    {0x57, "W", "1111000100100", 13, 0.000141},
    {0x58, "X", "000111100001", 12, 0.000176},
    {0x59, "Y", "1111000101011", 13, 0.000148},
    {0x5A, "Z", "0111011100101", 13, 0.000137},

    // Продолжение...
    {0x5B, "[", "1111000100001", 13, 0.000141},
    {0x5C, "\\", "1111000101111", 13, 0.000152},
    {0x5D, "]", "1111011000101", 13, 0.000160},
    {0x5E, "^", "0011011111010", 13, 0.000113},
    {0x5F, "_", "0110011011111", 13, 0.000125},

    // Буквы a-z
    {0x60, "`", "0001111001011", 13, 0.000098},
    {0x61, "a", "11110110011100", 14, 0.000082},
    {0x62, "b", "0110011010011", 13, 0.000117},
    {0x63, "c", "1111011001000", 13, 0.000164},
    {0x64, "d", "0011011111100", 13, 0.000113},
    {0x65, "e", "1111011000111", 13, 0.000160},
    {0x66, "f", "0111011001001", 13, 0.000129},
    {0x67, "g", "1111000101100", 13, 0.000148},
    {0x68, "h", "0111011001110", 13, 0.000133},
    {0x69, "i", "0011011111000", 13, 0.000113},
    {0x6A, "j", "0111011000011", 13, 0.000125},
    {0x6B, "k", "0110011010100", 13, 0.000117},
    {0x6C, "l", "0001111001010", 13, 0.000098},
    {0x6D, "m", "000111100000", 12, 0.000172},
    {0x6E, "n", "1111011001011", 13, 0.000168},
    {0x6F, "o", "0111011100001", 13, 0.000133},

    {0x70, "p", "1111000101000", 13, 0.000148},
    {0x71, "q", "0011011110010", 13, 0.000109},
    {0x72, "r", "0111011100110", 13, 0.000137},
    {0x73, "s", "1111011000001", 13, 0.000156},
    {0x74, "t", "0111011001010", 13, 0.000129},
    {0x75, "u", "0110011010001", 13, 0.000117},
    {0x76, "v", "0111011000100", 13, 0.000125},
    {0x77, "w", "1111011001101", 13, 0.000168},
    {0x78, "x", "0011011111111", 13, 0.000113},
    {0x79, "y", "1111000101010", 13, 0.000148},
    {0x7A, "z", "1111000100100", 13, 0.000141},

    {0x7B, "{", "1111000100011", 13, 0.000141},
    {0x7C, "|", "1111000101110", 13, 0.000152},
    {0x7D, "}", "1111000101011", 13, 0.000148},
    {0x7E, "~", "1111000100111", 13, 0.000148},
    {0x7F, "⌂", "1111000100000", 13, 0.000141},

    // Русские буквы и псевдографика CP866 (128-255)
    {0x80, "А", "1111010", 7, 0.010355},
    {0x81, "Б", "00011000", 8, 0.003023},
    {0x82, "В", "011101111", 9, 0.002211},
    {0x83, "Г", "0001110", 7, 0.006156},
    {0x84, "Д", "11110010", 8, 0.004941},
    {0x85, "Е", "000111111", 9, 0.001574},
    {0x86, "Ж", "000010001", 9, 0.001477},
    {0x87, "З", "000111110", 9, 0.001539},
    {0x88, "И", "01110111010", 11, 0.000559},
    {0x89, "Й", "111100011", 9, 0.002590},
    {0x8A, "К", "00001111", 8, 0.003016},
    {0x8B, "Л", "00011001", 8, 0.003023},
    {0x8C, "М", "01100101", 8, 0.003652},
    {0x8D, "Н", "01001101", 8, 0.003418},
    {0x8E, "О", "00001001", 8, 0.002922},
    {0x8F, "П", "11110000", 8, 0.004621},

    {0x90, "Р", "000010000", 9, 0.001438},
    {0x91, "С", "011101101", 9, 0.002129},
    {0x92, "Т", "000111101", 9, 0.001535},
    {0x93, "У", "01100100", 8, 0.003484},
    {0x94, "Ф", "00110110", 8, 0.003348},
    {0x95, "Х", "001101110", 9, 0.001602},
    {0x96, "Ц", "01110111011", 11, 0.000559},
    {0x97, "Ч", "000111100", 9, 0.001535},
    {0x98, "Ш", "000010011", 9, 0.001438},
    {0x99, "Щ", "0001111001", 10, 0.000922},
    {0x9A, "Ъ", "0111011100", 10, 0.000922},
    {0x9B, "Ы", "000010010", 9, 0.001438},
    {0x9C, "Ь", "0100111", 7, 0.006938},
    {0x9D, "Э", "00001000", 8, 0.002922},
    {0x9E, "Ю", "0001111000", 10, 0.000922},
    {0x9F, "Я", "00001110", 8, 0.002984},

    // Псевдографика
    {0xA0, "░", "0101", 4, 0.055051},
    {0xA1, "▒", "11110011", 8, 0.005230},
    {0xA2, "▓", "0010", 4, 0.049977},
    {0xA3, "│", "011001100", 9, 0.001859},
    {0xA4, "└", "010010", 6, 0.013445},
    {0xA5, "┴", "01000", 5, 0.026910},
    {0xA6, "┬", "00111", 5, 0.026867},
    {0xA7, "├", "00010", 5, 0.024012},
    {0xA8, "─", "11011", 5, 0.038797},
    {0xA9, "┼", "0111001", 7, 0.007691},
    {0xAA, "╣", "1111100", 7, 0.010992},
    {0xAB, "║", "00000", 5, 0.023395},
    {0xAC, "╗", "1100", 4, 0.070414},
    {0xAD, "╝", "1111111", 7, 0.011289},
    {0xAE, "╜", "1111101", 7, 0.011027},
    {0xAF, "╛", "0011000", 7, 0.006258},

    // Продолжение псевдографики
    {0xB0, "┐", "0111000", 7, 0.007680},
    {0xB1, "└", "0100110", 6, 0.013445},
    {0xB2, "┴", "0100100", 6, 0.013445},
    {0xB3, "┬", "0011011", 7, 0.006469},
    {0xB4, "├", "0001101", 7, 0.006086},
    {0xB5, "─", "1101011", 7, 0.011027},
    {0xB6, "┼", "01100110", 8, 0.003652},
    {0xB7, "╞", "01001101", 8, 0.003418},
    {0xB8, "╟", "00001001", 8, 0.002922},
    {0xB9, "╠", "11110000", 8, 0.004621},
    {0xBA, "╡", "000010000", 9, 0.001438},
    {0xBB, "╢", "011101101", 9, 0.002129},
    {0xBC, "╣", "000111101", 9, 0.001535},
    {0xBD, "╤", "01100100", 8, 0.003484},
    {0xBE, "╥", "00110110", 8, 0.003348},
    {0xBF, "╦", "001101110", 9, 0.001602},

    // Маленькие русские буквы
    {0xC0, "р", "011111", 6, 0.018594},
    {0xC1, "с", "011110", 6, 0.017047},
    {0xC2, "т", "1111111", 7, 0.011289},
    {0xC3, "у", "01100100", 8, 0.003484},
    {0xC4, "ф", "01001100", 8, 0.003379},
    {0xC5, "х", "0111000", 7, 0.007680},
    {0xC6, "ц", "11110011", 8, 0.005230},
    {0xC7, "ч", "1111101", 7, 0.011027},
    {0xC8, "ш", "0011000", 7, 0.006258},
    {0xC9, "щ", "0111001", 7, 0.007691},
    {0xCA, "ъ", "0100111", 7, 0.006938},
    {0xCB, "ы", "0000101", 7, 0.005898},
    {0xCC, "ь", "0100111", 7, 0.006938},
    {0xCD, "э", "0000110", 7, 0.005965},
    {0xCE, "ю", "01100111", 8, 0.003852},
    {0xCF, "я", "11111100", 8, 0.005508},

    // Продолжение маленьких русских букв
    {0xD0, "а", "11110110011100", 14, 0.000082},
    {0xD1, "б", "0110011010011", 13, 0.000117},
    {0xD2, "в", "1111011001000", 13, 0.000164},
    {0xD3, "г", "0011011111100", 13, 0.000113},
    {0xD4, "д", "1111011000111", 13, 0.000160},
    {0xD5, "е", "0111011001001", 13, 0.000129},
    {0xD6, "ж", "1111000101100", 13, 0.000148},
    {0xD7, "з", "0111011001110", 13, 0.000133},
    {0xD8, "и", "0011011111000", 13, 0.000113},
    {0xD9, "й", "0111011000011", 13, 0.000125},
    {0xDA, "к", "0110011010100", 13, 0.000117},
    {0xDB, "л", "0001111001010", 13, 0.000098},
    {0xDC, "м", "000111100000", 12, 0.000172},
    {0xDD, "н", "1111011001011", 13, 0.000168},
    {0xDE, "о", "0111011100001", 13, 0.000133},
    {0xDF, "п", "1111000101000", 13, 0.000148},

    // Продолжение
    {0xE0, "р", "011111", 6, 0.018594},
    {0xE1, "с", "011110", 6, 0.017047},
    {0xE2, "т", "1111111", 7, 0.011289},
    {0xE3, "у", "01100100", 8, 0.003484},
    {0xE4, "ф", "01001100", 8, 0.003379},
    {0xE5, "х", "0111000", 7, 0.007680},
    {0xE6, "ц", "11110011", 8, 0.005230},
    {0xE7, "ч", "1111101", 7, 0.011027},
    {0xE8, "ш", "0011000", 7, 0.006258},
    {0xE9, "щ", "0111001", 7, 0.007691},
    {0xEA, "ъ", "0100111", 7, 0.006938},
    {0xEB, "ы", "0000101", 7, 0.005898},
    {0xEC, "ь", "0100111", 7, 0.006938},
    {0xED, "э", "0000110", 7, 0.005965},
    {0xEE, "ю", "01100111", 8, 0.003852},
    {0xEF, "я", "11111100", 8, 0.005508},

    // Остальные символы
    {0xF0, "≡", "11111101", 8, 0.005508},
    {0xF1, "±", "01111111", 8, 0.003852},
    {0xF2, "≥", "00111111", 8, 0.001996},
    {0xF3, "≤", "00011111", 8, 0.001996},
    {0xF4, "⌠", "00001111", 8, 0.001996},
    {0xF5, "⌡", "00000111", 8, 0.001996},
    {0xF6, "÷", "00000011", 8, 0.001996},
    {0xF7, "≈", "00000001", 8, 0.001996},
    {0xF8, "°", "00000000", 8, 0.001996},
    {0xF9, "·", "10000000", 8, 0.001996},
    {0xFA, "·", "11000000", 8, 0.001996},
    {0xFB, "√", "11100000", 8, 0.001996},
    {0xFC, "ⁿ", "11110000", 8, 0.001996},
    {0xFD, "²", "11111000", 8, 0.001996},
    {0xFE, "■", "11111100", 8, 0.001996},
    {0xFF, " ", "11111110", 8, 0.001996}  // Неразрывный пробел
};

const int CP866_ALPHABET_SIZE =
    sizeof(CP866_ALPHABET) / sizeof(CP866_ALPHABET[0]);

// Заменяем существующие функции на эту единую функцию
const char* getSymbolFromAlphabet(unsigned short hexCode)
{
    // Ищем в вашем алфавите
    for (int i = 0; i < CP866_ALPHABET_SIZE; i++)
    {
        if (CP866_ALPHABET[i].hexCode == hexCode)
        {
            return CP866_ALPHABET[i].graphicDisplay;
        }
    }

    // Статический буфер для символов, не найденных в алфавите
    static char buffer[20];

    // Базовые символы
    if (hexCode == 0x20)
        return " ";
    if (hexCode == 0x0A)
        return "\\n";
    if (hexCode == 0x0D)
        return "\\r";
    if (hexCode == 0x09)
        return "\\t";
    if (hexCode == 0x00)
        return "[NULL]";

    // Печатаемые ASCII
    if (hexCode >= 32 && hexCode <= 126)
    {
        buffer[0] = (char)hexCode;
        buffer[1] = '\0';
        return buffer;
    }

    // Для остальных - показываем код
    sprintf(buffer, "0x%02X", hexCode);
    return buffer;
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

// ИЗМЕНЕНИЕ: переименовали структуру, чтобы избежать конфликта
typedef struct MyQueue
{
    record3 data;
    MyQueue* next;
    MyQueue* prev;
} MyQueue;

// ИЗМЕНЕНИЕ: исправлены объявления функций для использования MyQueue
void add_queue(MyQueue** head, MyQueue** tail, record3* value)
{
    MyQueue* p = (MyQueue*)malloc(sizeof(MyQueue));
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

// ИЗМЕНЕНИЕ: исправлен тип параметра
int length_queue(MyQueue* head)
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

// ИЗМЕНЕНИЕ: исправлены типы параметров
void print_queue(MyQueue* head_main, MyQueue* tail_main, MyQueue* head, int* k)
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

    MyQueue* current_page_start = head_main;

    while (flag_for_cycle)
    {
        cout << endl;
        cout << "\n";
        table();

        MyQueue* temp = current_page_start;
        int items_printed = 0;

        for (int j = 0; j < 20 && temp != NULL; j++)
        {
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
    // ИЗМЕНЕНИЕ: убраны неиспользуемые параметры
    (void)A;
    (void)B;
    (void)pozition;
    // Пустая функция, но теперь без предупреждений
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

// ИЗМЕНЕНИЕ: исправлен тип возвращаемого значения
MyQueue* binary_search2(record3** A, int size, char* x)
{
    MyQueue* result_head = NULL;
    MyQueue* result_tail = NULL;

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

Vertex* findLeftmost(Vertex* node)
{
    while (node != NULL && node->left != NULL)
    {
        node = node->left;
    }
    return node;
}

Vertex* findNextNode(Vertex* node)
{
    if (node == NULL)
        return NULL;

    if (node->right != NULL)
    {
        return findLeftmost(node->right);
    }

    return NULL;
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

// ИЗМЕНЕНИЕ: исправлен тип параметра
WeightedRecord* calculateSurnameWeights(MyQueue* head, int& count)
{
    if (head == NULL)
    {
        count = 0;
        return NULL;
    }

    std::unordered_map<std::string, int> surnameFrequency;
    MyQueue* current = head;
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

typedef struct TreeIterator
{
    Vertex* current;
    Vertex* stack[100];
    int stack_size;
    int items_printed;
} TreeIterator;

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

// ИЗМЕНЕНИЕ: исправлен тип параметра
void printSurnameStatistics(MyQueue* head)
{
    if (head == NULL)
        return;

    std::unordered_map<std::string, int> surnameStats;
    MyQueue* current = head;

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

// ИЗМЕНЕНИЕ: исправлены типы параметров
void searchBySurnamePrefix(Vertex* p, const char* prefix, MyQueue** result_head,
                           MyQueue** result_tail, int* found_count)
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

    MyQueue* search_results = NULL;
    MyQueue* search_tail = NULL;
    int found_count = 0;

    searchBySurnamePrefix(tree_root, prefix, &search_results, &search_tail,
                          &found_count);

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
        MyQueue* current = search_results;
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
            MyQueue* next = current->next;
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

// ИЗМЕНЕНИЕ: добавлены недостающие функции Up и Down
int Up(vector<double>& P, int n, double q)
{
    int j = n - 2;
    for (int i = n - 2; i >= 0; i--)
    {
        if (P[i] <= q)
        {
            if (i > 0)
            {
                P[i + 1] = P[i];
            }
        }
        else
        {
            j = i + 1;
            break;
        }
    }
    P[j] = q;
    return j;
}

void Down(vector<vector<int>>& C, vector<int>& L, int n, int j)
{
    vector<int> S = C[j];
    int L_val = L[j];

    for (int i = j; i < n - 1; i++)
    {
        C[i] = C[i + 1];
        L[i] = L[i + 1];
    }

    C[n - 1] = S;
    C[n] = S;

    C[n - 1].push_back(0);
    C[n].push_back(1);

    L[n - 1] = L_val + 1;
    L[n] = L_val + 1;
}

// Функция для расчета энтропии
double calculateEntropy(const vector<double>& probabilities)
{
    double entropy = 0.0;
    for (double p : probabilities)
    {
        if (p > 0)
        {
            entropy -= p * (log(p) / log(2.0));
        }
    }
    return entropy;
}

// Функция для проверки неравенства Крафта
bool checkKraftInequality(const vector<int>& codeLengths)
{
    double kraftSum = 0.0;
    for (int length : codeLengths)
    {
        kraftSum += pow(2.0, -double(length));
    }
    return kraftSum <= 1.0 + 1e-10;
}

// Функция для расчета средней длины кодового слова
double calculateAverageLength(const vector<string>& codes,
                              const vector<double>& probabilities)
{
    if (codes.size() != probabilities.size() || codes.empty())
    {
        return 0.0;
    }

    double avgLength = 0.0;
    for (size_t i = 0; i < codes.size(); i++)
    {
        avgLength += probabilities[i] * codes[i].length();
    }
    return avgLength;
}

// Функция для расчета избыточности
double calculateRedundancy(double avgLength, double entropy)
{
    return avgLength - entropy;
}

// Структура для узла Хаффмана
struct HuffmanNode
{
    int symbolIndex;
    double probability;
    HuffmanNode* left;
    HuffmanNode* right;
    bool isLeaf;

    HuffmanNode(int idx, double prob)
        : symbolIndex(idx),
          probability(prob),
          left(nullptr),
          right(nullptr),
          isLeaf(true)
    {
    }

    HuffmanNode(HuffmanNode* l, HuffmanNode* r)
        : symbolIndex(-1),
          probability(l->probability + r->probability),
          left(l),
          right(r),
          isLeaf(false)
    {
    }
};

// Компаратор для приоритетной очереди
struct CompareNodes
{
    bool operator()(HuffmanNode* a, HuffmanNode* b)
    {
        return a->probability > b->probability;
    }
};

// Корректный алгоритм Хаффмана
void buildCorrectHuffmanCodes(vector<unsigned char>& symbols,
                              vector<double>& probabilities,
                              vector<string>& codes, vector<int>& lengths)
{
    int n = symbols.size();
    if (n == 0)
        return;

    // Создаем листовые узлы
    vector<HuffmanNode*> nodes;
    for (int i = 0; i < n; i++)
    {
        nodes.push_back(new HuffmanNode(i, probabilities[i]));
    }

    // Создаем приоритетную очередь
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, CompareNodes> pq;
    for (auto node : nodes)
    {
        pq.push(node);
    }

    // Строим дерево Хаффмана
    while (pq.size() > 1)
    {
        // Извлекаем два узла с наименьшей вероятностью
        HuffmanNode* left = pq.top();
        pq.pop();
        HuffmanNode* right = pq.top();
        pq.pop();

        // Создаем новый родительский узел
        HuffmanNode* parent = new HuffmanNode(left, right);
        pq.push(parent);
    }

    // Получаем корень дерева
    HuffmanNode* root = pq.top();

    // Рекурсивно генерируем коды
    codes.resize(n);
    lengths.resize(n);

    function<void(HuffmanNode*, string)> generateCodes =
        [&](HuffmanNode* node, string code)
    {
        if (!node)
            return;

        if (node->isLeaf && node->symbolIndex != -1)
        {
            codes[node->symbolIndex] = code;
            lengths[node->symbolIndex] = code.length();
            return;
        }

        generateCodes(node->left, code + "0");
        generateCodes(node->right, code + "1");
    };

    generateCodes(root, "");

    // Очищаем память
    function<void(HuffmanNode*)> deleteTree = [&](HuffmanNode* node)
    {
        if (!node)
            return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    };
    deleteTree(root);
}

// Просто используем ваш алфавит для отображения
const char* getAlphabetSymbol(unsigned short hexCode)
{
    // Ищем символ в вашем алфавите
    for (int i = 0; i < CP866_ALPHABET_SIZE; i++)
    {
        if (CP866_ALPHABET[i].hexCode == hexCode)
        {
            return CP866_ALPHABET[i].graphicDisplay;
        }
    }

    // Если не нашли в алфавите, возвращаем стандартные
    static char buffer[10];
    if (hexCode == 0x20)
        return " ";  // пробел
    if (hexCode == 0x0A)
        return "\\n";  // новая строка
    if (hexCode == 0x0D)
        return "\\r";  // возврат каретки
    if (hexCode == 0x09)
        return "\\t";  // табуляция
    if (hexCode == 0x00)
        return "NULL";  // нулевой символ

    // Если это печатаемый ASCII символ
    if (hexCode >= 32 && hexCode <= 126)
    {
        buffer[0] = (char)hexCode;
        buffer[1] = '\0';
        return buffer;
    }

    // Если не нашли нигде - показываем код
    sprintf(buffer, "0x%02X", hexCode);
    return buffer;
}

// Функция для анализа символов напрямую из файла и построения кода Хаффмана
// Заменяем существующую функцию analyzeAndBuildHuffmanFromFile на эту
// расширенную версию
void analyzeAndBuildHuffmanFromFile(const char* filename)
{
    system("cls");
    system("chcp 866 > nul");  // Устанавливаем CP866

    FILE* file = fopen(filename, "rb");
    if (!file)
    {
        std::string error_msg = "Ошибка открытия файла: " + string(filename);
        std::string converted_error = utf8_to_cp866(error_msg);
        cout << converted_error << endl;
        getch();
        return;
    }

    // Анализ ВСЕХ байтов для получения точной частоты
    unordered_map<unsigned char, int> charFrequency;
    int totalChars = 0;

    std::string msg =
        "Анализирую все байты в файле " + string(filename) + "...";
    std::string converted_msg = utf8_to_cp866(msg);
    cout << converted_msg << endl;

    // Читаем файл до конца (EOF) - ВСЕ байты
    int c;
    while ((c = fgetc(file)) != EOF)
    {
        unsigned char ch = (unsigned char)c;
        charFrequency[ch]++;
        totalChars++;
    }

    fclose(file);

    if (totalChars == 0)
    {
        std::string empty_msg = "Файл пустой или не содержит символов!";
        std::string converted_empty = utf8_to_cp866(empty_msg);
        cout << converted_empty << endl;
        getch();
        return;
    }

    std::string stats_msg = "Проанализировано байт: " + to_string(totalChars);
    std::string converted_stats = utf8_to_cp866(stats_msg);
    cout << converted_stats << endl;

    stats_msg = "Уникальных байт: " + to_string(charFrequency.size());
    converted_stats = utf8_to_cp866(stats_msg);
    cout << converted_stats << "\n\n";

    // Преобразуем в вероятности и сортируем по убыванию
    vector<pair<unsigned char, double>> charProbs;
    for (const auto& pair : charFrequency)
    {
        if (pair.second > 0)
        {
            charProbs.push_back({pair.first, (double)pair.second / totalChars});
        }
    }

    // Сортируем по убыванию вероятности
    sort(charProbs.begin(), charProbs.end(),
         [](const pair<unsigned char, double>& a,
            const pair<unsigned char, double>& b)
         { return a.second > b.second; });

    // Используем ВСЕ символы для построения кода
    int n = charProbs.size();

    if (n < 2)
    {
        std::string error_msg =
            "Недостаточно уникальных символов для построения кода Хаффмана!";
        std::string converted_error = utf8_to_cp866(error_msg);
        cout << converted_error << endl;
        getch();
        return;
    }

    // Подготовка данных для алгоритма Хаффмана
    vector<double> probabilities(n);
    vector<unsigned char> symbols(n);

    for (int i = 0; i < n; i++)
    {
        symbols[i] = charProbs[i].first;
        probabilities[i] = charProbs[i].second;
    }

    // Строим коды Хаффмана КОРРЕКТНЫМ алгоритмом
    vector<string> huffmanCodes;
    vector<int> codeLengths;

    buildCorrectHuffmanCodes(symbols, probabilities, huffmanCodes, codeLengths);

    // Рассчитываем метрики
    double entropy = 0.0;
    for (double p : probabilities)
    {
        if (p > 0)
        {
            entropy -= p * (log(p) / log(2.0));  // log2(p)
        }
    }

    // ПРАВИЛЬНЫЙ расчет средней длины кодового слова
    double avgLength = 0.0;
    for (int i = 0; i < n; i++)
    {
        avgLength += probabilities[i] * codeLengths[i];
    }

    // Проверяем неравенство Крафта
    double kraftSum = 0.0;
    for (int length : codeLengths)
    {
        kraftSum += pow(2.0, -double(length));
    }
    // bool kraftOk = (kraftSum <= 1.0 + 1e-10);
    // printf("%lf", kraftSum);
    double kraftOk = kraftSum;
    // Избыточность = средняя длина - энтропия
    double redundancy = avgLength - entropy;

    // Выводим таблицу с кодами Хаффмана
    std::string header = "Код Хаффмана (" + to_string(n) + " символов)";
    std::string converted_header = utf8_to_cp866(header);
    cout << "\n" << converted_header << endl;

    // Верхняя граница таблицы
    std::string table_top =
        "======================================================================"
        "==============================";
    cout << table_top << endl;

    // Заголовок таблицы с нумерацией
    std::string table_bar =
        "| #  | Символ       | Вероятность | Кодовое слово   | Длина |";
    std::string converted_table_bar = utf8_to_cp866(table_bar);

    cout << converted_table_bar << endl;
    cout << "=================================================================="
            "=================================="
         << endl;

    // Выводим все символы с нумерацией
    for (int i = 0; i < n; i++)
    {
        // Получаем символ для отображения
        const char* display = getSymbolFromAlphabet(symbols[i]);
        std::string converted_symbol = utf8_to_cp866(display);

        // Используем cout для корректного отображения
        cout << "| " << setw(3) << left << i + 1 << "| " << setw(13) << left
             << converted_symbol << " | " << setw(11) << fixed
             << setprecision(6) << probabilities[i] << " | " << setw(15) << left
             << huffmanCodes[i] << " | " << setw(5) << left << codeLengths[i]
             << " |" << endl;
    }

    // Нижняя граница таблицы
    std::string table_top2 =
        "============================================================";
    cout << table_top2 << endl;
    double prob = 0;
    for (int i = 0; i < 166; i++)
    {
        prob += probabilities[i];
    }
    std::string proba = "\nСумма вероятностей : ";
    std::string converted_proba = utf8_to_cp866(proba);

    cout << converted_proba << prob << endl;
    // Выводим вторую таблицу с метриками
    cout << "\n";
    std::string table2_top =
        "===================================================================";
    cout << table2_top << endl;

    std::string table2_header =
        "| Неравенство Крафта |  Энтропия | Средняя длина  | Избыточность  |";
    std::string converted_table2_header = utf8_to_cp866(table2_header);
    cout << converted_table2_header << endl;

    cout << table2_top << endl;

    // Форматируем вывод значений

    cout << "| " << setw(18) << left << kraftOk << " | " << setw(9) << fixed
         << setprecision(6) << entropy << " | " << setw(14) << fixed
         << setprecision(6) << avgLength << " | " << setw(13) << fixed
         << setprecision(6) << redundancy << " |" << endl;

    cout << table2_top << "\n\n";

    // Выводим подробную статистику
    std::string stats_header = "Статистика:";
    std::string converted_stats_header = utf8_to_cp866(stats_header);
    cout << converted_stats_header << endl;

    std::string word = "Всего байт в файле: ";
    std::string converted_word = utf8_to_cp866(word);

    cout << converted_word << totalChars << endl;
    word = "Уникальных байт: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << n << endl;
    word = "Энтропия: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << fixed << setprecision(6) << entropy;
    word = " бит/символ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << endl;
    word = "Средняя длина кода: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << fixed << setprecision(6) << avgLength;
    word = " бит/символ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << endl;
    word = "Избыточность: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << fixed << setprecision(6) << redundancy;
    word = " бит/символ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << endl;
    word = "Сумма Крафта: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << fixed << setprecision(10) << kraftSum << endl;

    cout << endl;

    // Эффективность кодирования
    if (avgLength > 0)
    {
        word = "Эффективность кодирования: ";
        converted_word = utf8_to_cp866(word);
        double efficiency = (entropy / avgLength) * 100.0;
        cout << converted_word << fixed << setprecision(2) << efficiency << "%"
             << endl;
    }

    word = "\nРаспределение длин кодов:";
    converted_word = utf8_to_cp866(word);
    // Статистика по длинам кодов
    cout << converted_word << endl;
    unordered_map<int, int> lengthDistribution;
    int maxLen = 0, minLen = INT_MAX;

    for (int len : codeLengths)
    {
        lengthDistribution[len]++;
        if (len > maxLen)
            maxLen = len;
        if (len < minLen)
            minLen = len;
    }

    word = "Минимальная длина: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << minLen << endl;
    word = "Максимальная длина: ";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << maxLen << endl;

    for (int len = minLen; len <= maxLen; len++)
    {
        if (lengthDistribution.count(len))
        {
            word = "  Длина ";
            converted_word = utf8_to_cp866(word);
            cout << converted_word << len << ": " << lengthDistribution[len];
            word = " символов (";
            converted_word = utf8_to_cp866(word);
            cout << converted_word << fixed << setprecision(1)
                 << (double)lengthDistribution[len] / n * 100.0 << "%)" << endl;
        }
    }

    // Показываем пример закодированного текста
    word = "\nПример закодированных данных (первые 20 байт файла):";
    converted_word = utf8_to_cp866(word);
    cout << converted_word << endl;

    file = fopen(filename, "rb");
    if (file)
    {
        word = "Закодированный текст: ";
        converted_word = utf8_to_cp866(word);
        cout << converted_word;
        int charsToShow = 20;
        for (int i = 0; i < charsToShow; i++)
        {
            int c = fgetc(file);
            if (c == EOF)
                break;

            unsigned char ch = (unsigned char)c;
            // Находим код для этого символа
            for (int j = 0; j < n; j++)
            {
                if (symbols[j] == ch)
                {
                    cout << huffmanCodes[j] << " ";
                    break;
                }
            }
        }
        fclose(file);
        cout << endl;
    }

    // ============================================================
    // НОВАЯ ЧАСТЬ: Кодирование файла и анализ сжатия
    // ============================================================
    cout << "\n\n";
    std::string section_header = "КОДИРОВАНИЕ ФАЙЛА И АНАЛИЗ СЖАТИЯ";
    std::string converted_section_header = utf8_to_cp866(section_header);
    cout << converted_section_header << endl;

    std::string separator = "======================================";
    cout << separator << "\n\n";

    std::string words = "КОДИРОВАНИЕ ФАЙЛА И АНАЛИЗ СЖАТИЯ";
    std::string converted_words = utf8_to_cp866(words);

    // Спрашиваем пользователя, хочет ли он закодировать файл
    cout << filename;
    words = " с использованием построенного кода Хаффмана? (y/n): ";
    converted_words = utf8_to_cp866(words);
    cout << converted_words;
    int choice = getch();
    cout << (char)choice << "\n\n";

    if (choice == 'y' || choice == 'Y')
    {
        const char* encodedFilename = "testBase4cod.txt";
        const char* decodedFilename = "testBase4decoded.dat";

        // 1. Кодируем файл
        words = "1. Кодирование файла...";
        converted_words = utf8_to_cp866(words);
        cout << converted_words << endl;

        FILE* inputFile = fopen(filename, "rb");
        FILE* outputFile = fopen(encodedFilename, "wb");

        if (!inputFile || !outputFile)
        {
            words = "Ошибка открытия файлов!";
            converted_words = utf8_to_cp866(words);
            cout << converted_words << endl;
            if (inputFile)
                fclose(inputFile);
            if (outputFile)
                fclose(outputFile);
        }
        else
        {
            // Создаем таблицу быстрого поиска кодов
            unordered_map<unsigned char, string> codeMap;
            for (size_t i = 0; i < symbols.size(); i++)
            {
                codeMap[symbols[i]] = huffmanCodes[i];
            }

            int encodedChars = 0;
            int encodedBits = 0;
            string currentByte = "";
            int outputBytes = 0;

            // Кодируем файл
            int c;
            while ((c = fgetc(inputFile)) != EOF)
            {
                unsigned char ch = (unsigned char)c;
                encodedChars++;

                if (codeMap.find(ch) != codeMap.end())
                {
                    string code = codeMap[ch];
                    encodedBits += code.length();

                    // Добавляем код к текущему байту
                    currentByte += code;

                    // Записываем полные байты в выходной файл
                    while (currentByte.length() >= 8)
                    {
                        unsigned char outputByte = 0;
                        for (int i = 0; i < 8; i++)
                        {
                            outputByte =
                                (outputByte << 1) | (currentByte[i] - '0');
                        }
                        fputc(outputByte, outputFile);
                        outputBytes++;
                        currentByte = currentByte.substr(8);
                    }
                }
            }

            // Обрабатываем оставшиеся биты
            if (!currentByte.empty())
            {
                while (currentByte.length() < 8)
                {
                    currentByte += '0';
                    encodedBits++;
                }

                unsigned char outputByte = 0;
                for (int i = 0; i < 8; i++)
                {
                    outputByte = (outputByte << 1) | (currentByte[i] - '0');
                }
                fputc(outputByte, outputFile);
                outputBytes++;
            }

            fclose(inputFile);
            fclose(outputFile);

            words = "2. Проверка корректности кодирования...";
            converted_words = utf8_to_cp866(words);
            cout << converted_words << endl;

            // Создаем дерево для декодирования
            struct DecodeNode
            {
                unsigned char symbol;
                bool isLeaf;
                DecodeNode* zero;
                DecodeNode* one;

                DecodeNode()
                    : symbol(0), isLeaf(false), zero(nullptr), one(nullptr)
                {
                }
            };

            DecodeNode* root = new DecodeNode();

            // Строим дерево декодирования
            for (size_t i = 0; i < huffmanCodes.size(); i++)
            {
                DecodeNode* currentNode = root;
                const string& code = huffmanCodes[i];

                for (char bit : code)
                {
                    if (bit == '0')
                    {
                        if (!currentNode->zero)
                            currentNode->zero = new DecodeNode();
                        currentNode = currentNode->zero;
                    }
                    else
                    {
                        if (!currentNode->one)
                            currentNode->one = new DecodeNode();
                        currentNode = currentNode->one;
                    }
                }

                currentNode->isLeaf = true;
                currentNode->symbol = symbols[i];
            }

            // Декодируем файл
            inputFile = fopen(encodedFilename, "rb");
            outputFile = fopen(decodedFilename, "wb");

            if (inputFile && outputFile)
            {
                string bitBuffer = "";
                int decodedChars = 0;

                int c;
                while ((c = fgetc(inputFile)) != EOF)
                {
                    unsigned char byte = (unsigned char)c;

                    for (int i = 7; i >= 0; i--)
                    {
                        bitBuffer += ((byte >> i) & 1) ? '1' : '0';

                        DecodeNode* currentNode = root;
                        for (size_t j = 0; j < bitBuffer.length(); j++)
                        {
                            if (bitBuffer[j] == '0')
                                currentNode = currentNode->zero;
                            else
                                currentNode = currentNode->one;

                            if (!currentNode)
                                break;

                            if (currentNode->isLeaf)
                            {
                                fputc(currentNode->symbol, outputFile);
                                decodedChars++;
                                bitBuffer = bitBuffer.substr(j + 1);
                                currentNode = root;
                                j = -1;
                            }
                        }
                    }
                }

                fclose(inputFile);
                fclose(outputFile);

                // Очищаем дерево
                function<void(DecodeNode*)> deleteTree = [&](DecodeNode* node)
                {
                    if (!node)
                        return;
                    deleteTree(node->zero);
                    deleteTree(node->one);
                    delete node;
                };
                deleteTree(root);

                words = "3. Сравнение файлов...";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;

                bool filesIdentical = true;
                FILE* origFile = fopen(filename, "rb");
                FILE* decFile = fopen(decodedFilename, "rb");

                if (origFile && decFile)
                {
                    int c1, c2;
                    while (true)
                    {
                        c1 = fgetc(origFile);
                        c2 = fgetc(decFile);

                        if (c1 != c2)
                        {
                            filesIdentical = false;
                            break;
                        }

                        if (c1 == EOF || c2 == EOF)
                            break;
                    }

                    fclose(origFile);
                    fclose(decFile);

                    // Удаляем временный декодированный файл
                    remove(decodedFilename);
                }

                // 4. Вычисляем статистику сжатия

                words = "\n4. Результаты кодирования:";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;
                cout << "   -----------------------" << endl;

                double originalSize = totalChars;
                double encodedSize = outputBytes;
                double compressionRatio =
                    (1.0 - encodedSize / originalSize) * 100.0;
                double bitsPerSymbol = (encodedSize * 8.0) / totalChars;

                words = "   Исходный файл: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << filename << endl;

                words = "   Закодированный файл: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << encodedFilename << endl;

                words = "   Размер исходного файла: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed;

                words = " байт";
                converted_words = utf8_to_cp866(words);
                cout << setprecision(0) << originalSize << converted_words
                     << endl;

                words = "   Размер закодированного файла: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << outputBytes;

                words = " байт";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;

                words = "   Коэффициент сжатия: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << compressionRatio << "%" << endl;

                words = "   Бит на символ: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(4)
                     << bitsPerSymbol << endl;

                words = "   Теоретический предел (энтропия): ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed;

                words = " бит/символ";
                converted_words = utf8_to_cp866(words);
                cout << setprecision(4) << entropy << converted_words << endl;

                words = "   Эффективность: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << (entropy / bitsPerSymbol) * 100.0 << "%" << endl;

                words = "   Степень сжатия: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << originalSize / encodedSize << ":1" << endl;

                if (filesIdentical)
                {
                    words = "   ✓ Кодирование выполнено корректно!";
                    converted_words = utf8_to_cp866(words);
                    cout << converted_words << endl;
                }
                else
                {
                    words = "   ✗ Ошибка кодирования! Файлы отличаются.";
                    converted_words = utf8_to_cp866(words);
                    cout << converted_words << endl;
                }

                // 5. Сравнение с равномерным кодированием
                words = "\n5. Сравнение с равномерным кодированием:";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;
                cout << "   -------------------------------------" << endl;
                int uniformBits = (int)ceil(log2(n));
                double uniformSize = totalChars * uniformBits / 8.0;
                double huffmanGain = (1.0 - encodedSize / uniformSize) * 100.0;

                words = "   Равномерное кодирование: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << uniformBits;

                words = " бит/символ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;

                words = "   Размер при равномерном кодировании: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed;

                words = " байт";
                converted_words = utf8_to_cp866(words);
                cout << setprecision(0) << uniformSize << converted_words
                     << endl;

                words = "   Кодирование Хаффмана: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(4);

                words = " бит/символ";
                converted_words = utf8_to_cp866(words);
                cout << bitsPerSymbol << converted_words << endl;

                words = "   Выигрыш Хаффмана: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << huffmanGain << "%" << endl;

                // 6. Оценка экономии
                words = "\n6. Оценка экономии:";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;
                cout << "   -----------------" << endl;
                double bytesSaved = originalSize - encodedSize;
                double percentSaved = (bytesSaved / originalSize) * 100.0;

                words = "   Сэкономлено байт: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(0)
                     << bytesSaved << endl;

                words = "   Процент экономии: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << percentSaved << "%" << endl;

                words = "   Отношение размеров: 1:";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(2)
                     << originalSize / encodedSize << endl;

                // 7. Дополнительная информация

                words = "\n7. Дополнительная информация:";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << endl;
                cout << "   --------------------------" << endl;

                words = "   Всего символов: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << totalChars << endl;

                words = "   Уникальных символов: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << n << endl;

                words = "   Средняя длина кода Хаффмана: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed;

                words = " бит";
                converted_words = utf8_to_cp866(words);
                cout << setprecision(4) << avgLength << converted_words << endl;

                words = "   Избыточность кода: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(4);

                words = " бит/символ";
                converted_words = utf8_to_cp866(words);
                cout << redundancy << converted_words << endl;

                words = "   Сумма Крафта: ";
                converted_words = utf8_to_cp866(words);
                cout << converted_words << fixed << setprecision(10) << kraftSum
                     << endl;
            }
        }
    }
    else
    {
        words = "Кодирование файла отменено.";
        converted_words = utf8_to_cp866(words);
        cout << converted_words << endl;
    }

    std::string press_any = "\n\nНажмите любую клавишу для продолжения...";
    std::string converted_press_any = utf8_to_cp866(press_any);
    cout << converted_press_any << endl;
    getch();
}
// Функция для проверки наличия всех символов ASCII
void checkAllPossibleSymbols()
{
    system("cls");

    printf(
        "Проверка наличия всех символов ASCII (0-255) в файле "
        "testBase4.dat:\n");
    printf(
        "=================================================================="
        "\n\n");

    // Создаем массив для проверки
    bool hasSymbol[256] = {false};

    FILE* file = fopen("testBase4.dat", "rb");
    if (!file)
    {
        std::string error = "Ошибка открытия файла testBase4.dat!";
        std::string converted = utf8_to_cp866(error);
        printf("%s\n", converted.c_str());
        getch();
        return;
    }

    int c;
    int totalBytes = 0;
    while ((c = fgetc(file)) != EOF)
    {
        if (c >= 0 && c < 256)
        {
            hasSymbol[c] = true;
        }
        totalBytes++;
    }
    fclose(file);

    // Считаем сколько символов есть
    int count = 0;
    printf("Найденные символы (0-255):\n");
    printf("===========================\n");

    for (int i = 0; i < 256; i++)
    {
        if (hasSymbol[i])
        {
            count++;

            // Форматируем имя символа
            string symbolName;
            if (i == ' ')
            {
                symbolName = "[space]";
            }
            else if (i == '\n')
            {
                symbolName = "\\n";
            }
            else if (i == '\t')
            {
                symbolName = "\\t";
            }
            else if (i == '\r')
            {
                symbolName = "\\r";
            }
            else if (i >= 32 && i <= 126)
            {
                symbolName = string(1, (char)i);
            }
            else
            {
                char hex[10];
                sprintf(hex, "0x%02X", i);
                symbolName = hex;
            }

            printf("%3d: 0x%02X - %-10s", i, i, symbolName.c_str());

            // Выводим по 4 символа в строку для компактности
            if (count % 4 == 0)
                printf("\n");
        }
    }

    printf("\n\nСтатистика:\n");
    printf("===========\n");
    printf("Всего байт в файле: %d\n", totalBytes);
    printf("Уникальных символов ASCII: %d/256\n", count);
    printf("Отсутствует символов: %d\n", 256 - count);
    printf("Процент использования алфавита: %.1f%%\n",
           (double)count / 256 * 100);

    // Показываем какие символы отсутствуют
    printf("\nОтсутствующие символы (первые 20):\n");
    int missingCount = 0;
    for (int i = 0; i < 256 && missingCount < 20; i++)
    {
        if (!hasSymbol[i])
        {
            string symbolName;
            if (i >= 32 && i <= 126)
            {
                symbolName = string(1, (char)i);
                printf("0x%02X (%c)  ", i, (char)i);
            }
            else
            {
                printf("0x%02X  ", i);
            }
            missingCount++;
            if (missingCount % 8 == 0)
                printf("\n");
        }
    }

    // Анализ групп символов
    printf("\n\nАнализ по группам символов:\n");
    printf("============================\n");

    int controlChars = 0;
    int printableChars = 0;
    int extendedChars = 0;

    for (int i = 0; i < 256; i++)
    {
        if (hasSymbol[i])
        {
            if (i <= 0x1F)
                controlChars++;
            else if (i <= 0x7E)
                printableChars++;
            else
                extendedChars++;
        }
    }

    printf("Управляющие символы (0x00-0x1F): %d/32\n", controlChars);
    printf("Печатаемые символы ASCII (0x20-0x7E): %d/95\n", printableChars);
    printf("Расширенные символы (0x7F-0xFF): %d/129\n", extendedChars);

    std::string press_any = "\n\nНажмите любую клавишу для продолжения...";
    std::string converted = utf8_to_cp866(press_any);
    printf("%s\n", converted.c_str());
    getch();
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
            "7 - Анализ файла и построение кода Хаффмана\n"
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

                // ИЗМЕНЕНИЕ: исправлен тип
                MyQueue* search_results =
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

                    // ИЗМЕНЕНИЕ: исправлен тип
                    MyQueue* current = search_results;
                    for (int i = 0; i < result_count && current != NULL; i++)
                    {
                        temp_array[i] = &(current->data);
                        current = current->next;
                    }

                    heapSort_for_array_point(temp_array, result_count);

                    // ИЗМЕНЕНИЕ: исправлены типы
                    MyQueue* sorted_head = NULL;
                    MyQueue* sorted_tail = NULL;
                    for (int i = 0; i < result_count; i++)
                    {
                        add_queue(&sorted_head, &sorted_tail, temp_array[i]);
                    }

                    delete[] temp_array;

                    current = search_results;
                    while (current != NULL)
                    {
                        // ИЗМЕНЕНИЕ: исправлен тип
                        MyQueue* next = current->next;
                        free(current);
                        current = next;
                    }

                    int count_for_table = 0;
                    print_queue(sorted_head, sorted_tail, sorted_head,
                                &count_for_table);

                    current = sorted_head;
                    while (current != NULL)
                    {
                        // ИЗМЕНЕНИЕ: исправлен тип
                        MyQueue* next = current->next;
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

                // ИЗМЕНЕНИЕ: исправлен тип
                MyQueue* search_results =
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

                    // ИЗМЕНЕНИЕ: исправлен тип
                    MyQueue* temp = search_results;
                    while (temp != NULL)
                    {
                        // ИЗМЕНЕНИЕ: исправлен тип
                        MyQueue* next = temp->next;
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
            case '7':  // НОВАЯ ОПЦИЯ - Кодирование Хаффмана
            {
                system("cls");
                std::string msg =
                    "Выполняю анализ файла testBase4.dat и построение кода "
                    "Хаффмана...";
                std::string converted_msg = utf8_to_cp866(msg);
                printf("%s\n\n", converted_msg.c_str());

                analyzeAndBuildHuffmanFromFile("testBase4.dat");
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
    SetConsoleOutputCP(866);
    SetConsoleCP(866);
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
    record3* mas3 = new record3[4000];

    char* B = (char*)malloc(3 * sizeof(char));
    int* index_search = (int*)calloc(1000, sizeof(int));

    int* index_array_int = new int[4000];

    int i = 0;
    // ИЗМЕНЕНИЕ: убраны неиспользуемые переменные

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
    // ИЗМЕНЕНИЕ: убраны неиспользуемые переменные
    heapSort(mas3, index_array_int, 4000);
    heapSort_for_array_point(index_array_point, 4000);
    menu(mas3, index_array_point, index_array_int, B, index_search);

    delete[] mas3;
    delete[] index_array_int;
    delete[] index_array_point;
    free(B);
    free(index_search);
    return 0;
}