#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 1024
#define MAX_CODE_LEN 256

typedef struct {
  char* sym;
  unsigned long count;
  double prob;
  char code[MAX_CODE_LEN];
  int length;
} Symbol;

static Symbol symbols[MAX_SYMBOLS];
static int sym_count = 0;

char* read_file(const char* fname, long* out_size) {
  FILE* f = fopen(fname, "rb");
  if (!f) return NULL;
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, 0, SEEK_SET);
  char* buf = (char*)malloc(sz + 1);
  if (!buf) {
    fclose(f);
    return NULL;
  }
  if (fread(buf, 1, sz, f) != (size_t)sz) {
    free(buf);
    fclose(f);
    return NULL;
  }
  buf[sz] = '\0';
  fclose(f);
  if (out_size) *out_size = sz;
  return buf;
}

char* next_utf8_char(const char* buf, long len, long* pos) {
  if (*pos >= len) return NULL;
  unsigned char c = (unsigned char)buf[*pos];
  int bytes = 1;
  if ((c & 0x80) == 0)
    bytes = 1;
  else if ((c & 0xE0) == 0xC0)
    bytes = 2;
  else if ((c & 0xF0) == 0xE0)
    bytes = 3;
  else if ((c & 0xF8) == 0xF0)
    bytes = 4;
  if (*pos + bytes > len) bytes = (int)(len - *pos);
  char* s = (char*)malloc(bytes + 1);
  if (!s) return NULL;
  memcpy(s, buf + *pos, bytes);
  s[bytes] = '\0';
  *pos += bytes;
  return s;
}

int find_symbol(const char* s) {
  for (int i = 0; i < sym_count; ++i) {
    if (strcmp(symbols[i].sym, s) == 0) return i;
  }
  return -1;
}

int add_or_inc_symbol(char* s) {
  int idx = find_symbol(s);
  if (idx >= 0) {
    symbols[idx].count++;
    free(s);
    return idx;
  }
  if (sym_count >= MAX_SYMBOLS) {
    free(s);
    return -1;
  }
  symbols[sym_count].sym = s;
  symbols[sym_count].count = 1;
  symbols[sym_count].prob = 0.0;
  symbols[sym_count].code[0] = '\0';
  symbols[sym_count].length = 0;
  sym_count++;
  return sym_count - 1;
}

int cmp_sym(const void* a, const void* b) {
  const Symbol* sa = (const Symbol*)a;
  const Symbol* sb = (const Symbol*)b;
  if (sa->prob > sb->prob) return -1;
  if (sa->prob < sb->prob) return 1;
  return strcmp(sa->sym, sb->sym);
}

int utf8_visual_len(const char* s) {
  int cnt = 0;
  const unsigned char* p = (const unsigned char*)s;
  while (*p) {
    if ((*p & 0x80) == 0)
      p += 1;
    else if ((*p & 0xE0) == 0xC0)
      p += 2;
    else if ((*p & 0xF0) == 0xE0)
      p += 3;
    else if ((*p & 0xF8) == 0xF0)
      p += 4;
    else
      p += 1;
    cnt++;
  }
  return cnt;
}

void print_utf8_cell(const char* s, int w) {
  int len = utf8_visual_len(s);
  printf("%s", s);
  for (int i = 0; i < w - len; ++i) putchar(' ');
}

int med_by_balance(int L, int R) {
  double total = 0.0;
  for (int i = L; i <= R; i++) total += symbols[i].prob;

  int m = L + (R - L) / 4;
  if (m <= L) m = L + 1;
  if (m >= R) m = R - 1;

  return m;
}

int med_A2(int L, int R) {
  double total = 0.0;
  for (int i = L; i <= R; i++) total += symbols[i].prob;

  double target = total / 3.0;
  double sum = 0.0;
  int m = L;

  for (m = L; m <= R; m++) {
    sum += symbols[m].prob;
    if (sum >= target) break;
  }

  if (m <= L) m = L + 1;
  if (m >= R) m = R - 1;

  return m;
}

void Fano_build(int L, int R, int depth, int useA2) {
  if (L >= R) return;
  if (depth >= MAX_CODE_LEN - 1) return;

  int m;
  if (depth == 0 && useA2 == 0) {
    m = L + (R - L) / 5;
    if (m <= L) m = L + 1;
  } else {
    m = useA2 ? med_A2(L, R) : med_by_balance(L, R);
  }

  for (int i = L; i <= m; i++) {
    symbols[i].code[depth] = '0';
    symbols[i].code[depth + 1] = '\0';
    symbols[i].length = depth + 1;
  }

  for (int i = m + 1; i <= R; i++) {
    symbols[i].code[depth] = '1';
    symbols[i].code[depth + 1] = '\0';
    symbols[i].length = depth + 1;
  }

  if (L <= m) Fano_build(L, m, depth + 1, useA2);
  if (m + 1 <= R) Fano_build(m + 1, R, depth + 1, useA2);
}

