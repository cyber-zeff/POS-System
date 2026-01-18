#include "screens.h"
#include "global_state.h"
#include "ui_utils.h"
#include "file_io.h"
#include "theme.h"
#include "raylib.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

using namespace std;

// ----------------- Screen Drawing Functions -----------------
void DrawLoginScreen() {
    ClearBackground(THEME_LIGHT);
    
    // Header
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("SMART RETAIL POS SYSTEM", 250, 25, 32, WHITE);
    
    // Login Box
    DrawRectangle(300, 150, 400, 400, WHITE);
    DrawRectangleLinesEx(Rectangle{300, 150, 400, 400}, 3, THEME_PRIMARY);
    
    DrawText("LOGIN", 460, 180, 28, THEME_PRIMARY);
    
    // Username
    DrawText("Username:", 330, 240, 20, THEME_TABLE_HEADER);
    Rectangle usernameRect = {330, 270, 340, 40};
    DrawRectangleRec(usernameRect, THEME_BORDER);
    DrawRectangleLinesEx(usernameRect, 2, passwordMode ? GRAY : BLUE);
    DrawText(usernameInput.c_str(), 340, 280, 20, BLACK);
    
    // Password
    DrawText("Password:", 330, 330, 20, THEME_TABLE_HEADER);
    Rectangle passwordRect = {330, 360, 340, 40};
    DrawRectangleRec(passwordRect, THEME_BORDER);
    DrawRectangleLinesEx(passwordRect, 2, passwordMode ? BLUE : GRAY);
    string maskedPassword(passwordInput.length(), '*');
    DrawText(maskedPassword.c_str(), 340, 370, 20, BLACK);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawText(errorMessage.c_str(), 320, 420, 20, RED);
    }
    
    // Login Button
    Rectangle loginBtn = {350, 440, 150, 45};
    DrawButton(loginBtn, "LOGIN", THEME_BTN_SUCCESS);
    if (IsButtonPressed(loginBtn)) {
        if (users.find(usernameInput) != users.end() && 
            users[usernameInput].password == passwordInput) {
            loggedIn = true;
            currentUser = usernameInput;
            currentUserRole = users[usernameInput].role;
            currentUserWallet = users[usernameInput].wallet;
            currentScreen = MAIN_MENU;
            usernameInput = "";
            passwordInput = "";
            errorMessage = "";
        } else {
            errorMessage = "Invalid credentials!";
            errorMessageTime = GetTime();
        }
    }
    
    // Register Button
    Rectangle registerBtn = {520, 440, 150, 45};
    DrawButton(registerBtn, "REGISTER", BLUE);
    if (IsButtonPressed(registerBtn)) {
        currentScreen = REGISTER;
        usernameInput = "";
        passwordInput = "";
        errorMessage = "";
    }
    
    DrawText("Default: admin/admin", 390, 500, 20, GRAY);
    DrawText("Press TAB to switch fields", 370, 520, 20, GRAY);
    
    // Input handling
    if (IsKeyPressed(KEY_TAB)) {
        passwordMode = !passwordMode;
    }
    
    if (!passwordMode) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125)) {
                usernameInput += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !usernameInput.empty()) {
            usernameInput.pop_back();
        }
    } else {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125)) {
                passwordInput += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !passwordInput.empty()) {
            passwordInput.pop_back();
        }
    }
    
    if (IsKeyPressed(KEY_ENTER)) {
        if (users.find(usernameInput) != users.end() && 
            users[usernameInput].password == passwordInput) {
            loggedIn = true;
            currentUser = usernameInput;
            currentUserRole = users[usernameInput].role;
            currentUserWallet = users[usernameInput].wallet;
            currentScreen = MAIN_MENU;
            usernameInput = "";
            passwordInput = "";
            errorMessage = "";
        } else {
            errorMessage = "Invalid credentials!";
            errorMessageTime = GetTime();
        }
    }
}

void DrawRegisterScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("USER REGISTRATION", 310, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = LOGIN;
        registerUsernameInput = "";
        registerPasswordInput = "";
        registerConfirmPasswordInput = "";
        errorMessage = "";
    }
    
    DrawRectangle(250, 120, 500, 500, WHITE);
    DrawRectangleLinesEx(Rectangle{250, 120, 500, 500}, 3, THEME_PRIMARY);
    
    DrawText("Create New Account", 390, 150, 24, THEME_PRIMARY);
    DrawText("(Sales User - Starting Wallet: $100)", 300, 185, 20, GRAY);
    
    maxFocusFields = 3;
    HandleTabNavigation();
    
    DrawInputBox("Username:*", Rectangle{280, 240, 440, 40}, (char*)registerUsernameInput.c_str(), 64, 0);
    if (currentFocusField == 0) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && registerUsernameInput.length() < 63) {
                registerUsernameInput += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !registerUsernameInput.empty()) {
            registerUsernameInput.pop_back();
        }
    }
    
    DrawInputBox("Password:*", Rectangle{280, 320, 440, 40}, (char*)string(registerPasswordInput.length(), '*').c_str(), 64, 1);
    if (currentFocusField == 1) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && registerPasswordInput.length() < 63) {
                registerPasswordInput += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !registerPasswordInput.empty()) {
            registerPasswordInput.pop_back();
        }
    }
    
    DrawInputBox("Confirm Password:*", Rectangle{280, 400, 440, 40}, (char*)string(registerConfirmPasswordInput.length(), '*').c_str(), 64, 2);
    if (currentFocusField == 2) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && registerConfirmPasswordInput.length() < 63) {
                registerConfirmPasswordInput += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !registerConfirmPasswordInput.empty()) {
            registerConfirmPasswordInput.pop_back();
        }
    }
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(280, 480, 440, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{280, 480, 440, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 290, 490, 20, RED);
    }
    
    Rectangle registerBtn = {350, 540, 300, 50};
    DrawButton(registerBtn, "CREATE ACCOUNT", THEME_BTN_SUCCESS);
    if (IsButtonPressed(registerBtn)) {
        if (registerUsernameInput.empty()) {
            errorMessage = "Username is required!";
            errorMessageTime = GetTime();
        } else if (users.find(registerUsernameInput) != users.end()) {
            errorMessage = "Username already exists!";
            errorMessageTime = GetTime();
        } else if (registerPasswordInput.length() < 4) {
            errorMessage = "Password must be at least 4 characters!";
            errorMessageTime = GetTime();
        } else if (registerPasswordInput != registerConfirmPasswordInput) {
            errorMessage = "Passwords do not match!";
            errorMessageTime = GetTime();
        } else {
            User newUser;
            newUser.id = nextUserId++;
            newUser.username = registerUsernameInput;
            newUser.password = registerPasswordInput;
            newUser.role = "sales";
            newUser.wallet = 100.0;
            users[registerUsernameInput] = newUser;
            SaveUsers();
            
            currentScreen = LOGIN;
            registerUsernameInput = "";
            registerPasswordInput = "";
            registerConfirmPasswordInput = "";
            errorMessage = "";
            currentFocusField = 0;
        }
    }
}

