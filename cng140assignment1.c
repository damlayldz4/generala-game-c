#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Damla Yildiz
// 2640746

int roll_a_dice();
int play_user(int);
int play_computer(int);
int score_sheet(int a, int b, int c, int d, int e);

int main() {

    /*I used a pre-test loop (while loop), which checks the condition before running the code inside.
     A post-test loop (do-while loop) runs the code once before checking the condition.  */

    srand(time(NULL));
    int N;

    printf("Welcome to Generala game.\n");
    printf("Let's get started!\n");
    printf("\nHow many rounds would you like to play? ");
    scanf("%d", &N);

    int totalU = 0, totalC = 0;
    int counter = 1;
    int output1 = 0, output2 = 0;
    int firstUserRoll1 = roll_a_dice();
    int firstUserRoll2 = roll_a_dice();
    int firstCompRoll1 = roll_a_dice();
    int firstCompRoll2 = roll_a_dice();

    // Ensure the initial dice sums are different to decide who starts first
    while (firstUserRoll1 + firstUserRoll2 == firstCompRoll1 + firstCompRoll2) {
        firstUserRoll1 = roll_a_dice();
        firstUserRoll2 = roll_a_dice();
        firstCompRoll1 = roll_a_dice();
        firstCompRoll2 = roll_a_dice();
    }

    printf("\nI have rolled the dice and got %d and %d!\n", firstCompRoll1, firstCompRoll2);
    printf("I have rolled the dice for you and you got %d and %d!\n", firstUserRoll1, firstUserRoll2);

    int stop_generala = 1;
    while (counter <= N && stop_generala != 0) {
        // Decide the turn order based on initial rolls
        if (firstUserRoll1 + firstUserRoll2 > firstCompRoll1 + firstCompRoll2) {
            printf("\nRound %d -------- Your Turn:\n", counter);
            printf("=====================================================================================\n");

            output1 = play_user(totalU);
            totalU += output1;
            if (output1 == 50) {
                stop_generala = 0;  // Stop if player gets Generala
            }
            printf("\nRound %d -------- My Turn:\n", counter);
            printf("=====================================================================================\n");

            output2 = play_computer(totalC);
            totalC += output2;
            if (output2 == 50) {
                stop_generala = 0;  // Stop if computer gets Generala
            }
        } else {
            printf("\nRound %d -------- My Turn:\n", counter);
            printf("=====================================================================================\n");

            output2 = play_computer(totalC);
            totalC += output2;
            if (output2 == 50) {
                stop_generala = 0;
            }
            printf("\nRound %d -------- Your Turn:\n", counter);
            printf("=====================================================================================\n");

            output1 = play_user(totalU);
            totalU += output1;
            if (output1 == 50) {
                stop_generala = 0;
            }
        }

        printf("\nOur scoresheet after round %d:\n", counter);
        printf("===============================\n");
        printf("My score \t Your score\n");
        printf("%d \t\t %d\n", totalC, totalU);
        counter++;
    }

    printf("\n================== FINAL RESULT ==================\n");
    if (totalU > totalC)
        printf("YOU ARE THE WINNER!\n");
    else if (totalU < totalC)
        printf("I AM THE WINNER!\n");
    else
        printf("WE HAVE THE SAME SCORE!\n");

    return 0;
}

int roll_a_dice() {

    /* The random number is of type int.  */

    // Returns a random number between 1 and 6
    return 1 + rand() % 6;
}

