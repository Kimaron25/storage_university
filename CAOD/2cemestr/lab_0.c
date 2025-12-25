#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define B_ASCII 256
#define Q 101

int DirectSearch_2(const char* needle, const char* haystack, int* comp,
                   int* total_count) {
  int n = strlen(haystack);
  int m = strlen(needle);
  *total_count = 0;
  int first = -1;
  *comp = 0;

  for (int i = 0; i <= n - m; i++) {
    int j = 0;
    while (j < m) {
      (*comp)++;
      if (haystack[i + j] != needle[j]) {
        break;
      }
      j++;
    }
    if (j == m) {
      (*total_count)++;
      if (first == -1) {
        first = i;
      }
    }
  }
  return first;
}

int RabinKarp_2(const char* haystack, const char* needle, int* comp,
                int* total_count) {
  int n = strlen(haystack);
  int m = strlen(needle);
  *comp = 0;
  *total_count = 0;
  if (n < m || m == 0) {
    return -1;
  }

  int hash_needle = hash(needle, m);
  int hash_haystack = hash(haystack, m);
  int first_occurrence = -1;

  int pow = 1;
  for (int i = 0; i < m - 1; i++) {
    pow = (pow * B_ASCII) % Q;
  }

  for (int i = 0; i <= n - m; i++) {
    // (*comp)++;
    if (hash_haystack == hash_needle) {
      int flag = 1;
      if (hash_haystack == hash_needle) {
        for (int j = 0; j < m; j++) {
          (*comp)++;
          if (haystack[i + j] != needle[j]) {
            flag = 0;
            break;
          }
        }
      }
      if (flag) {
        (*total_count)++;
        if (first_occurrence == -1) {
          first_occurrence = i;
        }
      }
    }

    if (i < n - m) {
      hash_haystack =
          (B_ASCII * (hash_haystack - haystack[i] * pow) + haystack[i + m]) % Q;
      if (hash_haystack < 0) {
        hash_haystack += Q;
      }
    }
  }
  return first_occurrence;
}

int DirectSearch(const char* needle, const char* haystack, int* comp) {
  int n = strlen(haystack);
  int m = strlen(needle);
  int i = -1;
  int j;
  *comp = 0;
  do {
    i++;
    j = 0;
    while (j < m) {
      (*comp)++;
      if (haystack[i + j] != needle[j]) {
        break;
      }
      j++;
    }
  } while ((j != m) && (i < n - m));
  return i;
}

int hash(const char* S, int len) {
  int h = 0;
  for (int i = 0; i < len; i++) {
    h = (h * 256 + S[i]) % Q;
  }
  return h;
}

int RabinKarp(const char* haystack, const char* needle, int* comp) {
  int n = strlen(haystack);
  int m = strlen(needle);
  *comp = 0;
  if (n < m || m == 0) {
    return -1;
  }

  int hash_needle = hash(needle, m);
  int hash_haystack = hash(haystack, m);

  int pow = 1;
  for (int i = 0; i < m - 1; i++) {
    pow = (pow * B_ASCII) % Q;
  }

  for (int i = 0; i <= n - m; i++) {
    // (*comp)++;
    if (hash_haystack == hash_needle) {
      int flag = 1;
      if (hash_haystack == hash_needle) {
        for (int j = 0; j < m; j++) {
          (*comp)++;
          if (haystack[i + j] != needle[j]) {
            flag = 0;
            break;
          }
        }
      }
      if (flag) {
        return i;
      }
    }

    if (i < n - m) {
      hash_haystack =
          (B_ASCII * (hash_haystack - haystack[i] * pow) + haystack[i + m]) % Q;
      if (hash_haystack < 0) {
        hash_haystack += Q;
      }
    }
  }
  return -1;
}

int labor_hard_Rab(int n, int m) { return ((n - m + 1) * m); }
int labor_easy_Rab(int n, int m) { return (n + m); }

