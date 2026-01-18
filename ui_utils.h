#ifndef UI_UTILS_H
#define UI_UTILS_H

#include "raylib.h"
#include <string>

using namespace std;

// ----------------- Utility Functions -----------------
string GetCurrentDate();
void ClearInputs();

// ----------------- UI Helper Functions -----------------
void DrawInputBox(const char* label, Rectangle rect, char* buffer, int maxSize, int fieldIndex);
void DrawButton(Rectangle rect, const char* text, Color color = BLUE);
bool IsButtonPressed(Rectangle rect);
void HandleTextInput(char* buffer, int maxSize, int fieldIndex);
void HandleTabNavigation();

#endif // UI_UTILS_H