int play_user(int totalU) {

    /* The return type of this function is int.  */

    int d1 = roll_a_dice();
    int d2 = roll_a_dice();
    int d3 = roll_a_dice();
    int d4 = roll_a_dice();
    int d5 = roll_a_dice();

    int stay1, stay2;
    char choice;
    int stop = 0;
    int two_times_on_a_turn = 0;
    int score;

    printf("You got -> [Dice 1]:%d [Dice 2]:%d [Dice 3]:%d [Dice 4]:%d [Dice 5]:%d\n", d1, d2, d3, d4, d5);
    score = score_sheet(d1, d2, d3, d4, d5);
    if (score == 50) {
        printf("Generala! ");
        printf("Your score: %d Total score: %d\n", score, (totalU + score));
        return score;
    }
    printf("Your score: %d Total score: %d\n", score, (totalU + score));

    // Allow up to 2 re-rolls if the player chooses to roll again
    while (!stop && two_times_on_a_turn < 2) {

        printf("Shall I roll for you (Y/N)? ");
        scanf(" %c", &choice);

        if (choice == 'Y') {
            printf("Which two do you want to keep? (Enter two numbers between 1-5): ");
            scanf("%d %d", &stay1, &stay2);
            two_times_on_a_turn++;

            // Re-roll the dice that are not kept
            if ((stay1 == 1 && stay2 == 2) || (stay1 == 2 && stay2 == 1)) {
                d3 = roll_a_dice();
                d4 = roll_a_dice();
                d5 = roll_a_dice();
            } else if ((stay1 == 1 && stay2 == 3) || (stay1 == 3 && stay2 == 1)) {
                d2 = roll_a_dice();
                d4 = roll_a_dice();
                d5 = roll_a_dice();
            } else if ((stay1 == 2 && stay2 == 3) || (stay1 == 3 && stay2 == 2)) {
                d1 = roll_a_dice();
                d4 = roll_a_dice();
                d5 = roll_a_dice();
            } else if ((stay1 == 1 && stay2 == 4) || (stay1 == 4 && stay2 == 1)) {
                d2 = roll_a_dice();
                d5 = roll_a_dice();
                d3 = roll_a_dice();
            } else if ((stay1 == 1 && stay2 == 5) || (stay1 == 5 && stay2 == 1)) {
                d2 = roll_a_dice();
                d4 = roll_a_dice();
                d3 = roll_a_dice();
            } else if ((stay1 == 2 && stay2 == 4) || (stay1 == 4 && stay2 == 2)) {
                d1 = roll_a_dice();
                d3 = roll_a_dice();
                d5 = roll_a_dice();
            } else if ((stay1 == 2 && stay2 == 5) || (stay1 == 5 && stay2 == 2)) {
                d1 = roll_a_dice();
                d4 = roll_a_dice();
                d3 = roll_a_dice();
            } else if ((stay1 == 4 && stay2 == 3) || (stay1 == 3 && stay2 == 4)) {
                d1 = roll_a_dice();
                d2 = roll_a_dice();
                d5 = roll_a_dice();
            } else if ((stay1 == 5 && stay2 == 3) || (stay1 == 3 && stay2 == 5)) {
                d1 = roll_a_dice();
                d4 = roll_a_dice();
                d2 = roll_a_dice();
            } else if ((stay1 == 4 && stay2 == 5) || (stay1 == 5 && stay2 == 4)) {
                d1 = roll_a_dice();
                d2 = roll_a_dice();
                d3 = roll_a_dice();
            } else {
                printf("Invalid dice selection.\n");
            }
        } else if (choice == 'N') {
            stop = 1;
        } else {
            printf("Invalid input. Please enter Y or N.\n");
        }
        score = score_sheet(d1, d2, d3, d4, d5);
        printf("You got -> [Dice 1]:%d [Dice 2]:%d [Dice 3]:%d [Dice 4]:%d [Dice 5]:%d\n", d1, d2, d3, d4, d5);
        if (score == 50) {
            printf("Generala! ");
            printf("Your score: %d Total score: %d\n", score, (totalU + score));
            return score;
        }
        printf("Your score: %d Total score: %d\n", score, (totalU + score));
    }

    return score;
}

