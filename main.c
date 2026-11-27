/*
 * Number Quest - Guess the Secret Number
 * FOCP-I (C Programming) Mini Project
 *
 * The computer picks a secret number. The player guesses it within a
 * limited number of attempts and gets "too high" / "too low" hints.
 *
 * Compile:  gcc -Wall main.c -o number_quest
 * Run:      ./number_quest        (Windows: number_quest.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_LEVELS 3
#define INPUT_SIZE 64

/* Settings for each difficulty level (index 0 = Easy, 1 = Medium, 2 = Hard) */
const char *LEVEL_NAME[NUM_LEVELS] = { "Easy", "Medium", "Hard" };
const int LEVEL_MAX[NUM_LEVELS]      = { 50, 100, 200 };  /* secret is 1..max   */
const int LEVEL_ATTEMPTS[NUM_LEVELS] = { 10, 8, 8 };      /* attempts allowed   */
const int LEVEL_POINTS[NUM_LEVELS]   = { 10, 20, 30 };    /* points per attempt left */

/* Best score for each level during this run of the program */
int bestScore[NUM_LEVELS] = { 0, 0, 0 };

/* ---------- Function prototypes ---------- */
void showTitle(void);
void showInstructions(void);
void showBestScores(void);
int  readInt(const char *prompt, int min, int max);
int  chooseLevel(void);
int  generateSecret(int max);
int  calculateScore(int level, int attemptsLeft);
void playGame(void);

/* ---------- Main: menu-driven loop ---------- */
int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));   /* seed the random number generator */
    showTitle();

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("  1. Play Game\n");
        printf("  2. Instructions\n");
        printf("  3. Best Scores\n");
        printf("  4. Exit\n");
        printf("===============================\n");
        choice = readInt("Enter your choice (1-4): ", 1, 4);

        switch (choice) {
            case 1: playGame();         break;
            case 2: showInstructions(); break;
            case 3: showBestScores();   break;
            case 4: printf("\nThanks for playing Number Quest. Goodbye!\n"); break;
        }
    } while (choice != 4);

    return 0;
}

/* Print the game banner */
void showTitle(void)
{
    printf("*****************************************\n");
    printf("*          NUMBER QUEST                 *\n");
    printf("*      Guess the Secret Number          *\n");
    printf("*****************************************\n");
}

/* Explain the rules */
void showInstructions(void)
{
    int i;

    printf("\n------------- HOW TO PLAY -------------\n");
    printf("1. Choose a difficulty level.\n");
    printf("2. The computer thinks of a secret number.\n");
    printf("3. Type your guess. You will be told if it is\n");
    printf("   TOO HIGH or TOO LOW.\n");
    printf("4. Find the number before your attempts run out.\n");
    printf("5. Fewer attempts used = higher score!\n\n");

    printf("%-8s %-10s %-10s %-10s\n", "Level", "Range", "Attempts", "Pts/attempt left");
    for (i = 0; i < NUM_LEVELS; i++) {
        printf("%-8s 1-%-8d %-10d %-10d\n",
               LEVEL_NAME[i], LEVEL_MAX[i], LEVEL_ATTEMPTS[i], LEVEL_POINTS[i]);
    }
    printf("---------------------------------------\n");
}

/* Show the best score of each level for this session */
void showBestScores(void)
{
    int i;

    printf("\n--------- BEST SCORES (this session) ---------\n");
    for (i = 0; i < NUM_LEVELS; i++) {
        printf("%-8s : %d\n", LEVEL_NAME[i], bestScore[i]);
    }
    printf("----------------------------------------------\n");
}

/*
 * Safely read an integer between min and max.
 * Uses fgets + strtol so letters or empty input never crash the program.
 * Keeps asking until the input is valid.
 */
int readInt(const char *prompt, int min, int max)
{
    char line[INPUT_SIZE];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            /* Input stream closed (Ctrl+D / Ctrl+Z): exit cleanly */
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }

        value = strtol(line, &end, 10);

        /* 'end == line' means no digits were read; the character after the
           number must be the newline, otherwise there was extra junk */
        if (end == line || (*end != '\n' && *end != '\0')) {
            printf("  Invalid input. Please enter a number.\n");
        } else if (value < min || value > max) {
            printf("  Please enter a number between %d and %d.\n", min, max);
        } else {
            return (int)value;
        }
    }
}

/* Ask the player for a level; returns index 0..2 */
int chooseLevel(void)
{
    int i;

    printf("\nSelect difficulty:\n");
    for (i = 0; i < NUM_LEVELS; i++) {
        printf("  %d. %-6s (1-%d, %d attempts)\n",
               i + 1, LEVEL_NAME[i], LEVEL_MAX[i], LEVEL_ATTEMPTS[i]);
    }
    return readInt("Enter level (1-3): ", 1, NUM_LEVELS) - 1;
}

/* Random number in the range 1..max */
int generateSecret(int max)
{
    return (rand() % max) + 1;
}

/* Score = attempts left * points per attempt for that level */
int calculateScore(int level, int attemptsLeft)
{
    return attemptsLeft * LEVEL_POINTS[level];
}

/* Play rounds until the player chooses to stop */
void playGame(void)
{
    int level, secret, maxNum, maxAttempts;
    int attempt, guess, won, score;
    char again;
    char line[INPUT_SIZE];

    do {
        level       = chooseLevel();
        maxNum      = LEVEL_MAX[level];
        maxAttempts = LEVEL_ATTEMPTS[level];
        secret      = generateSecret(maxNum);
        won         = 0;
        score       = 0;

        printf("\n%s level: I am thinking of a number between 1 and %d.\n",
               LEVEL_NAME[level], maxNum);
        printf("You have %d attempts. Good luck!\n\n", maxAttempts);

        for (attempt = 1; attempt <= maxAttempts; attempt++) {
            printf("[Attempt %d of %d] ", attempt, maxAttempts);
            guess = readInt("Your guess: ", 1, maxNum);

            if (guess == secret) {
                won = 1;
                score = calculateScore(level, maxAttempts - attempt);
                /* A correct guess on the last attempt would give 0 points,
                   so give a minimum of one point-unit for winning */
                if (score == 0) {
                    score = LEVEL_POINTS[level];
                }
                break;
            } else if (guess < secret) {
                printf("  Too LOW!  (%d attempts left)\n", maxAttempts - attempt);
            } else {
                printf("  Too HIGH! (%d attempts left)\n", maxAttempts - attempt);
            }
        }

        printf("\n---------------------------------------\n");
        if (won) {
            printf("  CONGRATULATIONS! You found %d in %d attempt(s)!\n",
                   secret, attempt);
            printf("  Score: %d\n", score);
            if (score > bestScore[level]) {
                bestScore[level] = score;
                printf("  NEW BEST SCORE for %s level!\n", LEVEL_NAME[level]);
            }
        } else {
            printf("  GAME OVER! You ran out of attempts.\n");
            printf("  The secret number was %d.\n", secret);
        }
        printf("---------------------------------------\n");

        /* Ask whether to play another round */
        printf("Play again? (y/n): ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return;
        }
        again = line[0];

    } while (again == 'y' || again == 'Y');
}