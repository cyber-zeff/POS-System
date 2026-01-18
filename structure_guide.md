# Complete Project Explanation for Viva

## Project Overview
**Name:** Smart Retail POS & Inventory Management System  
**Architecture:** Modular C++ Application with Raylib Graphics  
**Authors:** Zumair Shamsi (24k-2040) & Huzaifa Zafar (24k-2044)

---

## File-by-File Breakdown

### 1. **main.cpp** (Entry Point - 95 lines)

**Purpose:** The main entry point of the application. Initializes the system and runs the main game loop.

**Key Code:**
```cpp
int main() {
    InitWindow(1000, 750, "Smart Retail POS System");
    SetTargetFPS(60);
    LoadCustomFont();  // Load professional font
    LoadAllData();     // Load all CSV data
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        switch (currentScreen) {
            case LOGIN: DrawLoginScreen(); break;
            case INVENTORY: DrawInventoryScreen(); break;
            // ... etc
        }
        EndDrawing();
    }
    
    SaveAllData();
    CloseWindow();
}
```

**What to Explain:**
- Main game loop pattern (common in graphics applications)
- Screen-based navigation using switch-case
- Loads data at startup, saves on exit
- 60 FPS for smooth UI

---

### 2. **data_structures.h** (Data Models - 95 lines)

**Purpose:** Defines all data structures (models) used throughout the application.

**Key Structures:**
```cpp
struct Product {
    int id;
    string name;
    string category;
    float price;
    int stock;
    float cost;  // Purchase cost for profit calculation
};

struct Customer {
    int id;
    string name;
    string phone;
    string email;
    float totalPurchases;  // Track customer spending
};

struct Sale {
    int id;
    int productId;
    string productName;
    int customerId;
    int quantity;
    float unitPrice;
    float total;
    string date;
};

enum Screen {
    LOGIN, REGISTER, MAIN_MENU, INVENTORY,
    INVENTORY_ADD, INVENTORY_EDIT, POS,
    CUSTOMERS, SUPPLIERS, DASHBOARD, REPORTS,
    EXPENSES, PENDING_ORDERS, SETTINGS
};
```

**What to Explain:**
- Each struct represents a real-world entity
- Enums for type-safe screen navigation
- Default constructors for initialization
- Clear separation of business data models

---

### 3. **global_state.h + global_state.cpp** (State Management - 190 lines)

**Purpose:** Manages all global application state - data containers, UI state, user session.

**Key Variables:**
```cpp
// Data Containers (using STL)
map<int, Product> products;      // Fast lookup by ID
map<int, Customer> customers;
vector<Sale> sales;               // Sequential access
list<Expense> expenses;           // Easy insertion/deletion
stack<UndoAction> undoStack;      // LIFO for undo feature
queue<string> pendingOrders;      // FIFO queue

// ID Counters (auto-increment)
int nextProductId = 1;
int nextCustomerId = 1;

// UI State
Screen currentScreen = LOGIN;
string currentUser = "";
string currentUserRole = "";  // "admin" or "sales"

// Input Buffers (C-style arrays for raylib compatibility)
char productNameInput[64] = "";
char customerEmailInput[64] = "";
```

**What to Explain:**
- Uses STL containers for different access patterns
- `map` for O(log n) lookups
- `vector` for sequential data
- `stack` for undo functionality (LIFO)
- `queue` for pending orders (FIFO)
- Global state allows all modules to access data

---

### 4. **file_io.h + file_io.cpp** (Data Persistence - 230 lines)

**Purpose:** Handles loading/saving data to CSV files for persistence.

**Key Functions:**
```cpp
void LoadProducts() {
    ifstream file("data/products.csv");
    string line;
    getline(file, line);  // Skip header
    
    while (getline(file, line)) {
        stringstream ss(line);
        Product p;
        string temp;
        getline(ss, temp, ','); p.id = stoi(temp);
        getline(ss, p.name, ',');
        getline(ss, p.category, ',');
        getline(ss, temp, ','); p.price = stof(temp);
        // ... parse remaining fields
        products[p.id] = p;
    }
}

void SaveProducts() {
    ofstream file("data/products.csv");
    file << "ID,Name,Category,Price,Stock,Cost\n";
    for (auto& p : products) {
        file << p.second.id << ","
             << p.second.name << ","
             << p.second.price << "\n";
    }
}
```

**What to Explain:**
- CSV format for human-readable data storage
- `stringstream` for parsing CSV lines
- `stoi()` / `stof()` for string-to-number conversion
- Separate load/save for each entity type
- LoadAllData() / SaveAllData() as convenience wrappers

---

