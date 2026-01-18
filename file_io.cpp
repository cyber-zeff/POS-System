#include "file_io.h"
#include "global_state.h"
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

// ----------------- File I/O Functions -----------------
void LoadProducts() {
    ifstream file("data/products.csv");
    if (!file.is_open()) return;
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Product p;
        string temp;
        getline(ss, temp, ','); p.id = stoi(temp);
        getline(ss, p.name, ',');
        getline(ss, p.category, ',');
        getline(ss, temp, ','); p.price = stof(temp);
        getline(ss, temp, ','); p.stock = stoi(temp);
        getline(ss, temp, ','); p.cost = stof(temp);
        products[p.id] = p;
        if (p.id >= nextProductId) nextProductId = p.id + 1;
    }
    file.close();
}

void SaveProducts() {
    ofstream file("data/products.csv");
    file << "ID,Name,Category,Price,Stock,Cost\n";
    for (auto& p : products) {
        file << p.second.id << "," << p.second.name << "," 
             << p.second.category << "," << p.second.price << "," 
             << p.second.stock << "," << p.second.cost << "\n";
    }
    file.close();
}

void LoadCustomers() {
    ifstream file("data/customers.csv");
    if (!file.is_open()) return;
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Customer c;
        string temp;
        getline(ss, temp, ','); c.id = stoi(temp);
        getline(ss, c.name, ',');
        getline(ss, c.phone, ',');
        getline(ss, c.email, ',');
        getline(ss, temp, ','); c.totalPurchases = stof(temp);
        customers[c.id] = c;
        if (c.id >= nextCustomerId) nextCustomerId = c.id + 1;
    }
    file.close();
}

void SaveCustomers() {
    ofstream file("data/customers.csv");
    file << "ID,Name,Phone,Email,TotalPurchases\n";
    for (auto& c : customers) {
        file << c.second.id << "," << c.second.name << "," 
             << c.second.phone << "," << c.second.email << "," 
             << c.second.totalPurchases << "\n";
    }
    file.close();
}

void LoadSuppliers() {
    ifstream file("data/suppliers.csv");
    if (!file.is_open()) return;
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Supplier s;
        string temp;
        getline(ss, temp, ','); s.id = stoi(temp);
        getline(ss, s.name, ',');
        getline(ss, s.phone, ',');
        getline(ss, s.email, ',');
        getline(ss, s.productsSupplied, ',');
        suppliers[s.id] = s;
        if (s.id >= nextSupplierId) nextSupplierId = s.id + 1;
    }
    file.close();
}

void SaveSuppliers() {
    ofstream file("data/suppliers.csv");
    file << "ID,Name,Phone,Email,ProductsSupplied\n";
    for (auto& s : suppliers) {
        file << s.second.id << "," << s.second.name << "," 
             << s.second.phone << "," << s.second.email << "," 
             << s.second.productsSupplied << "\n";
    }
    file.close();
}

void LoadSales() {
    ifstream file("data/sales.csv");
    if (!file.is_open()) return;
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Sale s;
        string temp;
        getline(ss, temp, ','); s.id = stoi(temp);
        getline(ss, temp, ','); s.productId = stoi(temp);
        getline(ss, s.productName, ',');
        getline(ss, temp, ','); s.customerId = stoi(temp);
        getline(ss, temp, ','); s.quantity = stoi(temp);
        getline(ss, temp, ','); s.unitPrice = stof(temp);
        getline(ss, temp, ','); s.total = stof(temp);
        getline(ss, s.date, ',');
        sales.push_back(s);
        if (s.id >= nextSaleId) nextSaleId = s.id + 1;
    }
    file.close();
}

void SaveSales() {
    ofstream file("data/sales.csv");
    file << "ID,ProductID,ProductName,CustomerID,Quantity,UnitPrice,Total,Date\n";
    for (auto& s : sales) {
        file << s.id << "," << s.productId << "," << s.productName << "," 
             << s.customerId << "," << s.quantity << "," << s.unitPrice << "," 
             << s.total << "," << s.date << "\n";
    }
    file.close();
}

void LoadExpenses() {
    ifstream file("data/expenses.csv");
    if (!file.is_open()) return;
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Expense e;
        string temp;
        getline(ss, temp, ','); e.id = stoi(temp);
        getline(ss, e.description, ',');
        getline(ss, temp, ','); e.amount = stof(temp);
        getline(ss, e.date, ',');
        expenses.push_back(e);
        if (e.id >= nextExpenseId) nextExpenseId = e.id + 1;
    }
    file.close();
}

void SaveExpenses() {
    ofstream file("data/expenses.csv");
    file << "ID,Description,Amount,Date\n";
    for (auto& e : expenses) {
        file << e.id << "," << e.description << "," 
             << e.amount << "," << e.date << "\n";
    }
    file.close();
}

void LoadUsers() {
    ifstream file("data/users.csv");
    if (!file.is_open()) {
        // Create default admin user
        User admin;
        admin.id = nextUserId++;
        admin.username = "admin";
        admin.password = "admin";
        admin.role = "admin";
        admin.wallet = 1000.0;
        users["admin"] = admin;
        return;
    }
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        User u;
        string temp;
        getline(ss, temp, ','); u.id = stoi(temp);
        getline(ss, u.username, ',');
        getline(ss, u.password, ',');
        getline(ss, u.role, ',');
        getline(ss, temp, ','); u.wallet = stof(temp);
        users[u.username] = u;
        if (u.id >= nextUserId) nextUserId = u.id + 1;
    }
    file.close();
}

void SaveUsers() {
    ofstream file("data/users.csv");
    file << "ID,Username,Password,Role,Wallet\n";
    for (auto& u : users) {
        file << u.second.id << "," << u.second.username << "," 
             << u.second.password << "," << u.second.role << "," 
             << u.second.wallet << "\n";
    }
    file.close();
}

void LoadAllData() {
    LoadProducts();
    LoadCustomers();
    LoadSuppliers();
    LoadSales();
    LoadExpenses();
    LoadUsers();
}

void SaveAllData() {
    SaveProducts();
    SaveCustomers();
    SaveSuppliers();
    SaveSales();
    SaveExpenses();
    SaveUsers();
}
