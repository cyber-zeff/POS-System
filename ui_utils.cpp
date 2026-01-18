#include "ui_utils.h"
#include "global_state.h"
#include "theme.h"
#include "ui_font.h"
#include <ctime>
#include <cstring>

using namespace std;

// ----------------- Utility Functions -----------------
string GetCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[20];
    sprintf(buffer, "%04d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
    return string(buffer);
}

void ClearInputs() {
    productNameInput[0] = '\0';
    productCategoryInput[0] = '\0';
    productPriceInput[0] = '\0';
    productStockInput[0] = '\0';
    productCostInput[0] = '\0';
    productIdInput[0] = '\0';
    
    customerNameInput[0] = '\0';
    customerPhoneInput[0] = '\0';
    customerEmailInput[0] = '\0';
    
    supplierNameInput[0] = '\0';
    supplierPhoneInput[0] = '\0';
    supplierEmailInput[0] = '\0';
    supplierProductsInput[0] = '\0';
    
    saleProductIdInput[0] = '\0';
    saleQuantityInput[0] = '\0';
    saleCustomerIdInput[0] = '\0';
    
    expenseDescInput[0] = '\0';
    expenseAmountInput[0] = '\0';
    
    searchInput[0] = '\0';
}

// ----------------- UI Helper Functions -----------------
void DrawInputBox(const char* label, Rectangle rect, char* buffer, int maxSize, int fieldIndex) {
    DrawTextCustom(label, rect.x, rect.y - 25, 16, THEME_TEXT_SECONDARY);
    
    bool isFocused = (currentFocusField == fieldIndex);
    
    DrawRectangleRec(rect, isFocused ? THEME_INPUT_FOCUS : THEME_INPUT_BG);
    DrawRectangleLinesEx(rect, 2, isFocused ? THEME_BORDER_ACTIVE : THEME_BORDER);
    DrawTextCustom(buffer, rect.x + 10, rect.y + 10, 18, THEME_TEXT_PRIMARY);
    
    // Draw cursor if focused
    if (isFocused && ((int)(GetTime() * 2) % 2 == 0)) {
        int textWidth = MeasureTextCustom(buffer, 18);
        DrawTextCustom("_", rect.x + 10 + textWidth, rect.y + 10, 18, THEME_BORDER_ACTIVE);
    }
    
    // Click to focus
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        if (CheckCollisionPointRec(mousePos, rect)) {
            currentFocusField = fieldIndex;
        }
    }
}

void DrawButton(Rectangle rect, const char* text, Color color) {
    DrawRectangleRec(rect, color);
    int textWidth = MeasureTextCustom(text, 18);
    DrawTextCustom(text, rect.x + (rect.width - textWidth) / 2, rect.y + 12, 18, THEME_TEXT_LIGHT);
}

bool IsButtonPressed(Rectangle rect) {
    Vector2 mousePos = GetMousePosition();
    if (CheckCollisionPointRec(mousePos, rect)) {
        DrawRectangleLinesEx(rect, 3, THEME_PRIMARY_LIGHT);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            return true;
        }
    }
    return false;
}

void HandleTextInput(char* buffer, int maxSize, int fieldIndex) {
    // Only handle input if this field is focused
    if (currentFocusField != fieldIndex) return;
    
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32) && (key <= 125) && (strlen(buffer) < maxSize - 1)) {
            int len = strlen(buffer);
            buffer[len] = (char)key;
            buffer[len + 1] = '\0';
        }
        key = GetCharPressed();
    }
    
    if (IsKeyPressed(KEY_BACKSPACE) && strlen(buffer) > 0) {
        buffer[strlen(buffer) - 1] = '\0';
    }
}

void HandleTabNavigation() {
    if (IsKeyPressed(KEY_TAB)) {
        currentFocusField++;
        if (currentFocusField >= maxFocusFields) {
            currentFocusField = 0;
        }
    }
    if (IsKeyPressed(KEY_ENTER)) {
        currentFocusField++;
        if (currentFocusField >= maxFocusFields) {
            currentFocusField = maxFocusFields - 1; // Stay on last field
        }
    }
}