### 5. **ui_utils.h + ui_utils.cpp** (UI Components - 130 lines)

**Purpose:** Reusable UI components - buttons, input fields, utilities.

**Key Functions:**
```cpp
void DrawButton(Rectangle rect, const char* text, Color color) {
    DrawRectangleRec(rect, color);
    int textWidth = MeasureTextCustom(text, 18);
    // Center text in button
    DrawTextCustom(text, 
        rect.x + (rect.width - textWidth) / 2,
        rect.y + 12, 18, THEME_TEXT_LIGHT);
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

void DrawInputBox(const char* label, Rectangle rect, 
                  char* buffer, int maxSize, int fieldIndex) {
    DrawTextCustom(label, rect.x, rect.y - 25, 16, THEME_TEXT_SECONDARY);
    bool isFocused = (currentFocusField == fieldIndex);
    
    // Draw box with focus highlight
    DrawRectangleRec(rect, isFocused ? THEME_INPUT_FOCUS : THEME_INPUT_BG);
    DrawRectangleLinesEx(rect, 2, 
        isFocused ? THEME_BORDER_ACTIVE : THEME_BORDER);
    DrawTextCustom(buffer, rect.x + 10, rect.y + 10, 18, THEME_TEXT_PRIMARY);
}

string GetCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[20];
    sprintf(buffer, "%04d-%02d-%02d", 
        1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
    return string(buffer);
}
```

**What to Explain:**
- Reusable components reduce code duplication
- Collision detection for button clicks
- Focus management for input fields
- Visual feedback (hover effects, focus highlights)
- Date formatting using C time library

---

### 6. **ui_font.h + ui_font.cpp** (Font Rendering - 70 lines)

**Purpose:** Custom font loading and rendering for professional appearance.

**Key Code:**
```cpp
Font customFont;
bool fontLoaded = false;

void LoadCustomFont() {
    const char* fontPaths[] = {
        "fonts/Poppins-Regular.ttf",
        "C:/Windows/Fonts/segoeui.ttf",  // Fallback
        "C:/Windows/Fonts/arial.ttf"
    };
    
    for (int i = 0; i < 3; i++) {
        customFont = LoadFontEx(fontPaths[i], 48, 0, 250);
        if (customFont.texture.id > 0) {
            fontLoaded = true;
            SetTextureFilter(customFont.texture, TEXTURE_FILTER_POINT);
            return;
        }
    }
}

void DrawTextCustom(const char* text, int x, int y, 
                    int fontSize, Color color) {
    if (fontLoaded) {
        DrawTextEx(customFont, text, 
            (Vector2){(float)x, (float)y}, 
            (float)fontSize, 0, color);
    } else {
        DrawText(text, x, y, fontSize, color);  // Fallback
    }
}
```

**What to Explain:**
- Tries multiple font sources (custom, system fonts)
- Wrapper functions for consistent font usage
- Fallback to default if custom font fails
- TEXTURE_FILTER_POINT for crisp text rendering

---

### 7. **theme.h** (Color Scheme - 50 lines)

**Purpose:** Centralized color definitions for consistent professional UI.

**Key Colors:**
```cpp
// Professional Blue, Black, White Theme
#define THEME_PRIMARY       Color{30, 58, 138, 255}   // Deep Blue
#define THEME_PRIMARY_LIGHT Color{59, 130, 246, 255}  // Light Blue
#define THEME_DARK          Color{15, 23, 42, 255}    // Almost Black
#define THEME_LIGHT         Color{248, 250, 252, 255} // Off-White

// Button Colors
#define THEME_BTN_PRIMARY   Color{30, 58, 138, 255}   // Blue
#define THEME_BTN_SUCCESS   Color{22, 163, 74, 255}   // Green
#define THEME_BTN_DANGER    Color{220, 38, 38, 255}   // Red
#define THEME_BTN_WARNING   Color{234, 179, 8, 255}   // Yellow

// Text Colors
#define THEME_TEXT_PRIMARY  Color{15, 23, 42, 255}    // Dark
#define THEME_TEXT_LIGHT    Color{255, 255, 255, 255} // White
```

**What to Explain:**
- Single source of truth for colors
- Easy to change entire theme
- Professional color palette (blue/black/white)
- Semantic naming (PRIMARY, SUCCESS, DANGER)

---

### 8. **screens.h + screens.cpp** (Screen Logic - 1500 lines)

**Purpose:** Contains all 17 screen drawing functions (UI and logic).

**Key Screens:**

