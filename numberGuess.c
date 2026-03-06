#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Constants
#define ABSOLUTE_MAX 100 // max number in guessing game
#define MAX_GAMES 100 // max allowed games

/*
Number Guessing Game
    Libraries
    Constants
    Variables
    Set random number seed
    File opening and checking if null
    Menu with options
        1 Play game
        2 Change Max number
        3 Quit
    Switch statment
    File Saves
*/

int main(int argc, char *argv[]) {
    int choice;
    int maxNumber = 10;
    int newMax;
    int secretNumber;
    int guess;
    int totalGames = 0;
    int gameResults[MAX_GAMES];
    int guessCounts[MAX_GAMES];
    char input[50];

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n--- Number Guess Game ---\n");
        printf("Current max number: %d\n", maxNumber);
        printf("Press 1 to play a game\n");
        printf("Press 2 to change the max number\n");
        printf("Press 3 to quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            int guessCount = 0;
            secretNumber = (rand() % maxNumber) + 1;
            printf("Guess a number between 1 and %d\n", maxNumber);
            printf("Enter q to quit this game.\n");

            while (1) {
                printf("Enter your guess: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
                    printf("You quit this game.\n");
                    gameResults[totalGames] = 0;
                    guessCounts[totalGames] = guessCount;
                    totalGames++;
                    break;
                }

                guess = atoi(input);

                if (guess < 1 || guess > maxNumber) {
                    printf("Please enter a number between 1 and %d.\n", maxNumber);
                    continue;
                }

                guessCount++;

                if (guess < secretNumber) {
                    printf("Too low.\n");
                } else if (guess > secretNumber) {
                    printf("Too high.\n");
                } else {
                    printf("You won in %d guess(es)!\n", guessCount);
                    gameResults[totalGames] = 1;
                    guessCounts[totalGames] = guessCount;
                    totalGames++;
                    break;
                }
            }
        } else if (choice == 2) {
            printf("The highest max number you can set is %d.\n", ABSOLUTE_MAX);
            printf("Enter a new max number: ");
            scanf("%d", &newMax);

            if (newMax < 1) {
                printf("Max number cannot be negative or zero.\n");
            } else if (newMax > ABSOLUTE_MAX) {
                printf("Max number cannot be greater than %d.\n", ABSOLUTE_MAX);
            } else {
                maxNumber = newMax;
                printf("Max number changed to %d.\n", maxNumber);
            }
            getchar();
        } else if (choice == 3) {
            int i;
            printf("\nThank you for playing!\n");
            printf("Game results:\n");

            if (totalGames == 0) {
                printf("No games were played.\n");
            } else {
                for (i = 0; i < totalGames; i++) {
                    if (gameResults[i] == 1) {
                        printf("Game %d: Won in %d guess(es)\n", i + 1, guessCounts[i]);
                    } else {
                        printf("Game %d: Lost\n", i + 1);
                    }
                }
            }

            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}