/*
 * Hangman Word Game
 * Concepts: strings, arrays, loops, functions
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define WORD_COUNT 10
#define WORD_LEN   20
#define MAX_WRONG  6

/* ---------- function prototypes ---------- */
void drawHangman(int wrong);
void showWord(const char shown[]);
char readLetter(void);
int  playGame(const char word[], const char hint[]);

/* draws the gallows; one more body part for every wrong guess */
void drawHangman(int wrong)
{
    printf("\n  +---+\n");
    printf("  |   |\n");
    printf("  %c   |\n", wrong >= 1 ? 'O' : ' ');
    printf(" %c%c%c  |\n", wrong >= 3 ? '/' : ' ',
                           wrong >= 2 ? '|' : ' ',
                           wrong >= 4 ? '\\' : ' ');
    printf(" %c %c  |\n", wrong >= 5 ? '/' : ' ',
                          wrong >= 6 ? '\\' : ' ');
    printf("      |\n");
    printf("=========\n");
}

/* prints the word with a space between the characters */
void showWord(const char shown[])
{
    int i;
    printf("Word: ");
    for (i = 0; shown[i] != '\0'; i++)
        printf("%c ", shown[i]);
    printf("\n");
}

/* repeats until the player types exactly one alphabet */
char readLetter(void)
{
    char input[50];

    while (1) {
        printf("Guess a letter: ");
        if (scanf("%49s", input) != 1)
            exit(0);
        if (strlen(input) == 1 && isalpha((unsigned char)input[0]))
            return (char)tolower((unsigned char)input[0]);
        printf("Please enter a single letter (a-z).\n");
    }
}

/* plays one round; returns 1 for a win and 0 for a loss */
int playGame(const char word[], const char hint[])
{
    char shown[WORD_LEN];
    int used[26] = {0};
    int length = strlen(word);
    int wrong = 0, found, i;
    char letter;

    for (i = 0; i < length; i++)
        shown[i] = '_';
    shown[length] = '\0';

    printf("\nHint: %s (%d letters)\n", hint, length);

    while (wrong < MAX_WRONG && strcmp(shown, word) != 0) {
        drawHangman(wrong);
        showWord(shown);
        printf("Chances left: %d\n", MAX_WRONG - wrong);

        letter = readLetter();
        if (used[letter - 'a']) {
            printf("You already guessed '%c'.\n", letter);
            continue;
        }
        used[letter - 'a'] = 1;

        found = 0;
        for (i = 0; i < length; i++) {
            if (word[i] == letter) {
                shown[i] = letter;
                found = 1;
            }
        }

        if (found) {
            printf("Correct!\n");
        } else {
            wrong++;
            printf("Wrong guess!\n");
        }
    }

    if (strcmp(shown, word) == 0) {
        showWord(shown);
        printf("\nYou WIN! The word is \"%s\".\n", word);
        return 1;
    }
    drawHangman(wrong);
    printf("\nGame over! The word was \"%s\".\n", word);
    return 0;
}

int main(void)
{
    char words[WORD_COUNT][WORD_LEN] = {
        "computer", "keyboard", "program", "compiler", "variable",
        "elephant", "giraffe", "banana", "college", "library"
    };
    char hints[WORD_COUNT][WORD_LEN] = {
        "Machine", "Input device", "Set of instructions", "Translator",
        "Stores a value", "Animal", "Animal", "Fruit",
        "Place of study", "Place with books"
    };
    char again[10];
    int index, wins = 0, games = 0;

    srand((unsigned)time(NULL));
    printf("===== HANGMAN WORD GAME =====\n");

    do {
        index = rand() % WORD_COUNT;
        wins += playGame(words[index], hints[index]);
        games++;
        printf("Score: %d win(s) in %d game(s)\n", wins, games);
        printf("Play again? (y/n): ");
        if (scanf("%9s", again) != 1)
            break;
    } while (again[0] == 'y' || again[0] == 'Y');

    printf("Thank you for playing.\n");
    return 0;
}
