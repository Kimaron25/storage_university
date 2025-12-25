#include <stdio.h>
#include <time.h>

#define VOTERS 21
#define CANDIDATES 3

void draw_tree(int height){
    const char *green = "\033[0;32m";
    const char *reset = "\033[0;30m";
    for ( int i = 0 ; i<height ; i++){
        for( int j = 0; j<height-i-1; j ++ ){
            printf(" ");
        }
        for(int k = 0 ; k<2*i + 1 ; k++){
        printf("%s#%s",green,reset);
        }
    printf("\n");
    }
    for(int i = 0; i<height - 1 ; i++){
        printf(" ");
    }
    printf("%s#%s\n",reset);
}



double human_to_dog_years(int human_years) {
    if (human_years < 0) {
        printf("Ошибка: возраст не может быть отрицательным.\n");
        return -1; // Возвращаем -1 для обозначения ошибки
    }

    double dog_years;
    if (human_years <= 2) {
        dog_years = human_years * 10.5;
    } else {
        dog_years = 21 + (human_years - 2) * 4;
    }

    return dog_years;
}

int main (){
    int height;
    int human_years;
    printf(" h  :");
    scanf("%d", &height);
    if (height < 1 ){
        printf("h>0");
    }
    draw_tree(height);

    printf("Input years in human_years ");
    if (scanf("%d", &human_years) != 1) {
        printf("Error\n");
        return 1; // Завершение программы с кодом ошибки
    }

    double result = human_to_dog_years(human_years);
    if (result != -1) { // Проверяем, была ли ошибка
        printf("Years dog in years_dog: %.2f\n", result);
    }

    int votes[VOTERS];
    int candidateVotes[CANDIDATES] = {0}; 
    int candidateIndices[CANDIDATES][VOTERS] = {0}; 
    float percentages[CANDIDATES] = {0};   
    int winner = 0;                        

    for (int i = 0; i < VOTERS; i++) {
        votes[i] = rand() % CANDIDATES + 1;
        candidateVotes[votes[i] - 1]++;
        candidateIndices[votes[i] - 1][candidateVotes[votes[i] - 1] - 1] = i + 1;
    }

    for (int i = 0; i < CANDIDATES; i++) {
        percentages[i] = (float)candidateVotes[i] / VOTERS * 100;
        if (candidateVotes[i] > candidateVotes[winner]) {
            winner = i;
        }
    }

    printf("Candidate\tVotes\t\t\t\tPercentage\n");
    for (int i = 0; i < CANDIDATES; i++) {
        printf("%d candidate\t", i + 1);
        for (int j = 0; j < candidateVotes[i]; j++) {
            printf("%d ", candidateIndices[i][j]);
        }
        // Выравнивание процентов
        printf("\t\t%.2f%%\n", percentages[i]);
    }
    
    printf("Winner - Candidate %d\n", winner + 1);


    int lower = 1, upper = 100; // Set the range
    int targetNumber, userGuess;
    int attempts = 0;

    // Initialize random number generator
    srand(time(0));
    targetNumber = (rand() % (upper - lower + 1)) + lower; // Generate a random number

    printf("I have chosen a number between %d and %d. Try to guess it!\n", lower, upper);

    do {
        printf("Enter your guess: ");
        scanf("%d", &userGuess);
        attempts++; // Increment the attempt counter

        if (userGuess > targetNumber) {
            printf("Lower! Try again.\n");
        } else if (userGuess < targetNumber) {
            printf("Higher! Try again.\n");
        } else {
            printf("Congratulations! You've guessed the number: %d\n", targetNumber);
        }
    } while (userGuess != targetNumber); // Repeat until the user guesses correctly

    printf("Total attempts: %d\n", attempts); // Display the number of attempts

    return 0;
}