int play_computer(int totalC) {
    // Roll five dice for the computer's turn
    int d1 = roll_a_dice();
    int d2 = roll_a_dice();
    int d3 = roll_a_dice();
    int d4 = roll_a_dice();
    int d5 = roll_a_dice();

    printf("I rolled -> [Dice 1]:%d [Dice 2]:%d [Dice 3]:%d [Dice 4]:%d [Dice 5]:%d\n", d1, d2, d3, d4, d5);

    // Check for 4 of a kind (four dice with the same value)
    int target = 0; //the value we have the same as the others
    int outlier_index = 0; // index of different value
    int found = 0; //it will become 2 if we find 4 same value

    if (d1 == d2 && d1 == d3 && d1 == d4 && d5 != d1) {
        target = d1;
        outlier_index = 5;
        found = 1;
    } else if (d1 == d2 && d1 == d3 && d1 == d5 && d4 != d1) {
        target = d1;
        outlier_index = 4;
        found = 1;
    } else if (d1 == d2 && d1 == d4 && d1 == d5 && d3 != d1) {
        target = d1;
        outlier_index = 3;
        found = 1;
    } else if (d1 == d3 && d1 == d4 && d1 == d5 && d2 != d1) {
        target = d1;
        outlier_index = 2;
        found = 1;
    } else if (d2 == d3 && d2 == d4 && d2 == d5 && d1 != d2) {
        target = d2;
        outlier_index = 1;
        found = 1;
    }

    // If four dice match, re-roll the odd one out up to 2 times
    int re_rolls = 0;
    if (found) {
        while (re_rolls < 2) {
            int new_val = roll_a_dice();

            if (outlier_index == 1)
                d1 = new_val;
            else if (outlier_index == 2)
                d2 = new_val;
            else if (outlier_index == 3)
                d3 = new_val;
            else if (outlier_index == 4)
                d4 = new_val;
            else if (outlier_index == 5)
                d5 = new_val;

            if (new_val == target)
                re_rolls = 2;
            else
                re_rolls++;
        }
    }

    int score = score_sheet(d1, d2, d3, d4, d5);
    printf("My score: %d Total score: %d\n", score, (totalC + score));
    if (score == 50) {
        printf("Generala! ");
        return 50;
    }
    return score;
}

int score_sheet(int a, int b, int c, int d, int e) {
    // Generala: All dice are the same
    if (a == b && a == c && a == d && a == e) {
        return 50;
    }
        // 4 of a kind: Four dice have the same value
    else if ((a == b && a == c && a == d) ||
             (a == b && a == c && a == e) ||
             (a == b && a == d && a == e) ||
             (a == c && a == d && a == e) ||
             (b == c && b == d && b == e)) {
        return 40;
    }
        // Full House: Three of a kind and a pair
    else if ((a == b && a == c && d == e) ||
             (a == b && a == d && c == e) ||
             (a == b && a == e && c == d) ||
             (a == c && a == d && b == e) ||
             (a == c && a == e && b == d) ||
             (a == d && a == e && b == c) ||
             (b == c && b == d && a == e) ||
             (b == c && b == e && a == d) ||
             (b == d && b == e && a == c) ||
             (c == d && c == e && a == b)) {
        return 30;
    }
        // Straight: Consecutive numbers in ascending order
    else if (a < b && b < c && c < d && d < e) {
        return 20;
    }
        // Other combinations: Calculate score based on pairs or three-of-a-kind
    else {
        int count6 = (a == 6) + (b == 6) + (c == 6) + (d == 6) + (e == 6);
        if (count6 >= 2)
            return 6 * count6;

        int count5 = (a == 5) + (b == 5) + (c == 5) + (d == 5) + (e == 5);
        if (count5 >= 2)
            return 5 * count5;

        int count4 = (a == 4) + (b == 4) + (c == 4) + (d == 4) + (e == 4);
        if (count4 >= 2)
            return 4 * count4;

        int count3 = (a == 3) + (b == 3) + (c == 3) + (d == 3) + (e == 3);
        if (count3 >= 2)
            return 3 * count3;

        int count2 = (a == 2) + (b == 2) + (c == 2) + (d == 2) + (e == 2);
        if (count2 >= 2)
            return 2 * count2;

        int count1 = (a == 1) + (b == 1) + (c == 1) + (d == 1) + (e == 1);
        if (count1 >= 2)
            return 1 * count1;

        return 1; // Any other combination
    }
}