**Login Screen:**
```cpp
void DrawLoginScreen() {
    ClearBackground(THEME_LIGHT);
    DrawRectangle(0, 0, 1000, 80, THEME_PRIMARY);
    DrawTextCustom("SMART RETAIL POS SYSTEM", 250, 25, 32, THEME_TEXT_LIGHT);
    
    // Username/Password inputs
    // ...
    
    if (IsButtonPressed(loginBtn)) {
        if (users.find(usernameInput) != users.end() &&
            users[usernameInput].password == passwordInput) {
            loggedIn = true;
            currentScreen = MAIN_MENU;
        }
    }
}
```

**Inventory Screen:**
```cpp
void DrawInventoryScreen() {
    // Header with search bar
    // List all products in table format
    for (auto& p : products) {
        // Show: ID, Name, Category, Price, Stock, Cost
        // Edit button - loads product into edit form
        // Delete button - removes from map and saves
    }
}
```

**POS Screen:**
```cpp
void DrawPOSScreen() {
    // Left: Sale input form
    //   - Product ID, Quantity, Customer ID
    //   - Live preview with calculated total
    
    if (IsButtonPressed(completeSaleBtn)) {
        Sale s;
        s.id = nextSaleId++;
        s.total = products[pid].price * qty;
        s.date = GetCurrentDate();
        sales.push_back(s);
        
        products[pid].stock -= qty;  // Reduce inventory
        
        // Undo stack for mistakes
        undoStack.push(UndoAction{s});
        
        SaveProducts();
        SaveSales();
    }
    
    // Right: Recent sales list
}
```

**What to Explain:**
- Each screen is a separate function
- Combines drawing and logic
- Real-time validation (stock checks)
- Undo functionality using stack
- Data updates immediately saved to CSV

---

## System Integration Flow

### 1. **Application Startup:**
```
main() 
  → InitWindow() 
  → LoadCustomFont() 
  → LoadAllData() 
    → LoadProducts(), LoadCustomers(), etc.
```

### 2. **Main Loop:**
```
while (!WindowShouldClose()) {
    BeginDrawing();
    switch (currentScreen) {
        // Route to appropriate screen function
    }
    EndDrawing();
}
```

### 3. **User Action (Example: Add Product):**
```
DrawInventoryAddScreen()
  → User fills input fields
  → Clicks "SAVE PRODUCT" button
  → Validates input
  → Creates Product struct
  → Adds to products map
  → SaveProducts() writes to CSV
  → Returns to inventory screen
```

### 4. **Data Flow:**
```
CSV File → LoadProducts() → products map → Screen Display
User Input → Screen Logic → products map → SaveProducts() → CSV File
```

---

## Key Programming Concepts Demonstrated

### 1. **Data Structures:**
- `map<int, Product>` - Hash map for fast O(log n) lookups
- `vector<Sale>` - Dynamic array for sequential data
- `stack<UndoAction>` - LIFO for undo feature
- `queue<string>` - FIFO for order processing

### 2. **Object-Oriented Design:**
- Structs for data encapsulation
- Enums for type-safe states
- Modular architecture

### 3. **File I/O:**
- CSV parsing with `stringstream`
- File persistence
- Data serialization/deserialization

### 4. **Event-Driven Programming:**
- Mouse click detection
- Keyboard input handling
- State-based navigation

### 5. **UI/UX Design:**
- Reusable components
- Focus management
- Visual feedback
- Professional theming

---

## Common Viva Questions & Answers

**Q: Why use modular architecture?**  
A: Easier to maintain, test, and extend. Each module has single responsibility. Multiple developers can work on different modules.

**Q: Why use map for products instead of vector?**  
A: Fast O(log n) lookup by ID. Efficient for large datasets. Easy deletion.

**Q: How does undo work?**  
A: Stack (LIFO) stores recent actions. Pop from stack reverses last action.

**Q: Why CSV instead of database?**  
A: Simplicity, human-readable, no external dependencies, suitable for course project.

**Q: How does the theme system work?**  
A: Centralized color definitions in theme.h. Change once, affects entire app.

**Q: What happens on application crash?**  
A: Data saved on every transaction, not just exit. Minimal data loss.

---

## Features Summary

✅ User Authentication (Admin/Sales roles)  
✅ Inventory Management (CRUD operations)  
✅ Point of Sale with real-time calculations  
✅ Customer & Supplier Management  
✅ Sales Reports & Analytics  
✅ Expense Tracking  
✅ Undo Functionality  
✅ Data Persistence (CSV)  
✅ Professional UI Theme  
✅ Custom Font Rendering  

---

## External Dependencies

- **raylib.h** - Graphics and window management library
- **raylib.dll** - Runtime library for raylib
- **raygui.h** - Optional GUI extension (included but not used)

---

Good luck with your viva! 🎓
