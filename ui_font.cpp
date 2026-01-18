#include "ui_font.h"
#include <stdio.h>

Font customFont = { 0 };
bool fontLoaded = false;

void LoadCustomFont() {
    // Try to load Poppins font from multiple locations
    const char* fontPaths[] = {
        "fonts/Poppins-Regular.ttf",
        "Poppins-Regular.ttf",
        "C:/Windows/Fonts/segoeui.ttf",  // Fallback to Segoe UI (Windows default)
        "C:/Windows/Fonts/arial.ttf"      // Fallback to Arial
    };
    
    for (int i = 0; i < 4; i++) {
        customFont = LoadFontEx(fontPaths[i], 48, 0, 250);  // Load at 48px for crisp rendering
        if (customFont.texture.id > 0) {
            fontLoaded = true;
            SetTextureFilter(customFont.texture, TEXTURE_FILTER_POINT);  // Point filter for crisp text
            printf("Font loaded: %s\n", fontPaths[i]);
            return;
        }
    }
    
    // If no font loaded, use default
    printf("Using default font\n");
    fontLoaded = false;
}

void UnloadCustomFont() {
    if (fontLoaded) {
        UnloadFont(customFont);
    }
}

void DrawTextCustom(const char* text, int posX, int posY, int fontSize, Color color) {
    if (fontLoaded) {
        DrawTextEx(customFont, text, (Vector2){(float)posX, (float)posY}, (float)fontSize, 0, color);
    } else {
        DrawText(text, posX, posY, fontSize, color);
    }
}

int MeasureTextCustom(const char* text, int fontSize) {
    if (fontLoaded) {
        Vector2 textSize = MeasureTextEx(customFont, text, (float)fontSize, 0);
        return (int)textSize.x;
    } else {
        return MeasureText(text, fontSize);
    }
}
