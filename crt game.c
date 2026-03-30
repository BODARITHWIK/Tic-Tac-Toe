#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_INPUT 20

char board[3][3];
int currentPlayer = 1;
int gameOver = 0;
int score1 = 0, score2 = 0;
int currentRound = 1, rounds = 1;

char player1[MAX_INPUT] = "";
char player2[MAX_INPUT] = "";
char roundInput[3] = "";
int inputStage = 0;

int confettiY[60];

// Reset Board
void ResetBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';

    gameOver = 0;
}

// Full Reset
void ResetGameFull() {
    score1 = score2 = 0;
    currentRound = 1;
    rounds = 1;
    currentPlayer = 1;
    ResetBoard();
}

// Draw Board
void DrawBoard() {
    for (int i = 1; i < 3; i++) {
        DrawLine(0, i * 200, 600, i * 200, BLACK);
        DrawLine(i * 200, 0, i * 200, 600, BLACK);
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                DrawText("X", j * 200 + 80, i * 200 + 60, 80, BLUE);
            } else if (board[i][j] == 'O') {
                DrawText("O", j * 200 + 80, i * 200 + 60, 80, RED);
            }
        }
    }
}

// Winner Check
int CheckWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) return 1;

        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i]) return 1;
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) return 1;

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) return 1;

    return 0;
}

// Draw Check
int CheckDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') return 0;

    return 1;
}

int main() {

    InitWindow(600, 700, "Tic Tac Toe Pro");
    SetTargetFPS(60);

    srand(time(NULL));

    for (int i = 0; i < 60; i++)
        confettiY[i] = rand() % 700;

    ResetBoard();

    while (!WindowShouldClose()) {

        int key = GetCharPressed();
        while (key > 0) {

            if (inputStage == 0 && strlen(player1) < MAX_INPUT - 1)
                strncat(player1, (char[]){(char)key, '\0'}, 1);

            else if (inputStage == 1 && strlen(player2) < MAX_INPUT - 1)
                strncat(player2, (char[]){(char)key, '\0'}, 1);

            else if (inputStage == 2 && strlen(roundInput) < 2)
                strncat(roundInput, (char[]){(char)key, '\0'}, 1);

            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (inputStage == 0 && strlen(player1) > 0)
                player1[strlen(player1)-1] = '\0';
            else if (inputStage == 1 && strlen(player2) > 0)
                player2[strlen(player2)-1] = '\0';
            else if (inputStage == 2 && strlen(roundInput) > 0)
                roundInput[strlen(roundInput)-1] = '\0';
        }

        if (IsKeyPressed(KEY_ENTER)) {
            if (inputStage == 0 && strlen(player1) > 0) inputStage++;
            else if (inputStage == 1 && strlen(player2) > 0) inputStage++;
            else if (inputStage == 2 && strlen(roundInput) > 0) {
                rounds = atoi(roundInput);
                inputStage++;
            }
        }

        // Game Logic
        if (inputStage == 3 && !gameOver) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mouse = GetMousePosition();

                if (mouse.y < 600) {
                    int row = mouse.y / 200;
                    int col = mouse.x / 200;

                    if (board[row][col] == ' ') {

                        if (currentPlayer == 1) {
                            board[row][col] = 'X';
                            currentPlayer = 2;
                        } else {
                            board[row][col] = 'O';
                            currentPlayer = 1;
                        }

                        if (CheckWinner()) {
                            gameOver = 1;
                            if (currentPlayer == 2) score1++;
                            else score2++;
                        }
                        else if (CheckDraw()) {
                            gameOver = 2;
                        }
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (inputStage == 0) {
            DrawText("Enter Player 1 Name:", 150, 200, 20, BLACK);
            DrawText(player1, 150, 250, 30, BLUE);
        }
        else if (inputStage == 1) {
            DrawText("Enter Player 2 Name:", 150, 200, 20, BLACK);
            DrawText(player2, 150, 250, 30, RED);
        }
        else if (inputStage == 2) {
            DrawText("Enter Rounds:", 200, 200, 20, BLACK);
            DrawText(roundInput, 250, 250, 30, GREEN);
        }
        else if (inputStage == 3) {

            DrawBoard();

            DrawText(TextFormat("%s: %d", player1, score1), 20, 620, 20, BLUE);
            DrawText(TextFormat("%s: %d", player2, score2), 350, 620, 20, RED);
            DrawText(TextFormat("Round %d/%d", currentRound, rounds), 220, 650, 20, BLACK);

            if (gameOver == 1)
                DrawText("Round Over!", 220, 300, 30, GREEN);
            else if (gameOver == 2)
                DrawText("Round Draw!", 230, 300, 30, GRAY);

            if (gameOver) {
                if (currentRound < rounds) {
                    DrawText("Press R for Next Round", 150, 350, 20, BLACK);

                    if (IsKeyPressed(KEY_R)) {
                        currentRound++;
                        ResetBoard();
                        currentPlayer = 1;
                    }
                } else {
                    currentRound++;
                }
            }

            if (currentRound > rounds) {

                char *winner;

                if (score1 > score2) winner = player1;
                else if (score2 > score1) winner = player2;
                else winner = "DRAW";

                if (strcmp(winner, "DRAW") != 0) {

                    DrawText(TextFormat("%s IS WINNER!", winner), 40, 80, 50, GREEN);

                    DrawRectangle(250, 200, 100, 100, GOLD);
                    DrawRectangle(270, 300, 60, 20, DARKBROWN);
                    DrawRectangle(280, 320, 40, 20, BROWN);

                    for (int i = 0; i < 60; i++) {
                        confettiY[i] += 3;
                        if (confettiY[i] > 700) confettiY[i] = 0;

                        DrawCircle((i * 10) % 600, confettiY[i], 5,
                                   (Color){rand()%255, rand()%255, rand()%255, 255});
                    }

                } else {
                    DrawText("MATCH DRAW!", 150, 200, 40, GRAY);
                }

                DrawText("Press N - Play Again", 170, 420, 20, BLACK);
                DrawText("Press M - Main Menu", 180, 460, 20, DARKGRAY);

                if (IsKeyPressed(KEY_N)) ResetGameFull();

                if (IsKeyPressed(KEY_M)) {
                    ResetGameFull();
                    inputStage = 0;
                    player1[0] = '\0';
                    player2[0] = '\0';
                    roundInput[0] = '\0';
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}