// #include <stdio.h>

// #define N 5  

// typedef struct {
//     int number;       
//     int graduates;      
//     int admitted;       
// } School;

// void sort_by_percentage(int index[], School schools[], int n) {
//     for (int i = 0; i < n-1; i++) {
//         for (int j = i+1; j < n; j++) {
//             float percent_i = (float)schools[index[i]].admitted / schools[index[i]].graduates;
//             float percent_j = (float)schools[index[j]].admitted / schools[index[j]].graduates;
//             if (percent_j > percent_i) {
//                 int temp = index[i];
//                 index[i] = index[j];
//                 index[j] = temp;
//             }
//         }
//     }
// }

// int main() {
//     School schools[N] = {
//         {12, 50, 40},
//         {52, 60, 30},
//         {106, 45, 45},
//         {504, 70, 35},
//         {402, 55, 50}
//     };

//     int index[N];
//     for (int i = 0; i < N; i++) {
//         index[i] = i;
//     }

//     sort_by_percentage(index, schools, N);

//     printf("Результаты (отсортировано по убыванию процента поступивших):\n");
//     printf("Школа | Выпускники | Поступило | %% Поступивших\n");
//     printf("------|-------------|-----------|----------------\n");

//     for (int i = 0; i < N; i++) {
//         int ind = index[i];
//         float percent = 100 * schools[ind].admitted / schools[ind].graduates;
//         printf("%5d | %11d | %9d | %13.2f%%\n",
//                schools[ind].number,
//                schools[ind].graduates,
//                schools[ind].admitted,
//                percent);
//     }

//     return 0;
// }



#include <stdio.h>
#include <string.h>

#define N 10           
#define MAX_FAC 10       
#define MAX_LEN 50      

typedef struct {
    int roomNumber;
    float area;
    char faculty[MAX_LEN];
    int residents;
} Room;

int find_faculty_index(char faculty_list[][MAX_LEN], int count, const char *faculty_name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(faculty_list[i], faculty_name) == 0)
            return i;
    }
    return -1;
}

int main() {
    Room rooms[N] = {
        {101, 20.0, "Physics", 2},
        {102, 18.0, "Math", 1},
        {103, 22.0, "Physics", 3},
        {104, 19.5, "Biology", 2},
        {105, 25.0, "Math", 2},
        {106, 18.0, "History", 1},
        {107, 23.0, "Biology", 3},
        {108, 20.0, "Physics", 2},
        {109, 21.0, "Math", 2},
        {110, 17.5, "History", 1}
    };

    char faculty_list[MAX_FAC][MAX_LEN];
    int faculty_room_count[MAX_FAC] = {0};
    int faculty_student_count[MAX_FAC] = {0};
    float faculty_total_area[MAX_FAC] = {0};

    int faculty_count = 0;

    for (int i = 0; i < N; i++) {
        int j = find_faculty_index(faculty_list, faculty_count, rooms[i].faculty);
        if (j == -1) {
            strcpy(faculty_list[faculty_count], rooms[i].faculty);
            j = faculty_count;
            faculty_count++;
        }
        faculty_room_count[j]++;
        faculty_student_count[j] += rooms[i].residents;
        faculty_total_area[j] += rooms[i].area;
    }

    printf("Факультет | Кол-во комнат | Кол-во студентов | Средняя площадь на студента\n");
    printf("----------|----------------|-------------------|------------------------------\n");

    for (int i = 0; i < faculty_count; i++) {
        float avg_area_per_student = 0;
        if (faculty_student_count[i] > 0) {
            avg_area_per_student = faculty_total_area[i] / faculty_student_count[i];
        }
        printf("%-9s | %14d | %17d | %26.2f\n",
               faculty_list[i],
               faculty_room_count[i],
               faculty_student_count[i],
               avg_area_per_student);
    }

    return 0;
}

