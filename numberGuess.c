#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    int secretNumber;
    int guess;

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n--- Number Guess Game ---\n");
        printf("Press 1 to play a game\n");
        printf("Press 2 to change the max number\n");
        printf("Press 3 to quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            secretNumber = (rand() % maxNumber) + 1;
            printf("Guess a number between 1 and %d: ", maxNumber);

            while (1) {
                scanf("%d", &guess);

                if (guess < secretNumber) {
                    printf("Too low. Guess again: ");
                } else if (guess > secretNumber) {
                    printf("Too high. Guess again: ");
                } else {
                    printf("You won!\n");
                    break;
                }
            }
        } else if (choice == 2) {
            printf("You chose to change the max number.\n");
        } else if (choice == 3) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}