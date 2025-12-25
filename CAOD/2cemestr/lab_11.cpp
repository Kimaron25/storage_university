#include <windows.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

double checkKraftInequality(const vector<int>& codeLengths) {
  double kraft_sum = 0.0;
  for (int length : codeLengths) {
    kraft_sum += pow(2, -length);
  }
  return kraft_sum;
}

double calculateEntropy(const vector<double>& probabilities) {
  double entropy = 0.0;
  for (double p : probabilities) {
    if (p > 0) {
      entropy += p * log2(p);
    }
  }
  return -entropy;
}

double calculateAverageCodeLength(const vector<double>& probabilities,
                                  const vector<int>& codeLengths) {
  double avg_length = 0.0;
  for (size_t i = 0; i < probabilities.size(); i++) {
    avg_length += probabilities[i] * codeLengths[i];
  }
  return avg_length;
}

double calculateRedundancy(double entropy, double avg_length) {
  return avg_length - entropy;
}

string utf8_to_cp1251(const string& utf8_str) {
  if (utf8_str.empty()) return "";

  int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, NULL, 0);
  if (wlen == 0) return "";

  wchar_t* wbuf = new wchar_t[wlen];
  MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, wbuf, wlen);

  int len = WideCharToMultiByte(1251, 0, wbuf, -1, NULL, 0, NULL, NULL);
  if (len == 0) {
    delete[] wbuf;
    return "";
  }

  char* buf = new char[len];
  WideCharToMultiByte(1251, 0, wbuf, -1, buf, len, NULL, NULL);

  string result(buf);
  delete[] wbuf;
  delete[] buf;

  return result;
}

void Med(double* P, int L, int R, int* m) {
  double total = 0.0;
  for (int i = L; i <= R; i++) {
    total += P[i];
  }

  double half = total / 2.0;
  double sum = 0.0;
  *m = L;

  for (int i = L; i <= R; i++) {
    sum += P[i];
    if (sum >= half) {
      *m = i;
      break;
    }
  }

  if (*m == L) (*m)++;
  if (*m == R) (*m)--;
}

void Fano(double* P, int L, int R, int k, int** C, int* Length) {
  if (L < R) {
    k = k + 1;
    int m;
    Med(P, L, R, &m);

    for (int i = L; i <= R; i++) {
      if (i <= m) {
        C[i][k] = 0;
        Length[i] = Length[i] + 1;
      } else {
        C[i][k] = 1;
        Length[i] = Length[i] + 1;
      }
    }

    Fano(P, L, m, k, C, Length);
    Fano(P, m + 1, R, k, C, Length);
  }
}

string encodeText(const string& text,
                  const map<unsigned char, string>& encodingTable) {
  string encoded = "";
  for (unsigned char ch : text) {
    auto it = encodingTable.find(ch);
    if (it != encodingTable.end()) {
      encoded += it->second;
    } else {
      cerr << "Warning: symbol '" << ch << "' (ASCII " << (int)ch
           << ") not in encoding table. Using space code." << endl;
      encoded += encodingTable.at(' ');
    }
  }
  return encoded;
}

