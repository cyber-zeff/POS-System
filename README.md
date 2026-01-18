# Smart Retail POS System - Modular Architecture

**Developed by:** Zumair Shamsi (24k-2040) & Huzaifa Zafar (24k-2044)

## Project Overview
A comprehensive Point of Sale and Inventory Management System built with C++ and Raylib, featuring a modular architecture for better maintainability and scalability.

## Features
- ✅ User Authentication (Admin & Sales roles)
- ✅ Inventory Management (Add, Edit, Delete, Search)
- ✅ Point of Sale with real-time transactions
- ✅ Customer Management
- ✅ Supplier Management
- ✅ Sales Reports & Analytics Dashboard
- ✅ Expense Tracking
- ✅ Pending Orders Queue
- ✅ Data Persistence (CSV files)
- ✅ Professional Blue Theme UI
- ✅ Custom Font Support (Segoe UI/Arial)

## Modular Architecture

### Core Modules
1. **data_structures.h** - All data type definitions
2. **global_state.h/cpp** - Application state management
3. **file_io.h/cpp** - CSV data persistence
4. **ui_utils.h/cpp** - Reusable UI components
5. **ui_font.h/cpp** - Custom font rendering
6. **screens.h/cpp** - All screen implementations
7. **theme.h** - Professional color scheme
8. **main.cpp** - Application entry point

## Compilation
```bash
g++ main.cpp global_state.cpp file_io.cpp ui_utils.cpp screens.cpp ui_font.cpp -o smart_retail.exe -ID:/raylib/include -LD:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
```

## How to Run
1. Ensure `raylib.dll` is in the same directory
2. Run `smart_retail.exe`
3. Default login: **admin/admin**

## File Structure
```
POS_Sys/
├── main.cpp              # Main entry point
├── data_structures.h     # Data models
├── global_state.h/cpp    # State management
├── file_io.h/cpp         # File operations
├── ui_utils.h/cpp        # UI components
├── ui_font.h/cpp         # Font rendering
├── screens.h/cpp         # Screen logic
├── theme.h               # Color theme
├── raylib.h/dll          # Graphics library
├── data/                 # CSV data files
└── fonts/                # Custom fonts
```

## Data Structures
- **Product**: Inventory items with pricing and stock
- **Customer**: Customer profiles and purchase history
- **Supplier**: Supplier contact information
- **Sale**: Transaction records
- **Expense**: Business expense tracking
- **User**: Authentication and authorization

## Design Principles
- **Modular Design**: Separated concerns into focused modules
- **Clean Architecture**: Clear separation between UI, business logic, and data
- **Maintainability**: Each module is independently testable and modifiable
- **Professional UI**: Modern blue/black/white theme with custom fonts
