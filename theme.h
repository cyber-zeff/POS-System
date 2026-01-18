#ifndef THEME_H
#define THEME_H

#include "raylib.h"

// Professional Blue, Black, White Theme
// Primary Colors
#define THEME_PRIMARY       Color{30, 58, 138, 255}      // Deep Professional Blue
#define THEME_PRIMARY_LIGHT Color{59, 130, 246, 255}     // Lighter Blue for accents
#define THEME_DARK          Color{15, 23, 42, 255}       // Almost Black (Slate)
#define THEME_LIGHT         Color{248, 250, 252, 255}    // Off-White Background

// UI Element Colors
#define THEME_BG_PRIMARY    Color{255, 255, 255, 255}    // Pure White
#define THEME_BG_SECONDARY  Color{241, 245, 249, 255}    // Light Gray Background
#define THEME_BORDER        Color{203, 213, 225, 255}    // Light Border
#define THEME_BORDER_ACTIVE Color{59, 130, 246, 255}     // Blue Border for Active

// Text Colors
#define THEME_TEXT_PRIMARY  Color{15, 23, 42, 255}       // Dark text (Slate)
#define THEME_TEXT_SECONDARY Color{100, 116, 139, 255}   // Medium Gray
#define THEME_TEXT_LIGHT    Color{255, 255, 255, 255}    // White text

// Button Colors
#define THEME_BTN_PRIMARY   Color{30, 58, 138, 255}      // Primary Blue Button
#define THEME_BTN_SUCCESS   Color{22, 163, 74, 255}      // Green for success
#define THEME_BTN_DANGER    Color{220, 38, 38, 255}      // Red for danger/delete
#define THEME_BTN_WARNING   Color{234, 179, 8, 255}      // Yellow/Orange for warning
#define THEME_BTN_SECONDARY Color{100, 116, 139, 255}    // Gray for secondary actions

// Status Colors
#define THEME_SUCCESS       Color{22, 163, 74, 255}      // Green
#define THEME_ERROR         Color{220, 38, 38, 255}      // Red
#define THEME_WARNING       Color{234, 179, 8, 255}      // Yellow
#define THEME_INFO          Color{59, 130, 246, 255}     // Blue

// Table/List Colors
#define THEME_TABLE_HEADER  Color{30, 58, 138, 255}      // Deep Blue
#define THEME_TABLE_ROW1    Color{255, 255, 255, 255}    // White
#define THEME_TABLE_ROW2    Color{248, 250, 252, 255}    // Very Light Gray
#define THEME_TABLE_HOVER   Color{219, 234, 254, 255}    // Light Blue on hover

// Input Field Colors
#define THEME_INPUT_BG      Color{255, 255, 255, 255}    // White background
#define THEME_INPUT_FOCUS   Color{239, 246, 255, 255}    // Light blue when focused
#define THEME_INPUT_BORDER  Color{203, 213, 225, 255}    // Light gray border

#endif // THEME_H
