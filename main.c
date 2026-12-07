#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

void doSingle();
void doMulti();

const char *SEPERATOR1 = "=========================================";
const char *SEPERATOR2 = "-----------------------------------------";

int main(){
    int menuOpt;
    
    printf("====== RANDOM NUMBER GUESSING GAME ======\n");

    while (1)
    {
        printf("%s\n", SEPERATOR1);
        printf("Menu:\n");
        printf("1. Singleplayer\n");
        printf("2. Multiplayer\n");
        printf("3. Quit\n");
        printf("%s\n", SEPERATOR2);

        printf("Select (1-3): ");
        scanf("%d", &menuOpt);

        if (menuOpt == 1)
        {
            doSingle();
        }
        else if (menuOpt == 2)
        {
            doMulti();
        }
        else if (menuOpt == 3)
        {
            printf("\n%s\n", SEPERATOR1);
            for (int i = 3; i > 0; i--)
            {
                printf("Shutting down in: %d\n", i);
            }

            printf("Bye Bye\n");
            break;
        }
        else
        {
            printf("%s\n", SEPERATOR1);
            printf("\nINVALID INPUT\n\n");
            while ((menuOpt = getchar() != '\n' && menuOpt != EOF));
        }
    }
}

void difficulty(int *max, int *randomNum){
    int difficultyOpt;

    do
    {
        printf("\n");
        printf("%s\n", SEPERATOR1);
        printf("DIFFICULTY\n");
        printf("1. EASY (1-10)\n");
        printf("2. MEDIUM (1-50)\n");
        printf("3. HARD (1-100)\n");
        printf("4. EXTREME (1-1000)\n");
        printf("%s\n", SEPERATOR2);
        printf("Select Difficulty (1-4): ");
        scanf("%d", &difficultyOpt);
        printf("%s\n", SEPERATOR1);
        printf("\n");

        if (difficultyOpt < 1 || difficultyOpt > 4)
        {
            printf("INVALID INPUT\n");
            while ((difficultyOpt = getchar()) != '\n' && difficultyOpt != EOF);
        }

    } while (difficultyOpt < 1 || difficultyOpt > 4);

    switch (difficultyOpt)
    {
    case 1:
        *max = 10;
        break;
    case 2:
        *max = 50;
        break;
    case 3:
        *max = 100;
        break;
    case 4:
        *max = 1000;
        break;
    default:
        printf("\nINVALID INPUT\n");
        while ((difficultyOpt = getchar()) != '\n' && difficultyOpt != EOF);
    }

    srand(time(NULL));
    *randomNum = (rand() % *max) + 1;
}

void doSingle(){

    int max;
    int randomNum;
    int guess = 0;
    int attempts = 0;

    difficulty(&max, &randomNum);

    printf("%s\n", SEPERATOR1);
    printf("Guess a Number between 1 - %d\n", max);
    printf("%s\n", SEPERATOR2);
    while (guess != randomNum)
    {

        printf("Enter your Guess: ");
        attempts++;

        if (scanf("%d", &guess) != 1)
        {
            printf("\nINVALID INPUT\n");
            while ((guess = getchar()) != '\n' && guess != EOF)
                ;
            --attempts;
            printf("%s\n", SEPERATOR2);
            printf("%s\n", SEPERATOR1);
            printf("Guess a Number between 1 - %d\n", max);
            printf("%s\n", SEPERATOR2);
            continue;
        }
        else if (guess < randomNum)
        {
            printf("\nTOO LOW! TRY AGAIN\n");
            printf("%s\n", SEPERATOR2);
        }
        else if (guess > randomNum)
        {
            printf("\nTOO HIGH! TRY AGAIN\n");
            printf("%s\n", SEPERATOR2);
        }
        else if (guess == randomNum)
        {
            printf("\nYOU GOT IT!\n");
            printf("%s\n", SEPERATOR2);
            printf("THE NUMBER WAS: %d\n", randomNum);
            printf("TOTAL ATTEMPTS: %d\n", attempts);
        }
    }
}

void doMulti(){
    int players;
    char playerName[10][50];
    int placement[6];
    int max;
    int randomNum;

    difficulty(&max, &randomNum);

    printf("%s\n", SEPERATOR1);
    while (players < 2 || players > 6)
    {

        printf("Enter the Number of Players (2-6): ");

        if (scanf("%d", &players) != 1)
        {
            printf("%s\n", SEPERATOR2);
            printf("INVALID INPUT\n");
            printf("%s\n", SEPERATOR2);
            while ((players = getchar()) != '\n' && players != EOF)
                ;
            continue;
        }
        else if (players < 2 || players > 6)
        {
            printf("%s\n", SEPERATOR2);
            printf("Only enter (2 - 6) players\n");
            printf("%s\n", SEPERATOR2);
        }
    }
    printf("%s\n", SEPERATOR2);
    // Players Names
    for (int i = 0; i < players; i++)
    {
        printf("Enter name of Player %d: ", i + 1);
        scanf("%s", &playerName[i]);
    }
    printf("%s\n", SEPERATOR1);

    for (int i = 0; i < players; i++)
    {

        int guess = 0;
        int attempts = 0;
        printf("%s\n", SEPERATOR2);
        printf("Guess a Number between 1 - %d\n", max);

        do
        {
            printf("\n");
            printf("%s's Turns\n", playerName[i]);
            printf("-------------\n");

            printf("Enter your Guess: ");
            attempts++;

            if (scanf("%d", &guess) != 1)
            {
                printf("\nINVALID INPUT\n");
                while ((guess = getchar()) != '\n' && guess != EOF);
                --attempts;
                printf("%s\n", SEPERATOR2);
                printf("%s\n", SEPERATOR1);
                printf("Guess a Number between 1 - %d\n", max);
            }
            else if (guess < randomNum)
            {
                printf("TOO LOW! TRY AGAIN\n");
                printf("%s\n", SEPERATOR2);
            }
            else if (guess > randomNum)
            {
                printf("TOO HIGH! TRY AGAIN\n");
                printf("%s\n", SEPERATOR2);
            }
            else if (guess == randomNum)
            {
                printf("YOU GOT IT!\n");
                printf("%s\n", SEPERATOR2);
                printf("THE NUMBER WAS: %d\n", randomNum);
                printf("TOTAL ATTEMPTS: %d\n", attempts);
                printf("%s\n", SEPERATOR1);
                printf("\n");
            }

        } while (guess != randomNum);
        randomNum = (rand() % max) + 1;
        placement[i] = attempts;
    }

    for (int i = 0; i < players; i++)
    {
        for (int j = 0; j < (players - 1); j++)
        {
            if (placement[j] > placement[j + 1])
            {
                int temp = placement[j];
                placement[j] = placement[j + 1];
                placement[j + 1] = temp;

                char tempName[50];

                strcpy(tempName, playerName[j]);
                strcpy(playerName[j], playerName[j + 1]);
                strcpy(playerName[j + 1], tempName);
            }
        }
    }
    printf("\n");
    printf("===== RANKING =====\n");
    for (int i = 0; i < players; i++){
        printf("%d. %s - %d attempts\n", i + 1, playerName[i], placement[i]);
    }
    printf("%s\n", SEPERATOR1);
    printf("\n");
}