int main() {
  const char haystack[] =
      "The quick brown fox The jumps over the lazy dog. This sentence "
      "contains "
      "all letters of the English alphabet. Programming is the process of "
      "creating a set of instructions that tell a computer how to perform a "
      "task. Programming can be done using a variety of computer programming "
      "languages, such as JavaScript, Python, and C++. Algorithms are "
      "step-by-step procedures for solving problems or performing tasks. Data "
      "structures are ways of organizing and storing data so that they can be "
      "accessed and modified efficiently. Different data structures are suited "
      "to different kinds of applications, and some are highly specialized to "
      "specific tasks. For example, arrays are used for storing collections of "
      "data that are accessed by numerical indices, while linked lists are "
      "used for storing collections of data that are accessed by references. "
      "Trees are hierarchical data structures that are used to represent "
      "hierarchical relationships, such as the structure of a file system. "
      "Graphs are used to represent networks, such as social networks or "
      "transportation networks. Sorting algorithms are used to arrange data in "
      "a particular order, The quick such as numerical order or alphabetical "
      "order. Graphs are used to represent networks, such as social"
      "Searching algorithms are used to find specific data within a "
      "collection.The quick";
  const char needle[] = "jumps";
  int comp_dir, comp_rabin, total_count_dir, total_count_rab;
  printf(
      "ТЕКСТ     : %s "
      "\nПОДСТРОКА : %s "
      "\n\t Задание 1 "
      "\n   | МЕТОД ПРЯМОГО ПОИСКА |"
      "\n\nИНДЕКС НАЧАЛА ВХОЖДЕНИЯ В ТЕКСТ : %d\n\n",
      haystack, needle, DirectSearch(needle, haystack, &comp_dir));
  printf(
      "\t Задание 2 \n"
      "   | МЕТОД РАБИНА-КАРПА |"
      "\n\nИНДЕКС НАЧАЛА ВХОЖДЕНИЯ В ТЕКСТ : %d\n",
      RabinKarp(haystack, needle, &comp_rabin));
  printf(
      "\t Задание 3 \n"
      "    |  СРАВНИЕ МЕТОДОВ  |\n"
      "\nСРАВНЕНИЯ РАБИНА КАРПА   : %d"
      "\nСРАВНЕНИЯ ПРЯМОГО ПОИСКА : %d"
      "\nРАЗНИЦА МЕЖДУ ПРЯМЫМ ПОИСКОМ И МЕТОДОМ РАБИНА-КАРПА : %d "
      "(ПРЯМОЙ ПОИСК - МЕТОД РАБИНА КАРПА )"
      "\nПРОЦЕНТНАЯ ЭФЕКТИВНОСТЬ РАБИНА-КАРПА : %.2f\n",
      comp_rabin, comp_dir, (comp_dir - comp_rabin),
      ((1.0 - (float)comp_rabin / comp_dir)) * 100);

  printf("\t Задание 4 \n");
  int* lab_hard = (int*)malloc(10 * sizeof(int));
  int* lab_easy = (int*)malloc(10 * sizeof(int));

  const char* search_strings[] = {
      "The",
      "The q",
      "The quick",
      "This sentence",
      "This sentence contains",
      "Programming is the process of",
      "Algorithms are step-by-step procedures for",
      "Data structures are ways of organizing and storing",
      "Different data structures are suited to different kinds",
      "Graphs are used to represent networks, such as social"};

  int num_strings = sizeof(search_strings) / sizeof(search_strings[0]);
  int rabin_comparisons[9];
  int direct_comparisons[9];

  printf("\t\t\t\t Рабина-Карп  Прямой поиск\n");
  for (int i = 0; i < num_strings; i++) {
    int comp_dir, comp_rabin, comp_dir_2, comp_rabin_2;

    DirectSearch_2(search_strings[i], haystack, &comp_dir_2, &total_count_dir);
    RabinKarp_2(haystack, search_strings[i], &comp_rabin_2, &total_count_rab);

    // DirectSearch(search_strings[i], haystack, &comp_dir_2);
    // RabinKarp(haystack, search_strings[i], &comp_rabin_2);

    direct_comparisons[i] = comp_dir_2;
    rabin_comparisons[i] = comp_rabin_2;

    printf("Подстрока %d (%2d симв. %d повт. ) |", i + 1,
           (int)strlen(search_strings[i]), total_count_rab);
    printf("%6d     |", rabin_comparisons[i]);
    printf("    %6d   |\n", direct_comparisons[i]);
  }
  free(lab_easy);
}