int main() {
  SetConsoleOutputCP(1251);
  SetConsoleCP(1251);

  ifstream file("text.txt", ios::binary);
  if (!file.is_open()) {
    cerr << "Ошибка открытия файла!" << endl;
    return 1;
  }

  string content((istreambuf_iterator<char>(file)),
                 istreambuf_iterator<char>());
  file.close();

  string converted_content = utf8_to_cp1251(content);

  map<unsigned char, int> freq;
  int totalChars = 0;

  for (unsigned char ch : converted_content) {
    if (ch != '\n' && ch != '\r') {
      freq[ch]++;
      totalChars++;
    }
  }

  int n = (int)freq.size();
  double* P = new double[n];
  int* Length = new int[n]();
  int** C = new int*[n];

  for (int i = 0; i < n; i++) {
    C[i] = new int[100]();
  }

  vector<pair<unsigned char, double>> sortedSymbols;
  for (auto& [character, count] : freq) {
    sortedSymbols.push_back({character, (double)count / totalChars});
  }

  sort(
      sortedSymbols.begin(), sortedSymbols.end(),
      [](const pair<unsigned char, double>& a,
         const pair<unsigned char, double>& b) { return a.second > b.second; });

  for (int i = 0; i < n; i++) {
    P[i] = sortedSymbols[i].second;
  }

  Fano(P, 0, n - 1, -1, C, Length);

  cout << utf8_to_cp1251("Код Фано") << endl;
  cout << utf8_to_cp1251(
              "| Символ     |      Вероятность символа    |    Кодовое слово   "
              "     | Длина кодового слова |")
       << endl;
  cout << utf8_to_cp1251(
              "|------------|-----------------------------|--------------------"
              "-----|----------------------|")
       << endl;

  for (int i = 0; i < n; i++) {
    string codeWord = "";
    for (int j = 0; j < Length[i]; j++) {
      codeWord += to_string(C[i][j]);
    }

    cout << "| " << setw(10) << sortedSymbols[i].first << " | " << setw(27)
         << fixed << setprecision(10) << P[i] << " | " << setw(23) << codeWord
         << " | " << setw(20) << Length[i] << " |" << endl;
  }

  printf("\n\n\n");
  cout
      << utf8_to_cp1251(
             "|   Неравенство Крафта     | Энтропия исходного текста | Средняя "
             "длина кодового слова  | Избыточность кода Фано    |")
      << endl;
  cout << utf8_to_cp1251(
              "|--------------------------|---------------------------|--------"
              "--"
              "---"
              "------------------|---------------------------|")
       << endl;

  vector<double> probs(P, P + n);
  vector<int> lengths(Length, Length + n);

  double kraft = checkKraftInequality(lengths);
  double entropy = calculateEntropy(probs);
  double avg_length = calculateAverageCodeLength(probs, lengths);
  double redundancy = calculateRedundancy(entropy, avg_length);

  cout << "| " << setw(4) << fixed << setprecision(2) << kraft
       << utf8_to_cp1251(" <= 1.0  Выполняется") << " | " << setw(25) << fixed
       << setprecision(6) << entropy << " | " << setw(29) << avg_length << " | "
       << setw(25) << redundancy << " |" << endl;

  string test_text =
      "Царь с царицею простился, В путь-дорогу снарядился, И царица у окна "
      "Села ждать его одна. Ждет - пождет с утра ";

  vector<pair<unsigned char, string>> encodingVector;
  for (int i = 0; i < n; i++) {
    string codeWord = "";
    for (int j = 0; j < Length[i]; j++) {
      codeWord += to_string(C[i][j]);
    }
    encodingVector.push_back({sortedSymbols[i].first, codeWord});
  }

  map<unsigned char, string> encodingTable(encodingVector.begin(),
                                           encodingVector.end());

  string encoded_text = encodeText(utf8_to_cp1251(test_text), encodingTable);

  int original_bits = (int)utf8_to_cp1251(test_text).length() * 8;
  int encoded_bits = (int)encoded_text.length();
  double compression_ratio = (double)original_bits / encoded_bits;

  cout << utf8_to_cp1251("Исходный текст (первые 100 символов): ") << endl;
  cout << utf8_to_cp1251(test_text) << endl << endl;

  cout << utf8_to_cp1251("Закодированная последовательность: ") << endl;
  cout << encoded_text << endl << endl;

  cout << utf8_to_cp1251("Длина закодированной последовательности: ")
       << encoded_bits << utf8_to_cp1251(" бит") << endl;
  cout << utf8_to_cp1251("Исходная длина (в битах): ") << original_bits
       << utf8_to_cp1251(" бит") << endl;
  cout << utf8_to_cp1251("Коэффициент сжатия: ") << compression_ratio << endl;

  for (int i = 0; i < n; i++) {
    delete[] C[i];
  }
  delete[] C;
  delete[] P;
  delete[] Length;

  return 0;
}