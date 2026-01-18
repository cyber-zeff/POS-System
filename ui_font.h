#ifndef UI_FONT_H
#define UI_FONT_H

#include "raylib.h"

// Global font variable
extern Font customFont;
extern bool fontLoaded;

// Font sizes
#define FONT_SIZE_SMALL  16
#define FONT_SIZE_NORMAL 20
#define FONT_SIZE_LARGE  24
#define FONT_SIZE_HEADER 32

// Initialize custom font
void LoadCustomFont();
void UnloadCustomFont();

// Helper function to draw text with custom font
void DrawTextCustom(const char* text, int posX, int posY, int fontSize, Color color);
int MeasureTextCustom(const char* text, int fontSize);

#endif // UI_FONT_H
