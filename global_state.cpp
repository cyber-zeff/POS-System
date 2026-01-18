#include "global_state.h"

// ----------------- Data Collections -----------------
map<int, Product> products;
map<int, Customer> customers;
map<int, Supplier> suppliers;
map<string, User> users;
vector<Sale> sales;
list<Expense> expenses;
stack<UndoAction> undoStack;
queue<string> pendingOrders;

// ----------------- ID Counters -----------------
int nextProductId = 1;
int nextCustomerId = 1;
int nextSupplierId = 1;
int nextSaleId = 1;
int nextExpenseId = 1;
int nextUserId = 1;

// ----------------- UI State -----------------
Screen currentScreen = LOGIN;
Screen previousScreen = LOGIN;

// Login State
string usernameInput = "";
string passwordInput = "";
string registerUsernameInput = "";
string registerPasswordInput = "";
string registerConfirmPasswordInput = "";
bool loggedIn = false;
bool passwordMode = false;
string currentUser = "";
string currentUserRole = "";
float currentUserWallet = 0;

// Input buffers
char productNameInput[64] = "";
char productCategoryInput[64] = "";
char productPriceInput[32] = "";
char productStockInput[32] = "";
char productCostInput[32] = "";
char productIdInput[32] = "";

char customerNameInput[64] = "";
char customerPhoneInput[32] = "";
char customerEmailInput[64] = "";

char supplierNameInput[64] = "";
char supplierPhoneInput[32] = "";
char supplierEmailInput[64] = "";
char supplierProductsInput[128] = "";

char saleProductIdInput[32] = "";
char saleQuantityInput[32] = "";
char saleCustomerIdInput[32] = "";

char expenseDescInput[128] = "";
char expenseAmountInput[32] = "";

char searchInput[64] = "";

// Error handling
string errorMessage = "";
float errorMessageTime = 0;

// UI Selection State
int selectedProductId = -1;
int selectedCustomerId = -1;
int selectedSupplierId = -1;
float scrollOffset = 0;

// Input field focus management
int currentFocusField = 0;
int maxFocusFields = 0;
