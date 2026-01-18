#ifndef GLOBAL_STATE_H
#define GLOBAL_STATE_H

#include "data_structures.h"
#include <map>
#include <vector>
#include <list>
#include <stack>
#include <queue>
#include <string>

using namespace std;

// ----------------- Data Collections -----------------
extern map<int, Product> products;
extern map<int, Customer> customers;
extern map<int, Supplier> suppliers;
extern map<string, User> users; // username -> User
extern vector<Sale> sales;
extern list<Expense> expenses;
extern stack<UndoAction> undoStack;
extern queue<string> pendingOrders;

// ----------------- ID Counters -----------------
extern int nextProductId;
extern int nextCustomerId;
extern int nextSupplierId;
extern int nextSaleId;
extern int nextExpenseId;
extern int nextUserId;

// ----------------- UI State -----------------
extern Screen currentScreen;
extern Screen previousScreen;

// Login State
extern string usernameInput;
extern string passwordInput;
extern string registerUsernameInput;
extern string registerPasswordInput;
extern string registerConfirmPasswordInput;
extern bool loggedIn;
extern bool passwordMode;
extern string currentUser;
extern string currentUserRole;
extern float currentUserWallet;

// Input buffers
extern char productNameInput[64];
extern char productCategoryInput[64];
extern char productPriceInput[32];
extern char productStockInput[32];
extern char productCostInput[32];
extern char productIdInput[32];

extern char customerNameInput[64];
extern char customerPhoneInput[32];
extern char customerEmailInput[64];

extern char supplierNameInput[64];
extern char supplierPhoneInput[32];
extern char supplierEmailInput[64];
extern char supplierProductsInput[128];

extern char saleProductIdInput[32];
extern char saleQuantityInput[32];
extern char saleCustomerIdInput[32];

extern char expenseDescInput[128];
extern char expenseAmountInput[32];

extern char searchInput[64];

// Error handling
extern string errorMessage;
extern float errorMessageTime;

// UI Selection State
extern int selectedProductId;
extern int selectedCustomerId;
extern int selectedSupplierId;
extern float scrollOffset;

// Input field focus management
extern int currentFocusField;
extern int maxFocusFields;

#endif // GLOBAL_STATE_H
