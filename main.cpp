#include "raylib.h"
#include "data_structures.h"
#include "global_state.h"
#include "file_io.h"
#include "ui_utils.h"
#include "screens.h"
#include "ui_font.h"

// ----------------- Main -----------------
int main() {
    InitWindow(1000, 750, "Smart Retail POS & Inventory Management System");
    SetTargetFPS(60);
    
    // Set text line spacing for better readability
    SetTextLineSpacing(20);
    
    // Load custom font
    LoadCustomFont();
    
    // Create data directory if it doesn't exist
    #ifdef _WIN32
        system("if not exist data mkdir data");
        system("if not exist fonts mkdir fonts");
    #else
        system("mkdir -p data");
        system("mkdir -p fonts");
    #endif
    
    LoadAllData();
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        
        switch (currentScreen) {
            case LOGIN:
                DrawLoginScreen();
                break;
            case REGISTER:
                DrawRegisterScreen();
                break;
            case MAIN_MENU:
                DrawMainMenu();
                break;
            case INVENTORY:
                DrawInventoryScreen();
                break;
            case INVENTORY_ADD:
                DrawInventoryAddScreen();
                break;
            case INVENTORY_EDIT:
                DrawInventoryEditScreen();
                break;
            case POS:
                DrawPOSScreen();
                break;
            case CUSTOMERS:
                DrawCustomersScreen();
                break;
            case CUSTOMERS_ADD:
                DrawCustomersAddScreen();
                break;
            case SUPPLIERS:
                DrawSuppliersScreen();
                break;
            case SUPPLIERS_ADD:
                DrawSuppliersAddScreen();
                break;
            case DASHBOARD:
                DrawDashboardScreen();
                break;
            case REPORTS:
                DrawReportsScreen();
                break;
            case EXPENSES:
                DrawExpensesScreen();
                break;
            case EXPENSES_ADD:
                DrawExpensesAddScreen();
                break;
            case PENDING_ORDERS:
                DrawPendingOrdersScreen();
                break;
            case SETTINGS:
                DrawSettingsScreen();
                break;
            default:
                break;
        }
        
        EndDrawing();
    }
    
    SaveAllData();
    UnloadCustomFont();
    CloseWindow();
    
    return 0;
}
