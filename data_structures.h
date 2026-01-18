#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <string>

using namespace std;

// ----------------- Enums -----------------
enum Screen { 
    LOGIN, 
    REGISTER,
    MAIN_MENU, 
    INVENTORY, 
    INVENTORY_ADD,
    INVENTORY_EDIT,
    POS, 
    CUSTOMERS,
    CUSTOMERS_ADD,
    SUPPLIERS,
    SUPPLIERS_ADD,
    DASHBOARD,
    REPORTS,
    EXPENSES,
    EXPENSES_ADD,
    PENDING_ORDERS,
    SETTINGS
};

// ----------------- Data Structures -----------------
struct Product {
    int id;
    string name;
    string category;
    float price;
    int stock;
    float cost; // Purchase cost
    
    Product() : id(0), price(0), stock(0), cost(0) {}
};

struct Customer {
    int id;
    string name;
    string phone;
    string email;
    float totalPurchases;
    
    Customer() : id(0), totalPurchases(0) {}
};

struct Supplier {
    int id;
    string name;
    string phone;
    string email;
    string productsSupplied;
    
    Supplier() : id(0) {}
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
    
    Sale() : id(0), productId(0), customerId(0), quantity(0), unitPrice(0), total(0) {}
};

struct Expense {
    int id;
    string description;
    float amount;
    string date;
    
    Expense() : id(0), amount(0) {}
};

struct User {
    int id;
    string username;
    string password;
    string role; // "admin" or "sales"
    float wallet;
    
    User() : id(0), wallet(100.0) {}
};

struct UndoAction {
    string actionType;
    Product product;
    Sale sale;
};

#endif // DATA_STRUCTURES_H
