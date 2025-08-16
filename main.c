#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUTTON_WIDTH 70
#define BUTTON_HEIGHT 60
#define BUTTON_SPACING 10
#define MAX_INPUT_LENGTH 100
#define ROUNDNESS_BUTTON 0.5f
#define ROUNDNESS_DISPLAY 0.2f

typedef struct {
    Rectangle rect;
    const char *label;
    bool isOperator;
} Button;

//evaluation block
double evaluateExpression(const char *expr) {
    double result = 0, num = 0;
    char op = '+';
    const char *p = expr;

    while (*p) {
        if (*p >= '0' && *p <= '9') {
            num = strtod(p, (char **)&p);
            switch (op) {
                case '+': result += num; break;
                case '-': result -= num; break;
                case '*': result *= num; break;
                case '/': if (num != 0) result /= num; break;
                case '%': result = (int)result % (int)num; break;
            }
        } else {
            op = *p;
            p++;
        }
    }
    return result;
}



int main(void) {
    InitWindow(350, 500, "Raylib Calculator");
    SetTargetFPS(60);

    Rectangle display = { 25, 30, 300, 80 };
    char input[MAX_INPUT_LENGTH] = "";
    char resultText[MAX_INPUT_LENGTH] = "";
    const char *labels[5][4] = {
        {"C", "<-", "", ""},   
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"0", "%", "=", "+"}
    };

    Button buttons[5][4];
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 4; col++) {
            if (strcmp(labels[row][col], "") == 0) continue;
            buttons[row][col].rect = (Rectangle){
                25 + col * (BUTTON_WIDTH + BUTTON_SPACING),
                130 + row * (BUTTON_HEIGHT + BUTTON_SPACING),
                BUTTON_WIDTH,
                BUTTON_HEIGHT
            };
            buttons[row][col].label = labels[row][col];

            if (strchr("+-*/%=", labels[row][col][0]) || strcmp(labels[row][col], "=") == 0)
                buttons[row][col].isOperator = true;
            else
                buttons[row][col].isOperator = false;
        }
    }

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mouse = GetMousePosition();
            for (int row = 0; row < 5; row++) {
                for (int col = 0; col < 4; col++) {
                    if (strcmp(labels[row][col], "") == 0) continue;
                    if (CheckCollisionPointRec(mouse, buttons[row][col].rect)) {
                        const char *label = buttons[row][col].label;

                        if (strcmp(label, "=") == 0) {
                            double result = evaluateExpression(input);
                            snprintf(resultText, sizeof(resultText), "%.2f", result);
                            strcpy(input, resultText);
                        } 
                        else if (strcmp(label, "C") == 0) {
                            input[0] = '\0';
                        } 
                        else if (strcmp(label, "<-") == 0) {
                            int len = strlen(input);
                            if (len > 0) input[len - 1] = '\0';
                        } 
                        else {
                            if (strlen(input) + strlen(label) < MAX_INPUT_LENGTH) {
                                strcat(input, label);
                            }
                        }
                    }
                }
            }
        }

        //drawing part-->

        BeginDrawing();
        ClearBackground(VIOLET);

        DrawRectangleRounded(display, ROUNDNESS_DISPLAY, 10, LIGHTGRAY);
        DrawRectangleRoundedLines(display, ROUNDNESS_DISPLAY, 10,  BLACK);

        int textWidth = MeasureText(input, 30);
        DrawText(input, display.x + display.width - textWidth - 10, display.y + 30, 30, BLACK);

        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 4; col++) {
                if (strcmp(labels[row][col], "") == 0) continue;

                Color btnColor = buttons[row][col].isOperator ? ORANGE : SKYBLUE;

                DrawRectangleRounded(buttons[row][col].rect, ROUNDNESS_BUTTON, 10, btnColor);
                DrawRectangleRoundedLines(buttons[row][col].rect, ROUNDNESS_BUTTON, 10, BLACK);

                DrawText(
                    buttons[row][col].label,
                    buttons[row][col].rect.x + 22,
                    buttons[row][col].rect.y + 20,
                    20,
                    BLACK
                );
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