void print_table_ascii(void) {
  const int col_sym = 14;
  const int col_prob = 12;
  const int col_code = 25;
  const int col_len = 6;

  printf(
      "+----------------+--------------+---------------------------+--------+"
      "\n");
  printf(
      "|     Символ     |  Вероятность |      Кодовое слово        |  Длина "
      "|\n");
  printf(
      "+----------------+--------------+---------------------------+--------+"
      "\n");

  for (int i = 0; i < sym_count; ++i) {
    const char* sym_to_print = symbols[i].sym;
    if (strcmp(symbols[i].sym, " ") == 0)
      sym_to_print = "[space]";
    else if (strcmp(symbols[i].sym, "\n") == 0)
      sym_to_print = "[\\n]";
    else if (strcmp(symbols[i].sym, "\r") == 0)
      sym_to_print = "[\\r]";
    else if (strcmp(symbols[i].sym, "\t") == 0)
      sym_to_print = "[\\t]";

    printf("| ");
    print_utf8_cell(sym_to_print, col_sym);
    printf(" | %12.6f | ", symbols[i].prob);
    print_utf8_cell(symbols[i].code, col_code);
    printf(" | %6d |\n", symbols[i].length);
  }
  printf(
      "+----------------+--------------+---------------------------+--------+"
      "\n");
}

void print_summary_table(const char* method, long double kraft,
                         long double entropy, long double avglen,
                         long double redundancy) {
  printf("\n+----------------------------------------------------------+\n");
  printf("| %-56s |\n", method);
  printf("+----------------------------------------------------------+\n");
  printf("| %-30s | %-23.6Lf |\n", "Неравенство Крафта", kraft);
  printf("| %-30s | %-23.6Lf |\n", "Энтропия исходного текста", entropy);
  printf("| %-30s | %-23.6Lf |\n", "Средняя длина кодового слова", avglen);
  printf("| %-30s | %-23.6Lf |\n", "Избыточность кода Фано", redundancy);
  printf("+----------------------------------------------------------+\n");
}

int main(int argc, char** argv) {
  setlocale(LC_ALL, "");

  const char* filename = "text.txt";
  if (argc >= 2) filename = argv[1];

  long fsize = 0;
  char* buf = read_file(filename, &fsize);
  if (!buf) {
    fprintf(stderr, "Не могу открыть файл '%s'\n", filename);
    return 1;
  }

  printf("Размер файла: %ld байт\n", fsize);

  long pos = 0;
  unsigned long total_symbols = 0;
  while (pos < fsize) {
    char* uch = next_utf8_char(buf, fsize, &pos);
    if (!uch) break;
    if (strlen(uch) == 0) {
      free(uch);
      break;
    }
    add_or_inc_symbol(uch);
    total_symbols++;
  }

  if (sym_count == 0) {
    printf("В файле нет символов.\n");
    free(buf);
    return 0;
  }

  printf("Всего символов: %lu, Уникальных символов: %d\n", total_symbols,
         sym_count);

  for (int i = 0; i < sym_count; ++i) {
    symbols[i].prob = (double)symbols[i].count / (double)total_symbols;
  }

  qsort(symbols, sym_count, sizeof(Symbol), cmp_sym);

  long double entropy = 0.0L;
  for (int i = 0; i < sym_count; ++i) {
    if (symbols[i].prob > 0.0) {
      entropy -= symbols[i].prob * log2(symbols[i].prob);
    }
  }

  Symbol backup[MAX_SYMBOLS];
  for (int i = 0; i < sym_count; ++i) {
    backup[i] = symbols[i];
    backup[i].sym = strdup(symbols[i].sym);
  }
  int backup_count = sym_count;

  for (int i = 0; i < sym_count; ++i) {
    symbols[i].code[0] = '\0';
    symbols[i].length = 0;
  }
  Fano_build(0, sym_count - 1, 0, 0);

  long double kraft1 = 0.0L, avglen1 = 0.0L;
  for (int i = 0; i < sym_count; ++i) {
    kraft1 += powl(2.0L, -(long double)symbols[i].length);
    avglen1 += symbols[i].prob * symbols[i].length;
  }
  long double redundancy1 = avglen1 - entropy;

  printf("\n=== Код Фано (баланс) ===\n");
  print_table_ascii();
  print_summary_table("Код Фано (баланс)", kraft1, entropy, avglen1,
                      redundancy1);

  for (int i = 0; i < backup_count; ++i) {
    free(symbols[i].sym);
    symbols[i] = backup[i];
    symbols[i].sym = strdup(backup[i].sym);
    symbols[i].code[0] = '\0';
    symbols[i].length = 0;
  }
  sym_count = backup_count;

  Fano_build(0, sym_count - 1, 0, 1);

  long double kraft2 = 0.0L, avglen2 = 0.0L;
  for (int i = 0; i < sym_count; ++i) {
    kraft2 += powl(2.0L, -(long double)symbols[i].length);
    avglen2 += symbols[i].prob * symbols[i].length;
  }
  long double redundancy2 = avglen2 - entropy;

  printf("\n=== Код Фано (A2-медиана) ===\n");
  print_table_ascii();
  print_summary_table("Код Фано (A2-медиана)", kraft2, entropy, avglen2,
                      redundancy2);

  for (int i = 0; i < sym_count; ++i) free(symbols[i].sym);
  for (int i = 0; i < backup_count; ++i) free(backup[i].sym);
  free(buf);

  return 0;
}