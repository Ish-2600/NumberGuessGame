#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Constants
#define DEFAULT_MAX 10
#define ABSOLUTE_MAX 100 // max number in guessing game
#define MAX_GAMES 100 // max allowed games
#define SAVE_FILE "save_user_max_number.txt"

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
    int maxNumber = DEFAULT_MAX;
    int secretNumber;
    int totalGames = 0;
    int gameResults[MAX_GAMES];
    int guessCounts[MAX_GAMES];
    int menuChoice;
    int guess;
    char input[50];
    FILE *file;

    file = fopen(SAVE_FILE, "r");
    if (file != NULL) {
        if (fscanf(file, "%d", &maxNumber) != 1 || maxNumber < 1 || maxNumber > ABSOLUTE_MAX) {
            maxNumber = DEFAULT_MAX;
        }
        fclose(file);
    }

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n--- Number Guess Game ---\n");
        printf("Current max number: %d\n", maxNumber);
        printf("Press 1 to play a game\n");
        printf("Press 2 to change the max number\n");
        printf("Press 3 to quit\n");
        printf("Enter your choice: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error.\n");
            continue;
        }

        menuChoice = atoi(input);

        if (menuChoice == 1) {
            int guessCount = 0;
            secretNumber = (rand() % maxNumber) + 1;

            printf("\nI picked a number between 1 and %d.\n", maxNumber);
            printf("Enter q to quit this game and return to the menu.\n");

            while (1) {
                printf("Enter your guess: ");

                if (fgets(input, sizeof(input), stdin) == NULL) {
                    printf("Input error.\n");
                    continue;
                }

                input[strcspn(input, "\n")] = '\0';

                if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
                    printf("You quit this game.\n");

                    if (totalGames < MAX_GAMES) {
                        gameResults[totalGames] = 0;
                        guessCounts[totalGames] = guessCount;
                        totalGames++;
                    }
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

                    if (totalGames < MAX_GAMES) {
                        gameResults[totalGames] = 1;
                        guessCounts[totalGames] = guessCount;
                        totalGames++;
                    }
                    break;
                }
            }
        } else if (menuChoice == 2) {
            int newMax;

            printf("The highest max number you can set is %d.\n", ABSOLUTE_MAX);
            printf("Enter a new max number: ");

            if (fgets(input, sizeof(input), stdin) == NULL) {
                printf("Input error.\n");
                continue;
            }

            newMax = atoi(input);

            if (newMax < 1) {
                printf("Max number cannot be negative or zero.\n");
            } else if (newMax > ABSOLUTE_MAX) {
                printf("Max number cannot be greater than %d.\n", ABSOLUTE_MAX);
            } else {
                maxNumber = newMax;

                file = fopen(SAVE_FILE, "w");
                if (file != NULL) {
                    fprintf(file, "%d\n", maxNumber);
                    fclose(file);
                }

                printf("Max number changed to %d.\n", maxNumber);
            }
        } else if (menuChoice == 3) {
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
            printf("Invalid choice. Please enter 1, 2, or 3.\n");
        }
    }
    return 0;
}