void DrawMainMenu() {
    ClearBackground(THEME_LIGHT);
    
    // Header
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("MAIN MENU", 400, 25, 32, WHITE);
    
    // User info and logout
    DrawText(TextFormat("User: %s (%s)", currentUser.c_str(), currentUserRole.c_str()), 
             20, 25, 22, WHITE);
    DrawText(TextFormat("Wallet: $%.2f", currentUserWallet), 20, 50, 20, YELLOW);
    
    Rectangle logoutBtn = {850, 20, 130, 40};
    DrawButton(logoutBtn, "LOGOUT", RED);
    if (IsButtonPressed(logoutBtn)) {
        loggedIn = false;
        currentScreen = LOGIN;
        currentUser = "";
        currentUserRole = "";
        currentUserWallet = 0;
    }
    
    // Menu buttons
    int startY = 120;
    int spacing = 80;
    
    Rectangle inventoryBtn = {300, (float)(startY), 400, 60};
    DrawButton(inventoryBtn, "INVENTORY MANAGEMENT", BLUE);
    if (IsButtonPressed(inventoryBtn)) currentScreen = INVENTORY;
    
    Rectangle posBtn = {300, (float)(startY) + spacing, 400, 60};
    DrawButton(posBtn, "POINT OF SALE (POS)", THEME_BTN_SUCCESS);
    if (IsButtonPressed(posBtn)) currentScreen = POS;
    
    Rectangle customersBtn = {300, (float)(startY) + spacing*2, 400, 60};
    DrawButton(customersBtn, "CUSTOMER MANAGEMENT", THEME_PRIMARY_LIGHT);
    if (IsButtonPressed(customersBtn)) currentScreen = CUSTOMERS;
    
    Rectangle suppliersBtn = {300, (float)(startY) + spacing*3, 400, 60};
    DrawButton(suppliersBtn, "SUPPLIER MANAGEMENT", THEME_BTN_WARNING);
    if (IsButtonPressed(suppliersBtn)) currentScreen = SUPPLIERS;
    
    Rectangle dashboardBtn = {300, (float)(startY) + spacing*4, 400, 60};
    DrawButton(dashboardBtn, "DASHBOARD & ANALYTICS", THEME_PRIMARY);
    if (IsButtonPressed(dashboardBtn)) currentScreen = DASHBOARD;
    
    Rectangle reportsBtn = {300, (float)(startY) + spacing*5, 400, 60};
    DrawButton(reportsBtn, "REPORTS", THEME_PRIMARY_LIGHT);
    if (IsButtonPressed(reportsBtn)) currentScreen = REPORTS;

    Rectangle expensesBtn = {300, (float)(startY) + spacing*6, 400, 60};
    DrawButton(expensesBtn, "EXPENSE TRACKER", RED);
    if (IsButtonPressed(expensesBtn)) currentScreen = EXPENSES;
    
    Rectangle ordersBtn = {300, (float)(startY) + spacing*7, 400, 60};
    DrawButton(ordersBtn, "PENDING ORDERS (QUEUE)", THEME_PRIMARY);
    if (IsButtonPressed(ordersBtn)) currentScreen = PENDING_ORDERS;
    
    Rectangle settingsBtn = {300, (float)(startY) + spacing*8, 400, 60};
    DrawButton(settingsBtn, "SETTINGS & BACKUP", THEME_TABLE_HEADER);
    if (IsButtonPressed(settingsBtn)) currentScreen = SETTINGS;
    
    // Footer
    DrawText("Developed by: Zumair Shamsi (24k-2040) & Huzaifa Zafar (24k-2044)", 180, 720, 22, GRAY);
}

void DrawInventoryScreen() {
    ClearBackground(THEME_LIGHT);
    
    // Header
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("INVENTORY MANAGEMENT", 280, 25, 32, WHITE);
    
    // Back button
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
    }
    
    // Add Product button
    Rectangle addBtn = {850, 20, 130, 40};
    DrawButton(addBtn, "+ ADD", THEME_BTN_SUCCESS);
    if (IsButtonPressed(addBtn)) {
        currentScreen = INVENTORY_ADD;
        ClearInputs();
    }
    
    // Search bar
    DrawText("Search:", 20, 100, 22, THEME_TABLE_HEADER);
    Rectangle searchRect = {100, 95, 250, 35};
    
    bool searchFocused = false;
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        if (CheckCollisionPointRec(mousePos, searchRect)) {
            searchFocused = true;
        }
    }
    
    DrawRectangleRec(searchRect, searchFocused ? THEME_INPUT_FOCUS : WHITE);
    DrawRectangleLinesEx(searchRect, 2, searchFocused ? BLUE : THEME_BORDER);
    DrawText(searchInput, 105, 103, 22, BLACK);
    
    if (searchFocused || strlen(searchInput) > 0) {
        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && (strlen(searchInput) < 63)) {
                int len = strlen(searchInput);
                searchInput[len] = (char)key;
                searchInput[len + 1] = '\0';
            }
            key = GetCharPressed();
        }
        
        if (IsKeyPressed(KEY_BACKSPACE) && strlen(searchInput) > 0) {
            searchInput[strlen(searchInput) - 1] = '\0';
        }
    }
    
    // Product list header
    DrawRectangle(20, 150, 960, 40, THEME_TABLE_HEADER);
    DrawText("ID", 40, 160, 22, WHITE);
    DrawText("NAME", 120, 160, 22, WHITE);
    DrawText("CATEGORY", 320, 160, 22, WHITE);
    DrawText("PRICE", 480, 160, 22, WHITE);
    DrawText("STOCK", 600, 160, 22, WHITE);
    DrawText("COST", 710, 160, 22, WHITE);
    DrawText("ACTIONS", 850, 160, 22, WHITE);
    
    // Product list
    int yPos = 200;
    int count = 0;
    for (auto& p : products) {
        if (strlen(searchInput) > 0) {
            string search = searchInput;
            transform(search.begin(), search.end(), search.begin(), ::tolower);
            string name = p.second.name;
            transform(name.begin(), name.end(), name.begin(), ::tolower);
            if (name.find(search) == string::npos) continue;
        }
        
        if (yPos > 680) break;
        
        Color bgColor = (count % 2 == 0) ? WHITE : THEME_TABLE_ROW2;
        DrawRectangle(20, yPos - 5, 960, 45, bgColor);
        
        Color stockColor = (p.second.stock < 10) ? RED : BLACK;
        
        DrawText(TextFormat("%d", p.second.id), 40, yPos, 22, BLACK);
        DrawText(p.second.name.c_str(), 120, yPos, 22, BLACK);
        DrawText(p.second.category.c_str(), 320, yPos, 22, BLACK);
        DrawText(TextFormat("$%.2f", p.second.price), 480, yPos, 22, BLACK);
        DrawText(TextFormat("%d", p.second.stock), 600, yPos, 22, stockColor);
        DrawText(TextFormat("$%.2f", p.second.cost), 710, yPos, 22, BLACK);
        
        Rectangle editBtn = {820, (float)(yPos - 3), 60, 30};
        DrawButton(editBtn, "Edit", BLUE);
        if (IsButtonPressed(editBtn)) {
            selectedProductId = p.second.id;
            sprintf(productNameInput, "%s", p.second.name.c_str());
            sprintf(productCategoryInput, "%s", p.second.category.c_str());
            sprintf(productPriceInput, "%.2f", p.second.price);
            sprintf(productStockInput, "%d", p.second.stock);
            sprintf(productCostInput, "%.2f", p.second.cost);
            currentScreen = INVENTORY_EDIT;
        }
        
        Rectangle delBtn = {890, (float)(yPos - 3), 70, 30};
        DrawButton(delBtn, "Delete", RED);
        if (IsButtonPressed(delBtn)) {
            products.erase(p.second.id);
            SaveProducts();
            break;
        }
        
        yPos += 50;
        count++;
    }
    
    DrawText(TextFormat("Total Products: %d", (int)products.size()), 20, 710, 22, THEME_TABLE_HEADER);
}

void DrawInventoryAddScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("ADD NEW PRODUCT", 340, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = INVENTORY;
        ClearInputs();
        currentFocusField = 0;
        errorMessage = "";
    }
    
    // Set max fields for tab navigation
    maxFocusFields = 5;
    HandleTabNavigation();
    
    // Input form
    int startX = 250;
    int startY = 120;
    int spacing = 70;
    
    DrawInputBox("Product Name:*", Rectangle{(float)(startX), (float)(startY), 500, 40}, productNameInput, 64, 0);
    HandleTextInput(productNameInput, 64, 0);
    
    DrawInputBox("Category:", Rectangle{(float)(startX), (float)(startY) + spacing, 500, 40}, productCategoryInput, 64, 1);
    HandleTextInput(productCategoryInput, 64, 1);
    
    DrawInputBox("Price ($):*", Rectangle{(float)(startX), (float)(startY) + spacing*2, 500, 40}, productPriceInput, 32, 2);
    HandleTextInput(productPriceInput, 32, 2);
    
    DrawInputBox("Stock Quantity:*", Rectangle{(float)(startX), (float)(startY) + spacing*3, 500, 40}, productStockInput, 32, 3);
    HandleTextInput(productStockInput, 32, 3);
    
    DrawInputBox("Cost ($):", Rectangle{(float)(startX), (float)(startY) + spacing*4, 500, 40}, productCostInput, 32, 4);
    HandleTextInput(productCostInput, 32, 4);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(250, 490, 500, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{250, 490, 500, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 260, 500, 22, RED);
    }
    
    // Save button
    Rectangle saveBtn = {350, 550, 300, 50};
    DrawButton(saveBtn, "SAVE PRODUCT", THEME_BTN_SUCCESS);
    if (IsButtonPressed(saveBtn)) {
        if (strlen(productNameInput) == 0) {
            errorMessage = "Product name is required!";
            errorMessageTime = GetTime();
        } else if (strlen(productPriceInput) == 0 || atof(productPriceInput) <= 0) {
            errorMessage = "Valid price is required!";
            errorMessageTime = GetTime();
        } else if (strlen(productStockInput) == 0 || atoi(productStockInput) < 0) {
            errorMessage = "Valid stock quantity is required!";
            errorMessageTime = GetTime();
        } else {
            Product p;
            p.id = nextProductId++;
            p.name = productNameInput;
            p.category = productCategoryInput;
            p.price = atof(productPriceInput);
            p.stock = atoi(productStockInput);
            p.cost = atof(productCostInput);
            products[p.id] = p;
            SaveProducts();
            currentScreen = INVENTORY;
            ClearInputs();
            currentFocusField = 0;
            errorMessage = "";
        }
    }
}

void DrawInventoryEditScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("EDIT PRODUCT", 360, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = INVENTORY;
        ClearInputs();
        selectedProductId = -1;
        currentFocusField = 0;
        errorMessage = "";
    }
    
    maxFocusFields = 5;
    HandleTabNavigation();
    
    int startX = 250;
    int startY = 120;
    int spacing = 70;
    
    DrawInputBox("Product Name:*", Rectangle{(float)(startX), (float)(startY), 500, 40}, productNameInput, 64, 0);
    HandleTextInput(productNameInput, 64, 0);
    
    DrawInputBox("Category:", Rectangle{(float)(startX), (float)(startY) + spacing, 500, 40}, productCategoryInput, 64, 1);
    HandleTextInput(productCategoryInput, 64, 1);
    
    DrawInputBox("Price ($):*", Rectangle{(float)(startX), (float)(startY) + spacing*2, 500, 40}, productPriceInput, 32, 2);
    HandleTextInput(productPriceInput, 32, 2);
    
    DrawInputBox("Stock Quantity:*", Rectangle{(float)(startX), (float)(startY) + spacing*3, 500, 40}, productStockInput, 32, 3);
    HandleTextInput(productStockInput, 32, 3);
    
    DrawInputBox("Cost ($):", Rectangle{(float)(startX), (float)(startY) + spacing*4, 500, 40}, productCostInput, 32, 4);
    HandleTextInput(productCostInput, 32, 4);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(250, 490, 500, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{250, 490, 500, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 260, 500, 22, RED);
    }
    
    Rectangle updateBtn = {350, 550, 300, 50};
    DrawButton(updateBtn, "UPDATE PRODUCT", THEME_PRIMARY);
    if (IsButtonPressed(updateBtn)) {
        if (strlen(productNameInput) == 0) {
            errorMessage = "Product name is required!";
            errorMessageTime = GetTime();
        } else if (strlen(productPriceInput) == 0 || atof(productPriceInput) <= 0) {
            errorMessage = "Valid price is required!";
            errorMessageTime = GetTime();
        } else if (strlen(productStockInput) == 0 || atoi(productStockInput) < 0) {
            errorMessage = "Valid stock quantity is required!";
            errorMessageTime = GetTime();
        } else if (products.find(selectedProductId) != products.end()) {
            products[selectedProductId].name = productNameInput;
            products[selectedProductId].category = productCategoryInput;
            products[selectedProductId].price = atof(productPriceInput);
            products[selectedProductId].stock = atoi(productStockInput);
            products[selectedProductId].cost = atof(productCostInput);
            SaveProducts();
            currentScreen = INVENTORY;
            ClearInputs();
            selectedProductId = -1;
            currentFocusField = 0;
            errorMessage = "";
        }
    }
}

void DrawPOSScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("POINT OF SALE (POS)", 320, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
        currentFocusField = 0;
    }
    
    maxFocusFields = 3;
    HandleTabNavigation();
    
    // Left side - Sale form
    DrawRectangle(20, 100, 460, 620, WHITE);
    DrawRectangleLinesEx(Rectangle{20, 100, 460, 620}, 2, THEME_PRIMARY);
    
    DrawText("NEW SALE", 200, 120, 24, THEME_PRIMARY);
    
    DrawInputBox("Product ID:", Rectangle{40, 180, 420, 40}, saleProductIdInput, 32, 0);
    HandleTextInput(saleProductIdInput, 32, 0);
    
    DrawInputBox("Quantity:", Rectangle{40, 250, 420, 40}, saleQuantityInput, 32, 1);
    HandleTextInput(saleQuantityInput, 32, 1);
    
    DrawInputBox("Customer ID (0 for walk-in):", Rectangle{40, 320, 420, 40}, saleCustomerIdInput, 32, 2);
    HandleTextInput(saleCustomerIdInput, 32, 2);
    
    // Calculate preview
    if (strlen(saleProductIdInput) > 0 && strlen(saleQuantityInput) > 0) {
        int pid = atoi(saleProductIdInput);
        int qty = atoi(saleQuantityInput);
        
        if (products.find(pid) != products.end()) {
            Product& p = products[pid];
            float total = p.price * qty;
            
            DrawRectangle(40, 400, 420, 120, Color{230, 255, 230, 255});
            DrawText("SALE PREVIEW:", 50, 410, 22, THEME_BTN_SUCCESS);
            DrawText(TextFormat("Product: %s", p.name.c_str()), 50, 440, 20, BLACK);
            DrawText(TextFormat("Unit Price: $%.2f", p.price), 50, 465, 20, BLACK);
            DrawText(TextFormat("Total: $%.2f", total), 50, 490, 20, THEME_BTN_SUCCESS);
            
            if (p.stock < qty) {
                DrawText("INSUFFICIENT STOCK!", 50, 515, 20, RED);
            }
        } else {
            DrawText("Product not found!", 50, 420, 22, RED);
        }
    }
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(40, 540, 420, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{40, 540, 420, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 50, 550, 20, RED);
    }
    
    Rectangle completeSaleBtn = {140, 640, 220, 50};
    DrawButton(completeSaleBtn, "COMPLETE SALE", THEME_BTN_SUCCESS);
    if (IsButtonPressed(completeSaleBtn)) {
        int pid = atoi(saleProductIdInput);
        int qty = atoi(saleQuantityInput);
        int cid = atoi(saleCustomerIdInput);
        
        if (strlen(saleProductIdInput) == 0 || strlen(saleQuantityInput) == 0) {
            errorMessage = "Product ID and Quantity required!";
            errorMessageTime = GetTime();
        } else if (products.find(pid) == products.end()) {
            errorMessage = "Product not found!";
            errorMessageTime = GetTime();
        } else if (qty <= 0) {
            errorMessage = "Invalid quantity!";
            errorMessageTime = GetTime();
        } else if (products[pid].stock < qty) {
            errorMessage = "Insufficient stock!";
            errorMessageTime = GetTime();
        } else {
            Product& p = products[pid];
            
            Sale s;
            s.id = nextSaleId++;
            s.productId = pid;
            s.productName = p.name;
            s.customerId = cid;
            s.quantity = qty;
            s.unitPrice = p.price;
            s.total = p.price * qty;
            s.date = GetCurrentDate();
            
            sales.push_back(s);
            p.stock -= qty;
            
            // Update customer total purchases
            if (customers.find(cid) != customers.end()) {
                customers[cid].totalPurchases += s.total;
            }
            
            // Push to undo stack
            UndoAction undo;
            undo.actionType = "SALE";
            undo.sale = s;
            undoStack.push(undo);
            
            SaveProducts();
            SaveSales();
            SaveCustomers();
            
            ClearInputs();
            currentFocusField = 0;
            errorMessage = "";
        }
    }
    
    // Right side - Recent sales
    DrawRectangle(500, 100, 480, 620, WHITE);
    DrawRectangleLinesEx(Rectangle{500, 100, 480, 620}, 2, THEME_PRIMARY);
    
    DrawText("RECENT SALES", 660, 120, 24, THEME_PRIMARY);
    
    // Sales list header
    DrawRectangle(510, 160, 460, 35, THEME_TABLE_HEADER);
    DrawText("ID", 520, 168, 20, WHITE);
    DrawText("PRODUCT", 580, 168, 20, WHITE);
    DrawText("QTY", 740, 168, 20, WHITE);
    DrawText("TOTAL", 810, 168, 20, WHITE);
    DrawText("DATE", 900, 168, 20, WHITE);
    
    int yPos = 205;
    int count = 0;
    for (int i = sales.size() - 1; i >= 0 && count < 11; i--, count++) {
        Color bgColor = (count % 2 == 0) ? THEME_TABLE_ROW1 : WHITE;
        DrawRectangle(510, yPos - 5, 460, 40, bgColor);
        
        DrawText(TextFormat("%d", sales[i].id), 520, yPos, 20, BLACK);
        DrawText(sales[i].productName.substr(0, 15).c_str(), 580, yPos, 20, BLACK);
        DrawText(TextFormat("%d", sales[i].quantity), 740, yPos, 20, BLACK);
        DrawText(TextFormat("$%.2f", sales[i].total), 810, yPos, 20, THEME_BTN_SUCCESS);
        DrawText(sales[i].date.c_str(), 900, yPos, 14, GRAY);
        
        yPos += 45;
    }
    
    // Undo button
    Rectangle undoBtn = {840, 655, 130, 50};
    DrawButton(undoBtn, "UNDO LAST", THEME_BTN_WARNING);
    if (IsButtonPressed(undoBtn) && !undoStack.empty()) {
        UndoAction undo = undoStack.top();
        undoStack.pop();
        
        if (undo.actionType == "SALE") {
            // Remove last sale
            for (int i = sales.size() - 1; i >= 0; i--) {
                if (sales[i].id == undo.sale.id) {
                    // Restore stock
                    if (products.find(undo.sale.productId) != products.end()) {
                        products[undo.sale.productId].stock += undo.sale.quantity;
                    }
                    // Update customer
                    if (customers.find(undo.sale.customerId) != customers.end()) {
                        customers[undo.sale.customerId].totalPurchases -= undo.sale.total;
                    }
                    sales.erase(sales.begin() + i);
                    break;
                }
            }
            SaveProducts();
            SaveSales();
            SaveCustomers();
        }
    }
}

void DrawCustomersScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("CUSTOMER MANAGEMENT", 280, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
    }
    
    Rectangle addBtn = {850, 20, 130, 40};
    DrawButton(addBtn, "+ ADD", THEME_BTN_SUCCESS);
    if (IsButtonPressed(addBtn)) {
        currentScreen = CUSTOMERS_ADD;
        ClearInputs();
    }
    
    // Customer list header
    DrawRectangle(20, 100, 960, 40, THEME_TABLE_HEADER);
    DrawText("ID", 40, 110, 22, WHITE);
    DrawText("NAME", 120, 110, 22, WHITE);
    DrawText("PHONE", 380, 110, 22, WHITE);
    DrawText("EMAIL", 560, 110, 22, WHITE);
    DrawText("TOTAL PURCHASES", 760, 110, 22, WHITE);
    
    int yPos = 150;
    int count = 0;
    for (auto& c : customers) {
        if (yPos > 680) break;
        
        Color bgColor = (count % 2 == 0) ? WHITE : THEME_TABLE_ROW2;
        DrawRectangle(20, yPos - 5, 960, 45, bgColor);
        
        DrawText(TextFormat("%d", c.second.id), 40, yPos, 22, BLACK);
        DrawText(c.second.name.c_str(), 120, yPos, 22, BLACK);
        DrawText(c.second.phone.c_str(), 380, yPos, 22, BLACK);
        DrawText(c.second.email.c_str(), 560, yPos, 22, BLACK);
        DrawText(TextFormat("$%.2f", c.second.totalPurchases), 760, yPos, 22, THEME_BTN_SUCCESS);
        
        Rectangle delBtn = {890, (float)(yPos - 3), 80, 30};
        DrawButton(delBtn, "Delete", RED);
        if (IsButtonPressed(delBtn)) {
            customers.erase(c.second.id);
            SaveCustomers();
            break;
        }
        
        yPos += 50;
        count++;
    }
    
    DrawText(TextFormat("Total Customers: %d", (int)customers.size()), 20, 710, 22, THEME_TABLE_HEADER);
}

void DrawCustomersAddScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("ADD NEW CUSTOMER", 320, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = CUSTOMERS;
        ClearInputs();
        currentFocusField = 0;
        errorMessage = "";
    }
    
    maxFocusFields = 3;
    HandleTabNavigation();
    
    int startX = 250;
    int startY = 150;
    int spacing = 80;
    
    DrawInputBox("Customer Name:*", Rectangle{(float)(startX), (float)(startY), 500, 40}, customerNameInput, 64, 0);
    HandleTextInput(customerNameInput, 64, 0);
    
    DrawInputBox("Phone:", Rectangle{(float)(startX), (float)(startY) + spacing, 500, 40}, customerPhoneInput, 32, 1);
    HandleTextInput(customerPhoneInput, 32, 1);
    
    DrawInputBox("Email:", Rectangle{(float)(startX), (float)(startY) + spacing*2, 500, 40}, customerEmailInput, 64, 2);
    HandleTextInput(customerEmailInput, 64, 2);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(250, 440, 500, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{250, 440, 500, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 260, 450, 22, RED);
    }
    
    Rectangle saveBtn = {350, 500, 300, 50};
    DrawButton(saveBtn, "SAVE CUSTOMER", THEME_BTN_SUCCESS);
    if (IsButtonPressed(saveBtn)) {
        if (strlen(customerNameInput) == 0) {
            errorMessage = "Customer name is required!";
            errorMessageTime = GetTime();
        } else {
            Customer c;
            c.id = nextCustomerId++;
            c.name = customerNameInput;
            c.phone = customerPhoneInput;
            c.email = customerEmailInput;
            c.totalPurchases = 0;
            customers[c.id] = c;
            SaveCustomers();
            currentScreen = CUSTOMERS;
            ClearInputs();
            currentFocusField = 0;
            errorMessage = "";
        }
    }
}

void DrawSuppliersScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("SUPPLIER MANAGEMENT", 280, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
    }
    
    Rectangle addBtn = {850, 20, 130, 40};
    DrawButton(addBtn, "+ ADD", THEME_BTN_SUCCESS);
    if (IsButtonPressed(addBtn)) {
        currentScreen = SUPPLIERS_ADD;
        ClearInputs();
    }
    
    DrawRectangle(20, 100, 960, 40, THEME_TABLE_HEADER);
    DrawText("ID", 40, 110, 22, WHITE);
    DrawText("NAME", 120, 110, 22, WHITE);
    DrawText("PHONE", 360, 110, 22, WHITE);
    DrawText("EMAIL", 540, 110, 22, WHITE);
    DrawText("PRODUCTS", 740, 110, 22, WHITE);
    
    int yPos = 150;
    int count = 0;
    for (auto& s : suppliers) {
        if (yPos > 680) break;
        
        Color bgColor = (count % 2 == 0) ? WHITE : THEME_TABLE_ROW2;
        DrawRectangle(20, yPos - 5, 960, 45, bgColor);
        
        DrawText(TextFormat("%d", s.second.id), 40, yPos, 22, BLACK);
        DrawText(s.second.name.c_str(), 120, yPos, 22, BLACK);
        DrawText(s.second.phone.c_str(), 360, yPos, 22, BLACK);
        DrawText(s.second.email.c_str(), 540, yPos, 22, BLACK);
        DrawText(s.second.productsSupplied.substr(0, 20).c_str(), 740, yPos, 22, BLACK);
        
        Rectangle delBtn = {890, (float)(yPos - 3), 80, 30};
        DrawButton(delBtn, "Delete", RED);
        if (IsButtonPressed(delBtn)) {
            suppliers.erase(s.second.id);
            SaveSuppliers();
            break;
        }
        
        yPos += 50;
        count++;
    }
    
    DrawText(TextFormat("Total Suppliers: %d", (int)suppliers.size()), 20, 710, 22, THEME_TABLE_HEADER);
}

void DrawSuppliersAddScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("ADD NEW SUPPLIER", 320, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = SUPPLIERS;
        ClearInputs();
        currentFocusField = 0;
        errorMessage = "";
    }
    
    maxFocusFields = 4;
    HandleTabNavigation();
    
    int startX = 250;
    int startY = 130;
    int spacing = 75;
    
    DrawInputBox("Supplier Name:*", Rectangle{(float)(startX), (float)(startY), 500, 40}, supplierNameInput, 64, 0);
    HandleTextInput(supplierNameInput, 64, 0);
    
    DrawInputBox("Phone:", Rectangle{(float)(startX), (float)(startY) + spacing, 500, 40}, supplierPhoneInput, 32, 1);
    HandleTextInput(supplierPhoneInput, 32, 1);
    
    DrawInputBox("Email:", Rectangle{(float)(startX), (float)(startY) + spacing*2, 500, 40}, supplierEmailInput, 64, 2);
    HandleTextInput(supplierEmailInput, 64, 2);
    
    DrawInputBox("Products Supplied:", Rectangle{(float)(startX), (float)(startY) + spacing*3, 500, 40}, supplierProductsInput, 128, 3);
    HandleTextInput(supplierProductsInput, 128, 3);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(250, 470, 500, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{250, 470, 500, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 260, 480, 22, RED);
    }
    
    Rectangle saveBtn = {350, 530, 300, 50};
    DrawButton(saveBtn, "SAVE SUPPLIER", THEME_BTN_SUCCESS);
    if (IsButtonPressed(saveBtn)) {
        if (strlen(supplierNameInput) == 0) {
            errorMessage = "Supplier name is required!";
            errorMessageTime = GetTime();
        } else {
            Supplier s;
            s.id = nextSupplierId++;
            s.name = supplierNameInput;
            s.phone = supplierPhoneInput;
            s.email = supplierEmailInput;
            s.productsSupplied = supplierProductsInput;
            suppliers[s.id] = s;
            SaveSuppliers();
            currentScreen = SUPPLIERS;
            ClearInputs();
            currentFocusField = 0;
            errorMessage = "";
        }
    }
}

void DrawDashboardScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("DASHBOARD & ANALYTICS", 280, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) currentScreen = MAIN_MENU;
    
    // Calculate stats
    float totalRevenue = 0;
    float totalCost = 0;
    int totalSales = sales.size();
    int lowStockCount = 0;
    
    for (auto& s : sales) {
        totalRevenue += s.total;
    }
    
    for (auto& p : products) {
        totalCost += p.second.cost * p.second.stock;
        if (p.second.stock < 10) lowStockCount++;
    }
    
    float profit = totalRevenue - totalCost;
    
    // Stats cards
    DrawRectangle(40, 110, 220, 140, THEME_PRIMARY_LIGHT);
    DrawText("TOTAL REVENUE", 65, 125, 22, WHITE);
    DrawText(TextFormat("$%.2f", totalRevenue), 80, 170, 28, WHITE);
    DrawText(TextFormat("%d sales", totalSales), 95, 215, 20, WHITE);
    
    DrawRectangle(280, 110, 220, 140, LIME);
    DrawText("TOTAL PRODUCTS", 295, 125, 22, WHITE);
    DrawText(TextFormat("%d", (int)products.size()), 360, 170, 28, WHITE);
    DrawText(TextFormat("%d categories", (int)products.size() > 0 ? 3 : 0), 320, 215, 20, WHITE);
    
    DrawRectangle(520, 110, 220, 140, GOLD);
    DrawText("CUSTOMERS", 570, 125, 22, WHITE);
    DrawText(TextFormat("%d", (int)customers.size()), 600, 170, 28, WHITE);
    DrawText("registered", 585, 215, 20, WHITE);
    
    DrawRectangle(760, 110, 220, 140, THEME_BTN_WARNING);
    DrawText("LOW STOCK ALERT", 775, 125, 22, WHITE);
    DrawText(TextFormat("%d", lowStockCount), 850, 170, 28, WHITE);
    DrawText("items < 10", 820, 215, 20, WHITE);
    
    // Best selling products
    DrawText("BEST SELLING PRODUCTS", 40, 280, 22, THEME_PRIMARY);
    DrawRectangle(40, 310, 460, 380, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 310, 460, 380}, 2, THEME_BORDER);
    
    map<int, int> productSalesCount;
    for (auto& s : sales) {
        productSalesCount[s.productId] += s.quantity;
    }
    
    vector<pair<int, int>> sortedProducts;
    for (auto& p : productSalesCount) {
        sortedProducts.push_back(make_pair(p.second, p.first));
    }
    sort(sortedProducts.rbegin(), sortedProducts.rend());
    
    int yPos = 330;
    int rank = 1;
    for (size_t i = 0; i < sortedProducts.size() && i < 8; i++) {
        int prodId = sortedProducts[i].second;
        int qtySold = sortedProducts[i].first;
        
        if (products.find(prodId) != products.end()) {
            DrawText(TextFormat("%d. %s", rank, products[prodId].name.c_str()), 
                    60, yPos, 22, BLACK);
            DrawText(TextFormat("Sold: %d", qtySold), 360, yPos, 22, THEME_BTN_SUCCESS);
            yPos += 40;
            rank++;
        }
    }
    
    // Low stock alert
    DrawText("LOW STOCK ALERT", 540, 280, 22, RED);
    DrawRectangle(540, 310, 440, 380, WHITE);
    DrawRectangleLinesEx(Rectangle{540, 310, 440, 380}, 2, THEME_BORDER);
    
    yPos = 330;
    for (auto& p : products) {
        if (p.second.stock < 10 && yPos < 650) {
            DrawText(TextFormat("%s - Only %d left!", 
                    p.second.name.c_str(), p.second.stock), 
                    560, yPos, 22, RED);
            yPos += 40;
        }
    }
    
    if (yPos == 330) {
        DrawText("All products well stocked!", 600, 400, 22, THEME_BTN_SUCCESS);
    }
}

void DrawReportsScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("REPORTS & ANALYTICS", 300, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) currentScreen = MAIN_MENU;
    
    // Sales Summary
    DrawText("SALES SUMMARY", 40, 110, 24, THEME_PRIMARY);
    DrawRectangle(40, 145, 460, 250, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 145, 460, 250}, 2, THEME_BORDER);
    
    float totalRevenue = 0;
    float todayRevenue = 0;
    string today = GetCurrentDate();
    
    for (auto& s : sales) {
        totalRevenue += s.total;
        if (s.date == today) {
            todayRevenue += s.total;
        }
    }
    
    DrawText(TextFormat("Total Sales: %d", (int)sales.size()), 60, 165, 20, BLACK);
    DrawText(TextFormat("Total Revenue: $%.2f", totalRevenue), 60, 205, 20, THEME_BTN_SUCCESS);
    DrawText(TextFormat("Today's Revenue: $%.2f", todayRevenue), 60, 245, 20, BLUE);
    DrawText(TextFormat("Average Sale: $%.2f", 
            sales.size() > 0 ? totalRevenue / sales.size() : 0), 60, 285, 20, BLACK);
    
    float avgDailySales = sales.size() > 0 ? totalRevenue / 30 : 0;
    DrawText(TextFormat("Est. Monthly Revenue: $%.2f", avgDailySales * 30), 60, 325, 20, THEME_PRIMARY_LIGHT);
    
    // Inventory Summary
    DrawText("INVENTORY SUMMARY", 540, 110, 24, THEME_PRIMARY);
    DrawRectangle(540, 145, 440, 250, WHITE);
    DrawRectangleLinesEx(Rectangle{540, 145, 440, 250}, 2, THEME_BORDER);
    
    int totalStock = 0;
    float inventoryValue = 0;
    int lowStock = 0;
    
    for (auto& p : products) {
        totalStock += p.second.stock;
        inventoryValue += p.second.price * p.second.stock;
        if (p.second.stock < 10) lowStock++;
    }
    
    DrawText(TextFormat("Total Products: %d", (int)products.size()), 560, 165, 20, BLACK);
    DrawText(TextFormat("Total Stock Units: %d", totalStock), 560, 205, 20, BLACK);
    DrawText(TextFormat("Inventory Value: $%.2f", inventoryValue), 560, 245, 20, THEME_BTN_SUCCESS);
    DrawText(TextFormat("Low Stock Items: %d", lowStock), 560, 285, 20, RED);
    DrawText(TextFormat("Suppliers: %d", (int)suppliers.size()), 560, 325, 20, BLACK);
    
    // Customer Stats
    DrawText("CUSTOMER STATISTICS", 40, 420, 24, THEME_PRIMARY);
    DrawRectangle(40, 455, 940, 250, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 455, 940, 250}, 2, THEME_BORDER);
    
    DrawText(TextFormat("Total Customers: %d", (int)customers.size()), 60, 475, 20, BLACK);
    
    float avgPurchase = 0;
    Customer topCustomer;
    topCustomer.totalPurchases = 0;
    
    for (auto& c : customers) {
        avgPurchase += c.second.totalPurchases;
        if (c.second.totalPurchases > topCustomer.totalPurchases) {
            topCustomer = c.second;
        }
    }
    
    if (customers.size() > 0) {
        avgPurchase /= customers.size();
    }
    
    DrawText(TextFormat("Average Purchase per Customer: $%.2f", avgPurchase), 60, 515, 20, BLACK);
    
    if (topCustomer.totalPurchases > 0) {
        DrawText("Top Customer:", 60, 555, 20, BLACK);
        DrawText(TextFormat("%s - $%.2f", topCustomer.name.c_str(), 
                topCustomer.totalPurchases), 60, 585, 20, THEME_BTN_SUCCESS);
    }
    
    DrawText(TextFormat("Sales Today: %d", (int)(todayRevenue > 0 ? 1 : 0)), 60, 625, 20, BLACK);
    DrawText(TextFormat("Revenue Growth: %.1f%%", 
            totalRevenue > 0 ? (todayRevenue / totalRevenue) * 100 : 0), 60, 665, 20, BLUE);
}

void DrawExpensesScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("EXPENSE TRACKER", 340, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
    }
    
    Rectangle addBtn = {850, 20, 130, 40};
    DrawButton(addBtn, "+ ADD", THEME_BTN_SUCCESS);
    if (IsButtonPressed(addBtn)) {
        currentScreen = EXPENSES_ADD;
        ClearInputs();
    }
    
    // Calculate totals
    float totalExpenses = 0;
    float todayExpenses = 0;
    string today = GetCurrentDate();
    
    for (auto& e : expenses) {
        totalExpenses += e.amount;
        if (e.date == today) {
            todayExpenses += e.amount;
        }
    }
    
    // Summary cards
    DrawRectangle(40, 110, 280, 100, Color{255, 200, 200, 255});
    DrawRectangleLinesEx(Rectangle{40, 110, 280, 100}, 2, RED);
    DrawText("TOTAL EXPENSES", 80, 125, 22, THEME_TABLE_HEADER);
    DrawText(TextFormat("$%.2f", totalExpenses), 110, 155, 26, RED);
    
    DrawRectangle(340, 110, 280, 100, Color{255, 240, 200, 255});
    DrawRectangleLinesEx(Rectangle{340, 110, 280, 100}, 2, THEME_BTN_WARNING);
    DrawText("TODAY'S EXPENSES", 370, 125, 22, THEME_TABLE_HEADER);
    DrawText(TextFormat("$%.2f", todayExpenses), 410, 155, 26, THEME_BTN_WARNING);
    
    // Calculate profit/loss
    float totalRevenue = 0;
    for (auto& s : sales) {
        totalRevenue += s.total;
    }
    float profit = totalRevenue - totalExpenses;
    
    DrawRectangle(640, 110, 340, 100, profit >= 0 ? Color{200, 255, 200, 255} : Color{255, 200, 200, 255});
    DrawRectangleLinesEx(Rectangle{640, 110, 340, 100}, 2, profit >= 0 ? THEME_BTN_SUCCESS : RED);
    DrawText("NET PROFIT/LOSS", 710, 125, 22, THEME_TABLE_HEADER);
    DrawText(TextFormat("$%.2f", profit), 730, 155, 26, profit >= 0 ? THEME_BTN_SUCCESS : RED);
    
    // Expense list header
    DrawRectangle(20, 230, 960, 40, THEME_TABLE_HEADER);
    DrawText("ID", 40, 240, 22, WHITE);
    DrawText("DESCRIPTION", 120, 240, 22, WHITE);
    DrawText("AMOUNT", 650, 240, 22, WHITE);
    DrawText("DATE", 800, 240, 22, WHITE);
    DrawText("ACTION", 900, 240, 22, WHITE);
    
    // Expense list
    int yPos = 280;
    int count = 0;
    for (auto it = expenses.rbegin(); it != expenses.rend(); ++it) {
        if (yPos > 660) break;
        
        Color bgColor = (count % 2 == 0) ? WHITE : THEME_TABLE_ROW2;
        DrawRectangle(20, yPos - 5, 960, 45, bgColor);
        
        DrawText(TextFormat("%d", it->id), 40, yPos, 22, BLACK);
        DrawText(it->description.substr(0, 50).c_str(), 120, yPos, 22, BLACK);
        DrawText(TextFormat("$%.2f", it->amount), 650, yPos, 22, RED);
        DrawText(it->date.c_str(), 800, yPos, 22, GRAY);
        
        Rectangle delBtn = {890, (float)(yPos - 3), 80, 30};
        DrawButton(delBtn, "Delete", RED);
        if (IsButtonPressed(delBtn)) {
            // Convert reverse iterator to forward iterator for erase
            auto fwd_it = it.base();
            --fwd_it;
            expenses.erase(fwd_it);
            SaveExpenses();
            break;
        }
        
        yPos += 50;
        count++;
    }
    
    DrawText(TextFormat("Total Expense Records: %d", (int)expenses.size()), 20, 710, 22, THEME_TABLE_HEADER);
}

void DrawExpensesAddScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("ADD NEW EXPENSE", 330, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = EXPENSES;
        ClearInputs();
        currentFocusField = 0;
        errorMessage = "";
    }
    
    maxFocusFields = 2;
    HandleTabNavigation();
    
    int startX = 250;
    int startY = 180;
    int spacing = 90;
    
    DrawInputBox("Description:*", Rectangle{(float)(startX), (float)(startY), 500, 40}, expenseDescInput, 128, 0);
    HandleTextInput(expenseDescInput, 128, 0);
    
    DrawInputBox("Amount ($):*", Rectangle{(float)(startX), (float)(startY) + spacing, 500, 40}, expenseAmountInput, 32, 1);
    HandleTextInput(expenseAmountInput, 32, 1);
    
    // Show error message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(250, 390, 500, 40, Color{255, 200, 200, 255});
        DrawRectangleLinesEx(Rectangle{250, 390, 500, 40}, 2, RED);
        DrawText(errorMessage.c_str(), 260, 400, 22, RED);
    }
    
    Rectangle saveBtn = {350, 450, 300, 50};
    DrawButton(saveBtn, "SAVE EXPENSE", THEME_BTN_SUCCESS);
    if (IsButtonPressed(saveBtn)) {
        if (strlen(expenseDescInput) == 0) {
            errorMessage = "Description is required!";
            errorMessageTime = GetTime();
        } else if (strlen(expenseAmountInput) == 0 || atof(expenseAmountInput) <= 0) {
            errorMessage = "Valid amount is required!";
            errorMessageTime = GetTime();
        } else {
            Expense e;
            e.id = nextExpenseId++;
            e.description = expenseDescInput;
            e.amount = atof(expenseAmountInput);
            e.date = GetCurrentDate();
            expenses.push_back(e);
            SaveExpenses();
            currentScreen = EXPENSES;
            ClearInputs();
            currentFocusField = 0;
            errorMessage = "";
        }
    }
}

void DrawPendingOrdersScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("PENDING ORDERS QUEUE", 280, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        ClearInputs();
    }
    
    // Add order section
    DrawRectangle(40, 110, 920, 120, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 110, 920, 120}, 2, THEME_PRIMARY);
    DrawText("ADD NEW ORDER TO QUEUE", 60, 125, 20, THEME_PRIMARY);
    
    maxFocusFields = 1;
    HandleTabNavigation();
    
    DrawInputBox("Order Description:", Rectangle{60, 160, 660, 40}, expenseDescInput, 128, 0);
    HandleTextInput(expenseDescInput, 128, 0);
    
    Rectangle addOrderBtn = {740, 160, 200, 40};
    DrawButton(addOrderBtn, "ADD TO QUEUE", THEME_BTN_SUCCESS);
    if (IsButtonPressed(addOrderBtn)) {
        if (strlen(expenseDescInput) > 0) {
            pendingOrders.push(expenseDescInput);
            ClearInputs();
            currentFocusField = 0;
        }
    }
    
    // Queue display
    DrawText(TextFormat("QUEUE SIZE: %d", (int)pendingOrders.size()), 40, 250, 22, THEME_PRIMARY);
    
    DrawRectangle(40, 280, 920, 400, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 280, 920, 400}, 2, THEME_BORDER);
    
    if (pendingOrders.empty()) {
        DrawText("No pending orders in queue", 380, 450, 20, GRAY);
    } else {
        DrawText("ORDERS (FIFO - First In First Out):", 60, 295, 22, THEME_TABLE_HEADER);
        
        // Display queue contents (we need to copy to display without modifying)
        queue<string> tempQueue = pendingOrders;
        int yPos = 330;
        int orderNum = 1;
        
        while (!tempQueue.empty() && yPos < 650) {
            string order = tempQueue.front();
            tempQueue.pop();
            
            Color bgColor = (orderNum % 2 == 0) ? THEME_TABLE_ROW2 : WHITE;
            DrawRectangle(60, yPos - 5, 880, 40, bgColor);
            
            DrawText(TextFormat("#%d", orderNum), 80, yPos, 22, THEME_PRIMARY);
            DrawText(order.c_str(), 140, yPos, 22, BLACK);
            
            yPos += 45;
            orderNum++;
        }
    }
    
    // Process order button
    Rectangle processBtn = {740, 690, 200, 40};
    DrawButton(processBtn, "PROCESS NEXT", BLUE);
    if (IsButtonPressed(processBtn) && !pendingOrders.empty()) {
        pendingOrders.pop();
    }
}

void DrawSettingsScreen() {
    ClearBackground(THEME_LIGHT);
    
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawText("SETTINGS & BACKUP", 320, 25, 32, WHITE);
    
    Rectangle backBtn = {20, 20, 120, 40};
    DrawButton(backBtn, "< BACK", GRAY);
    if (IsButtonPressed(backBtn)) {
        currentScreen = MAIN_MENU;
        errorMessage = "";
    }
    
    // Backup section
    DrawText("DATA BACKUP", 40, 120, 24, THEME_PRIMARY);
    DrawRectangle(40, 155, 920, 200, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 155, 920, 200}, 2, THEME_BORDER);
    
    DrawText("Create a backup of all your data (products, customers, sales, etc.)", 60, 180, 22, THEME_TABLE_HEADER);
    
    Rectangle backupBtn = {60, 220, 400, 50};
    DrawButton(backupBtn, "CREATE BACKUP NOW", THEME_BTN_SUCCESS);
    if (IsButtonPressed(backupBtn)) {
        // Create backup by copying files
        #ifdef _WIN32
            system("if not exist data\\backup mkdir data\\backup");
            system("copy data\\*.csv data\\backup\\ >nul 2>&1");
        #else
            system("mkdir -p data/backup");
            system("cp data/*.csv data/backup/ 2>/dev/null");
        #endif
        errorMessage = "Backup created successfully!";
        errorMessageTime = GetTime();
    }
    
    Rectangle restoreBtn = {480, 220, 400, 50};
    DrawButton(restoreBtn, "RESTORE FROM BACKUP", THEME_BTN_WARNING);
    if (IsButtonPressed(restoreBtn)) {
        #ifdef _WIN32
            system("copy data\\backup\\*.csv data\\ >nul 2>&1");
        #else
            system("cp data/backup/*.csv data/ 2>/dev/null");
        #endif
        LoadAllData();
        errorMessage = "Data restored from backup!";
        errorMessageTime = GetTime();
    }
    
    DrawText("Last backup location: data/backup/", 60, 290, 20, GRAY);
    
    // System info
    DrawText("SYSTEM INFORMATION", 40, 380, 24, THEME_PRIMARY);
    DrawRectangle(40, 415, 920, 270, WHITE);
    DrawRectangleLinesEx(Rectangle{40, 415, 920, 270}, 2, THEME_BORDER);
    
    DrawText(TextFormat("Total Products: %d", (int)products.size()), 60, 440, 22, BLACK);
    DrawText(TextFormat("Total Customers: %d", (int)customers.size()), 60, 475, 22, BLACK);
    DrawText(TextFormat("Total Suppliers: %d", (int)suppliers.size()), 60, 510, 22, BLACK);
    DrawText(TextFormat("Total Sales: %d", (int)sales.size()), 60, 545, 22, BLACK);
    DrawText(TextFormat("Total Expenses: %d", (int)expenses.size()), 60, 580, 22, BLACK);
    DrawText(TextFormat("Total Users: %d", (int)users.size()), 60, 615, 22, BLACK);
    
    DrawText("Data Storage: CSV Files (data/ folder)", 480, 440, 22, THEME_TABLE_HEADER);
    DrawText("Framework: Raylib", 480, 475, 22, THEME_TABLE_HEADER);
    DrawText("Version: 1.0", 480, 510, 22, THEME_TABLE_HEADER);
    
    // Show success message
    if (errorMessage != "" && GetTime() - errorMessageTime < 3.0f) {
        DrawRectangle(300, 700, 400, 40, Color{200, 255, 200, 255});
        DrawRectangleLinesEx(Rectangle{300, 700, 400, 40}, 2, THEME_BTN_SUCCESS);
        DrawText(errorMessage.c_str(), 320, 710, 22, THEME_BTN_SUCCESS);
    }
    
    Rectangle clearDataBtn = {320, 700, 360, 40};
    DrawButton(clearDataBtn, "CLEAR ALL DATA (DANGER!)", RED);
    if (IsButtonPressed(clearDataBtn)) {
        // Ask for confirmation by clearing everything
        products.clear();
        customers.clear();
        suppliers.clear();
        sales.clear();
        expenses.clear();
        while (!pendingOrders.empty()) pendingOrders.pop();
        while (!undoStack.empty()) undoStack.pop();
        SaveAllData();
        errorMessage = "All data cleared!";
        errorMessageTime = GetTime();
    }
}



