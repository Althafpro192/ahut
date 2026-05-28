#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <vector>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <map>
#include <cmath>
#include <climits> // PENTING: Untuk INT_MIN dan INT_MAX

using namespace std;

// =========================================================
// MODULE A: DATA STRUCTURES & MODELS
// =========================================================

struct Product {
    int id;
    string name;
    string category;
    int stock;
    double purchasePrice;
    double sellingPrice;
    int salesVelocity;
    string expirationDate;
    string dateAdded;
    double reorderPoint;
    double economicOrderQty;
    char abcClass;
    
    Product() : id(0), stock(0), purchasePrice(0), sellingPrice(0), 
                salesVelocity(0), reorderPoint(10), economicOrderQty(0), abcClass('C') {}
};

struct Node {
    Product data;
    Node* next;
    Node* prev;
    
    Node() : next(nullptr), prev(nullptr) {}
};

struct Supplier {
    int supplierId;
    string name;
    string contact;
    string category;
    string address;
    double avgDeliveryDays;
    double reliabilityScore;
    
    Supplier() : supplierId(0), avgDeliveryDays(7.0), reliabilityScore(0.85) {}

    Supplier(int id, string n, string c, string cat, string addr, 
             double delivery, double reliability) 
        : supplierId(id), name(n), contact(c), category(cat), 
          address(addr), avgDeliveryDays(delivery), reliabilityScore(reliability) {}
};

struct Transaction {
    int transId;
    int productId;
    string productName;
    int quantity;
    double unitPrice;
    double totalAmount;
    string timestamp;
    string type;
    
    Transaction() : transId(0), productId(0), quantity(0), 
                    unitPrice(0), totalAmount(0) {}
};

struct AppConfig {
    string companyName;
    string currency;
    double taxRate;
    bool enableLowStockAlert;
    int lowStockThreshold;
    bool autoBackup;
    string backupPath;
    
    AppConfig() : companyName("SmartStock Enterprise"), currency("USD"),
                  taxRate(0.10), enableLowStockAlert(true), 
                  lowStockThreshold(10), autoBackup(true), 
                  backupPath("./backups/") {}
};


class Utils {
public:
    // Deklarasi Static Members
    static const string COLOR_RESET;
    static const string COLOR_GREEN;
    static const string COLOR_RED;
    static const string COLOR_YELLOW;
    static const string COLOR_BLUE;
    static const string COLOR_BOLD;

    #ifdef _WIN32
        #include <windows.h>
        static void initColors() {
            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD dwMode = 0;
            GetConsoleMode(hOut, &dwMode);
            SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    #else
        static void initColors() {}
    #endif
    
    static void printHeader(string title) {
        cout << "\n" << Utils::COLOR_BOLD << setfill('=') << setw(70) << "=" << Utils::COLOR_RESET << endl;
        cout << "  " << Utils::COLOR_BLUE << title << Utils::COLOR_RESET << endl;
        cout << Utils::COLOR_BOLD << setfill('=') << setw(70) << "=" << Utils::COLOR_RESET << setfill(' ') << endl;
    }
    
    static void printSubHeader(string title) {
        cout << "\n" << setfill('-') << setw(60) << "-" << setfill(' ') << endl;
        cout << "  >> " << Utils::COLOR_BOLD << title << Utils::COLOR_RESET << endl;
        cout << setfill('-') << setw(60) << "-" << setfill(' ') << endl;
    }

    static void printSplashScreen() {
        cout << "\n" << setfill('*') << setw(75) << "*" << endl;
        cout << Utils::COLOR_BOLD << "  ____  __  __    _    ____ _____ ____ _____ ___   ____ _  __" << Utils::COLOR_RESET << endl;
        cout << Utils::COLOR_BOLD << " / ___||  \\/  |  / \\  |  _ \\_   _/ ___|_   _/ _ \\ / ___| |/ /" << Utils::COLOR_RESET << endl;
        cout << Utils::COLOR_BOLD << " \\___ \\| |\\/| | / _ \\ | |_) || | \\___ \\ | || | | | |   | ' / " << Utils::COLOR_RESET << endl;
        cout << Utils::COLOR_BOLD << "  ___) | |  | |/ ___ \\|  _ < | |  ___) || || |_| | |___| . \\ " << Utils::COLOR_RESET << endl;
        cout << Utils::COLOR_BOLD << " |____/|_|  |_/_/   \\_\\_| \\_\\|_| |____/ |_| \\___/ \\____|_|\\_\\" << Utils::COLOR_RESET << endl;
        cout << "\n" << setw(55) << Utils::COLOR_GREEN << "INTEGRATED WAREHOUSE & SUPPLY CHAIN OPTIMIZER" << Utils::COLOR_RESET << endl;
        cout << setfill('*') << setw(75) << "*" << setfill(' ') << endl;
        cout << " Version 2.0.0 | Developer: Arliansyah Azzadin Azra (259076009)" << endl;
        cout << " Build Date: " << __DATE__ << " " << __TIME__ << endl;
        cout << setfill('=') << setw(75) << "=" << setfill(' ') << endl;
        cout << "\n [INFO] Initializing system components..." << endl;
        cout << " [OK] Loading configuration..." << endl;
        cout << " [OK] Connecting to local database..." << endl;
        cout << " [OK] Verifying file permissions..." << endl;
        cout << " [OK] System ready!" << endl;
        cout << "\n Press Enter to continue...";
        cin.get();
        system("clear");
    }

    static int getIntInput(string prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
        int val;
        while (true) {
            cout << Utils::COLOR_YELLOW << prompt << Utils::COLOR_RESET;
            if (cin >> val) {
                if (val < minVal || val > maxVal) {
                    cout << Utils::COLOR_RED << "[Error] Value must be between " << minVal << " and " << maxVal << Utils::COLOR_RESET << endl;
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return val;
            }
            cout << Utils::COLOR_RED << "[Error] Please enter a valid integer!" << Utils::COLOR_RESET << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static double getDoubleInput(string prompt, double minVal = -1e9, double maxVal = 1e9) {
        double val;
        while (true) {
            cout << Utils::COLOR_YELLOW << prompt << Utils::COLOR_RESET;
            if (cin >> val) {
                if (val < minVal || val > maxVal) {
                    cout << Utils::COLOR_RED << "[Error] Value out of acceptable range!" << Utils::COLOR_RESET << endl;
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return val;
            }
            cout << Utils::COLOR_RED << "[Error] Please enter a valid decimal number!" << Utils::COLOR_RESET << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    
    static string getStringInput(string prompt, bool allowEmpty = false) {
        string val;
        while (true) {
            cout << Utils::COLOR_YELLOW << prompt << Utils::COLOR_RESET;
            getline(cin, val);
            if (!allowEmpty && val.empty()) {
                cout << Utils::COLOR_RED << "[Error] This field cannot be empty!" << Utils::COLOR_RESET << endl;
                continue;
            }
            size_t start = val.find_first_not_of(" \t\n\r");
            size_t end = val.find_last_not_of(" \t\n\r");
            if (start != string::npos) {
                val = val.substr(start, end - start + 1);
            }
            return val;
        }
    }
    
    static bool isValidDate(string dateStr) {
        if (dateStr.length() != 10 || dateStr[4] != '-' || dateStr[7] != '-') return false;
        try {
            int year = stoi(dateStr.substr(0,4));
            int month = stoi(dateStr.substr(5,2));
            int day = stoi(dateStr.substr(8,2));
            if (year < 2000 || year > 2100) return false;
            if (month < 1 || month > 12) return false;
            if (day < 1 || day > 31) return false;
            return true;
        } catch (...) {
            return false;
        }
    }
    
    static string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        ostringstream oss;
        oss << (1900 + ltm->tm_year) << "-" 
            << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
            << setw(2) << setfill('0') << ltm->tm_mday;
        return oss.str();
    }
    
    static void showProgress(int percent, string message = "") {
        cout << "\r[";
        int pos = percent / 2;
        for (int i = 0; i < 50; ++i) {
            if (i < pos) cout << "=";
            else if (i == pos) cout << ">";
            else cout << " ";
        }
        cout << "] " << percent << "% " << message;
        cout.flush();
    }
    
    static bool confirmAction(string action) {
        cout << Utils::COLOR_YELLOW << "\n[Confirm] Are you sure you want to " << action << "? (y/N): " << Utils::COLOR_RESET;
        string resp;
        getline(cin, resp);
        return (resp == "y" || resp == "Y" || resp == "yes");
    }
};

// Definisi Static Members
const string Utils::COLOR_RESET = "\033[0m";
const string Utils::COLOR_GREEN = "\033[32m";
const string Utils::COLOR_RED = "\033[31m";
const string Utils::COLOR_YELLOW = "\033[33m";
const string Utils::COLOR_BLUE = "\033[34m";
const string Utils::COLOR_BOLD = "\033[1m";

// =========================================================
// CORE ENGINE: SMARTSTOCK CLASS
// =========================================================

class SmartStock {
private:
    Node* head;
    Node* tail;
    vector<Supplier> suppliers;
    vector<Transaction> transactions;
    AppConfig config;
    int nextTransId;
    
    Node* partition(Node* l, Node* h) {
        int x = h->data.id;
        Node* i = l->prev;
        for (Node* j = l; j != h; j = j->next) {
            if (j->data.id <= x) {
                i = (i == nullptr) ? l : i->next;
                swap(i->data, j->data);
            }
        }
        i = (i == nullptr) ? l : i->next;
        swap(i->data, h->data);
        return i;
    }

    void _quickSort(Node* l, Node* h) {
        if (h != nullptr && l != h && l != h->next) {
            Node* p = partition(l, h);
            _quickSort(l, p->prev);
            _quickSort(p->next, h);
        }
    }
    
    Node* findProductNode(int id) {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) return curr;
            curr = curr->next;
        }
        return nullptr;
    }
    
    char calculateABCClass(double annualValue) {
        if (annualValue >= 10000) return 'A';
        else if (annualValue >= 1000) return 'B';
        else return 'C';
    }
    
    double calculateEOQ(double annualDemand, double orderingCost, double holdingCost) {
        if (holdingCost <= 0) return 0;
        return sqrt((2 * annualDemand * orderingCost) / holdingCost);
    }
    
    double calculateReorderPoint(int avgDailyDemand, int leadTimeDays, int safetyStock) {
        return (avgDailyDemand * leadTimeDays) + safetyStock;
    }

    // =========================================================
    // FUNGSI BANTUAN: CSV ESCAPING
    // =========================================================
    string escapeCSV(string field) {
        if (field.find(',') != string::npos || field.find('"') != string::npos || field.find('\n') != string::npos) {
            string escaped = "\"";
            for (char c : field) {
                if (c == '"') escaped += "\"\"";
                else escaped += c;
            }
            escaped += "\"";
            return escaped;
        }
        return field;
    }

public:
    SmartStock() : head(nullptr), tail(nullptr), nextTransId(1000) {
        loadConfiguration();
        loadAllData(); // Load data saat aplikasi mulai
        
        // Inisialisasi default supplier HANYA jika file csv belum ada/empty
        if (suppliers.empty()) {
            suppliers.push_back(Supplier{101, "Astra Logistics", "contact@astra.id", "General", 
                                "Jakarta, Indonesia", 5.5, 0.92});
            suppliers.push_back(Supplier{102, "Global Tech", "sales@global.com", "Electronics",
                                "Singapore", 7.0, 0.88});
            suppliers.push_back(Supplier{103, "Local Distributor", "info@local.co.id", "FMCG",
                                "Surabaya, Indonesia", 3.0, 0.95});
        }
        
        logActivity("System initialized - SmartStock v2.0");
    }

    ~SmartStock() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        autoSaveAll(); // Auto-save saat aplikasi ditutup
        logActivity("System shutdown - memory released");
    }
    
    void addProduct() {
        Utils::printHeader("ADD NEW PRODUCT");
        
        Product newProd;
        newProd.id = Utils::getIntInput("Enter Product ID (unique): ", 1, 99999);
        
        if (findProductNode(newProd.id) != nullptr) {
            cout << Utils::COLOR_RED << "[Error] Product ID already exists!" << Utils::COLOR_RESET << endl;
            return;
        }
        
        newProd.name = Utils::getStringInput("Enter Product Name: ");
        newProd.category = Utils::getStringInput("Enter Category: ");
        newProd.stock = Utils::getIntInput("Enter Initial Stock: ", 0);
        newProd.purchasePrice = Utils::getDoubleInput("Enter Purchase Price: ", 0);
        newProd.sellingPrice = Utils::getDoubleInput("Enter Selling Price: ", 0);
        newProd.salesVelocity = Utils::getIntInput("Est. Monthly Sales Velocity: ", 0);
        
        cout << "Enter Expiration Date (YYYY-MM-DD) or press Enter to skip: ";
        string expDate;
        getline(cin, expDate);
        if (!expDate.empty() && Utils::isValidDate(expDate)) {
            newProd.expirationDate = expDate;
        } else {
            newProd.expirationDate = "N/A";
        }
        
        newProd.dateAdded = Utils::getCurrentDate();
        newProd.reorderPoint = Utils::getDoubleInput("Set Reorder Point (default 10): ", 0);
        
        double annualDemand = newProd.salesVelocity * 12;
        double orderingCost = 50.0;
        double holdingCost = newProd.purchasePrice * 0.25;
        newProd.economicOrderQty = calculateEOQ(annualDemand, orderingCost, holdingCost);
        newProd.abcClass = calculateABCClass(annualDemand * newProd.purchasePrice);
        
        Node* newNode = new Node();
        newNode->data = newProd;
        newNode->next = nullptr;
        newNode->prev = tail;

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        
        logActivity("Product Added: " + newProd.name + " (ID: " + to_string(newProd.id) + ")");
        cout << Utils::COLOR_GREEN << "\n[Success] Product registered successfully!" << Utils::COLOR_RESET << endl;
        cout << " >> ABC Class: " << newProd.abcClass << " | EOQ: " << fixed << setprecision(1) 
             << newProd.economicOrderQty << " units" << endl;
    }

    void displayAll() {
        Utils::printHeader("INVENTORY LIST");
        if (!head) {
            cout << Utils::COLOR_YELLOW << "[Info] No products in inventory." << Utils::COLOR_RESET << endl;
            return;
        }

        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(10) << "Stock" 
             << setw(12) << "Buy Price" << setw(12) << "Sell Price" 
             << setw(6) << "ABC" << setw(8) << "Status" << endl;
        cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;

        Node* curr = head;
        int critical = 0, warning = 0, stable = 0;
        
        while (curr) {
            string status;
            if (curr->data.stock <= 5) {
                status = Utils::COLOR_RED + "CRIT" + Utils::COLOR_RESET;
                critical++;
            } else if (curr->data.stock <= curr->data.reorderPoint) {
                status = Utils::COLOR_YELLOW + "WARN" + Utils::COLOR_RESET;
                warning++;
            } else {
                status = Utils::COLOR_GREEN + "OK" + Utils::COLOR_RESET;
                stable++;
            }
            
            cout << left << setw(6) << curr->data.id 
                 << setw(18) << curr->data.name.substr(0, 17)
                 << setw(10) << curr->data.stock 
                 << "$" << setw(10) << fixed << setprecision(2) << curr->data.purchasePrice
                 << "$" << setw(10) << curr->data.sellingPrice
                 << setw(6) << curr->data.abcClass
                 << status << endl;
            curr = curr->next;
        }
        
        cout << setfill('-') << setw(80) << "-" << setfill(' ') << endl;
        cout << "Summary: " << Utils::COLOR_GREEN << stable << " stable" << Utils::COLOR_RESET 
             << " | " << Utils::COLOR_YELLOW << warning << " warning" << Utils::COLOR_RESET
             << " | " << Utils::COLOR_RED << critical << " critical" << Utils::COLOR_RESET << endl;
    }

    void editProduct() {
        Utils::printHeader("EDIT PRODUCT DETAILS");
        if (head == nullptr) {
            cout << "[Info] Inventory is empty." << endl;
            return;
        }

        int targetId = Utils::getIntInput("Enter Product ID to edit: ");
        Node* curr = findProductNode(targetId);
        
        if (!curr) {
            cout << Utils::COLOR_RED << "[Error] Product not found!" << Utils::COLOR_RESET << endl;
            return;
        }

        cout << "\n" << Utils::COLOR_BOLD << "Current Values:" << Utils::COLOR_RESET << endl;
        cout << "Name: " << curr->data.name << " | Category: " << curr->data.category << endl;
        cout << "Stock: " << curr->data.stock << " | Reorder Point: " << curr->data.reorderPoint << endl;
        cout << "Prices: $" << curr->data.purchasePrice << " -> $" << curr->data.sellingPrice << endl;
        cout << "ABC Class: " << curr->data.abcClass << " | EOQ: " << curr->data.economicOrderQty << endl;
        cout << string(60, '-') << endl;

        string newName = Utils::getStringInput("New Name (Enter to keep): ", true);
        if (!newName.empty()) curr->data.name = newName;
        
        string newCat = Utils::getStringInput("New Category (Enter to keep): ", true);
        if (!newCat.empty()) curr->data.category = newCat;
        
        if (Utils::confirmAction("update stock quantity")) {
            curr->data.stock = Utils::getIntInput("New Stock Quantity: ", 0);
        }
        
        if (Utils::confirmAction("update pricing")) {
            curr->data.purchasePrice = Utils::getDoubleInput("New Purchase Price: ", 0);
            curr->data.sellingPrice = Utils::getDoubleInput("New Selling Price: ", 0);
            double annualDemand = curr->data.salesVelocity * 12;
            curr->data.economicOrderQty = calculateEOQ(annualDemand, 50.0, 
                curr->data.purchasePrice * 0.25);
            curr->data.abcClass = calculateABCClass(annualDemand * curr->data.purchasePrice);
        }
        
        if (Utils::confirmAction("update reorder settings")) {
            curr->data.reorderPoint = Utils::getDoubleInput("New Reorder Point: ", 0);
            curr->data.salesVelocity = Utils::getIntInput("Updated Sales Velocity: ", 0);
        }

        logActivity("Product Updated: ID " + to_string(targetId));
        cout << Utils::COLOR_GREEN << "\n[Success] Product information updated!" << Utils::COLOR_RESET << endl;
    }

    void deleteProduct() {
        Utils::printHeader("DELETE PRODUCT");
        if (!head) {
            cout << "[Info] Inventory empty." << endl;
            return;
        }

        int targetId = Utils::getIntInput("Enter Product ID to delete: ");
        Node* curr = findProductNode(targetId);
        
        if (!curr) {
            cout << Utils::COLOR_RED << "[Error] Product not found!" << Utils::COLOR_RESET << endl;
            return;
        }
        
        if (!Utils::confirmAction("permanently delete '" + curr->data.name + "'")) {
            cout << "[Cancelled] Operation aborted." << endl;
            return;
        }

        if (curr == head) {
            head = curr->next;
            if (head) head->prev = nullptr;
        } else if (curr == tail) {
            tail = curr->prev;
            if (tail) tail->next = nullptr;
        } else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
        }
        
        string deletedName = curr->data.name;
        delete curr;
        logActivity("Product Deleted: " + deletedName + " (ID: " + to_string(targetId) + ")");
        cout << Utils::COLOR_GREEN << "\n[Success] Product removed from system." << Utils::COLOR_RESET << endl;
    }

    void searchByCategory() {
        Utils::printHeader("SEARCH BY CATEGORY");
        if (!head) { cout << "[Info] Inventory empty." << endl; return; }

        string targetCat = Utils::getStringInput("Enter Category: ");
        if (targetCat.empty()) {
            cout << Utils::COLOR_RED << "[Error] Category cannot be empty!" << Utils::COLOR_RESET << endl;
            return;
        }

        Node* curr = head;
        bool found = false;
        int count = 0, totalStock = 0;
        double totalValue = 0;

        cout << "\n" << left << setw(6) << "ID" << setw(18) << "Product" << setw(10) << "Stock" 
             << setw(12) << "Value" << endl;
        cout << string(50, '-') << endl;

        while (curr) {
            if (curr->data.category == targetCat) {
                double itemValue = curr->data.stock * curr->data.sellingPrice;
                cout << left << setw(6) << curr->data.id 
                     << setw(18) << curr->data.name.substr(0, 17)
                     << setw(10) << curr->data.stock
                     << "$" << setw(11) << fixed << setprecision(2) << itemValue << endl;
                found = true;
                count++;
                totalStock += curr->data.stock;
                totalValue += itemValue;
            }
            curr = curr->next;
        }

        if (found) {
            cout << string(50, '-') << endl;
            cout << "Found " << count << " items | Total Stock: " << totalStock 
                 << " | Total Value: $" << fixed << setprecision(2) << totalValue << endl;
            logActivity("Category search: " + targetCat + " (" + to_string(count) + " results)");
        } else {
            cout << Utils::COLOR_YELLOW << "[Info] No products in category '" << targetCat << "'" << Utils::COLOR_RESET << endl;
        }
    }

    void searchByName() {
        Utils::printHeader("SEARCH BY PRODUCT NAME");
        if (!head) { cout << "[Info] Inventory empty." << endl; return; }

        string searchTerm = Utils::getStringInput("Enter product name to search: ");
        if (searchTerm.empty()) return;
        
        transform(searchTerm.begin(), searchTerm.end(), searchTerm.begin(), ::tolower);
        
        Node* curr = head;
        bool found = false;
        
        cout << "\n" << left << setw(6) << "ID" << setw(20) << "Name" << setw(15) << "Category" 
             << setw(10) << "Stock" << setw(12) << "Price" << endl;
        cout << string(70, '-') << endl;

        while (curr) {
            string prodName = curr->data.name;
            transform(prodName.begin(), prodName.end(), prodName.begin(), ::tolower);
            
            if (prodName.find(searchTerm) != string::npos) {
                cout << left << setw(6) << curr->data.id 
                     << setw(20) << curr->data.name.substr(0, 19)
                     << setw(15) << curr->data.category.substr(0, 14)
                     << setw(10) << curr->data.stock
                     << "$" << setw(11) << fixed << setprecision(2) << curr->data.sellingPrice << endl;
                found = true;
            }
            curr = curr->next;
        }
        
        if (!found) {
            cout << Utils::COLOR_YELLOW << "[Info] No products match '" << searchTerm << "'" << Utils::COLOR_RESET << endl;
        } else {
            logActivity("Name search: '" + searchTerm + "'");
        }
    }

    void searchByPriceRange() {
        Utils::printHeader("SEARCH BY PRICE RANGE");
        if (!head) { cout << "[Info] Inventory empty." << endl; return; }

        double minPrice = Utils::getDoubleInput("Minimum Price: $", 0);
        double maxPrice = Utils::getDoubleInput("Maximum Price: $", minPrice);
        
        Node* curr = head;
        int count = 0;
        
        cout << "\n" << left << setw(6) << "ID" << setw(18) << "Product" << setw(12) << "Buy Price" 
             << setw(12) << "Sell Price" << setw(10) << "Margin%" << endl;
        cout << string(65, '-') << endl;

        while (curr) {
            if (curr->data.sellingPrice >= minPrice && curr->data.sellingPrice <= maxPrice) {
                double margin = ((curr->data.sellingPrice - curr->data.purchasePrice) / 
                               curr->data.purchasePrice) * 100;
                cout << left << setw(6) << curr->data.id 
                     << setw(18) << curr->data.name.substr(0, 17)
                     << "$" << setw(10) << fixed << setprecision(2) << curr->data.purchasePrice
                     << "$" << setw(10) << curr->data.sellingPrice
                     << setw(9) << fixed << setprecision(1) << margin << "%" << endl;
                count++;
            }
            curr = curr->next;
        }
        
        cout << "\nFound " << count << " products in price range $" << minPrice << " - $" << maxPrice << endl;
        logActivity("Price range search: $" + to_string(minPrice) + " - $" + to_string(maxPrice));
    }

    void runPredictiveRestockReport() {
        Utils::printHeader("PREDICTIVE RESTOCK ANALYSIS");
        if (!head) { cout << "[System] No data to analyze." << endl; return; }

        cout << left << setw(18) << "Product" << setw(10) << "Stock" << setw(12) << "Reorder@" 
             << setw(12) << "EOQ" << setw(10) << "Status" << setw(20) << "Recommendation" << endl;
        cout << string(90, '-') << endl;

        Node* curr = head;
        int critical = 0, needsReorder = 0;

        while (curr) {
            string status, recommendation;
            
            if (curr->data.stock <= 5) {
                status = Utils::COLOR_RED + "CRITICAL" + Utils::COLOR_RESET;
                recommendation = "Order NOW - " + to_string((int)curr->data.economicOrderQty) + " units";
                critical++;
            } else if (curr->data.stock <= curr->data.reorderPoint) {
                status = Utils::COLOR_YELLOW + "REORDER" + Utils::COLOR_RESET;
                recommendation = "Plan order: " + to_string((int)curr->data.economicOrderQty) + " units";
                needsReorder++;
            } else if (curr->data.stock > curr->data.economicOrderQty * 2) {
                status = Utils::COLOR_BLUE + "OVERSTOCK" + Utils::COLOR_RESET;
                recommendation = "Consider promotion";
            } else {
                status = Utils::COLOR_GREEN + "STABLE" + Utils::COLOR_RESET;
                recommendation = "Monitor sales velocity";
            }

            cout << left << setw(18) << curr->data.name.substr(0, 17)
                 << setw(10) << curr->data.stock
                 << setw(12) << fixed << setprecision(0) << curr->data.reorderPoint
                 << setw(12) << curr->data.economicOrderQty
                 << setw(10) << status
                 << setw(20) << recommendation << endl;
            
            curr = curr->next;
        }
        
        cout << "\n" << Utils::COLOR_BOLD << "Summary:" << Utils::COLOR_RESET << " " 
             << Utils::COLOR_RED << critical << " critical" << Utils::COLOR_RESET << " | "
             << Utils::COLOR_YELLOW << needsReorder << " need reorder" << Utils::COLOR_RESET << endl;
        logActivity("Predictive analysis report generated");
    }

    void calculateProfitMargins() {
        Utils::printHeader("PROFIT MARGIN ANALYSIS");
        double totalRevenue = 0, totalCost = 0, totalProfit = 0;
        
        cout << left << setw(18) << "Product" << setw(10) << "Stock" << setw(12) << "Cost/Unit" 
             << setw(12) << "Price/Unit" << setw(12) << "Margin$" << setw(10) << "Margin%" << endl;
        cout << string(80, '-') << endl;

        Node* curr = head;
        while (curr) {
            double margin = curr->data.sellingPrice - curr->data.purchasePrice;
            double marginPct = (margin / curr->data.purchasePrice) * 100;
            double stockValue = curr->data.stock * curr->data.purchasePrice;
            double potentialRevenue = curr->data.stock * curr->data.sellingPrice;
            
            cout << left << setw(18) << curr->data.name.substr(0, 17)
                 << setw(10) << curr->data.stock
                 << "$" << setw(10) << fixed << setprecision(2) << curr->data.purchasePrice
                 << "$" << setw(10) << curr->data.sellingPrice
                 << "$" << setw(10) << margin
                 << setw(9) << fixed << setprecision(1) << marginPct << "%" << endl;
            
            totalCost += stockValue;
            totalRevenue += potentialRevenue;
            totalProfit += (margin * curr->data.stock);
            curr = curr->next;
        }
        
        double overallMargin = (totalRevenue > 0) ? (totalProfit / totalRevenue) * 100 : 0;
        
        cout << string(80, '-') << endl;
        cout << Utils::COLOR_BOLD << "Portfolio Summary:" << Utils::COLOR_RESET << endl;
        cout << "  Total Inventory Cost:  $" << fixed << setprecision(2) << totalCost << endl;
        cout << "  Potential Revenue:     $" << totalRevenue << endl;
        cout << "  Total Potential Profit: $" << totalProfit << endl;
        cout << "  Overall Margin:        " << fixed << setprecision(2) << overallMargin << "%" << endl;
        
        logActivity("Profit margin report calculated");
    }

    void generateABCAnalysis() {
        Utils::printHeader("ABC INVENTORY CLASSIFICATION");
        if (!head) { cout << "[Info] No data for analysis." << endl; return; }
        
        Node* curr = head;
        map<char, int> classCount;
        map<char, double> classValue;
        
        cout << left << setw(6) << "ID" << setw(18) << "Product" << setw(10) << "Stock" 
             << setw(14) << "Annual Value" << setw(6) << "Class" << setw(12) << "Strategy" << endl;
        cout << string(75, '-') << endl;
        
        while (curr) {
            double annualValue = curr->data.salesVelocity * 12 * curr->data.purchasePrice;
            curr->data.abcClass = calculateABCClass(annualValue);
            
            string strategy;
            switch(curr->data.abcClass) {
                case 'A': strategy = "Tight control"; break;
                case 'B': strategy = "Regular review"; break;
                case 'C': strategy = "Simple reorder"; break;
                default: strategy = "Review";
            }
            
            cout << left << setw(6) << curr->data.id 
                 << setw(18) << curr->data.name.substr(0, 17)
                 << setw(10) << curr->data.stock
                 << "$" << setw(12) << fixed << setprecision(2) << annualValue
                 << setw(6) << curr->data.abcClass
                 << setw(12) << strategy << endl;
            
            classCount[curr->data.abcClass]++;
            classValue[curr->data.abcClass] += annualValue;
            curr = curr->next;
        }
        
        cout << string(75, '-') << endl;
        cout << Utils::COLOR_BOLD << "ABC Distribution:" << Utils::COLOR_RESET << endl;
        for (char c : {'A', 'B', 'C'}) {
            cout << "  Class " << c << ": " << classCount[c] << " items (" 
                 << fixed << setprecision(1) << (classValue[c]) << " value)" << endl;
        }
        logActivity("ABC Analysis report generated");
    }

    void addSupplier() {
        Utils::printHeader("REGISTER SUPPLIER");
        Supplier newSup;
        newSup.supplierId = Utils::getIntInput("Supplier ID: ", 100, 999);
        newSup.name = Utils::getStringInput("Company Name: ");
        newSup.contact = Utils::getStringInput("Contact (Email/Phone): ");
        newSup.category = Utils::getStringInput("Product Category: ");
        newSup.address = Utils::getStringInput("Address: ", true);
        newSup.avgDeliveryDays = Utils::getDoubleInput("Avg Delivery Days: ", 1, 60);
        newSup.reliabilityScore = Utils::getDoubleInput("Reliability Score (0-1): ", 0, 1);
        
        suppliers.push_back(newSup);
        logActivity("Supplier registered: " + newSup.name);
        cout << Utils::COLOR_GREEN << "\n[Success] Supplier added to database." << Utils::COLOR_RESET << endl;
    }

    void displaySuppliers() {
        Utils::printHeader("SUPPLIER DATABASE");
        if (suppliers.empty()) { cout << "No suppliers registered." << endl; return; }

        cout << left << setw(8) << "ID" << setw(22) << "Company" << setw(18) << "Category" 
             << setw(10) << "Delivery" << setw(10) << "Reliability" << endl;
        cout << string(75, '-') << endl;

        for (const auto& s : suppliers) {
            string reliability = (s.reliabilityScore >= 0.9) ? Utils::COLOR_GREEN : 
                                (s.reliabilityScore >= 0.75) ? Utils::COLOR_YELLOW : Utils::COLOR_RED;
            cout << left << setw(8) << s.supplierId 
                 << setw(22) << s.name.substr(0, 21)
                 << setw(18) << s.category.substr(0, 17)
                 << setw(9) << fixed << setprecision(1) << s.avgDeliveryDays << " days"
                 << reliability << setw(9) << (s.reliabilityScore * 100) << "%" << Utils::COLOR_RESET << endl;
        }
    }

    void generatePurchaseOrder() {
        Utils::printHeader("GENERATE PURCHASE ORDER");
        
        int pId = Utils::getIntInput("Product ID to restock: ");
        Node* product = findProductNode(pId);
        if (!product) { cout << Utils::COLOR_RED << "[Error] Product not found!" << Utils::COLOR_RESET << endl; return; }

        displaySuppliers();
        int sId = Utils::getIntInput("Select Supplier ID: ");
        
        auto supIt = find_if(suppliers.begin(), suppliers.end(), 
                           [sId](const Supplier& s){ return s.supplierId == sId; });
        if (supIt == suppliers.end()) { cout << "[Error] Invalid supplier!" << endl; return; }
        
        int qty = Utils::getIntInput("Order Quantity: ", 1);
        double unitCost = product->data.purchasePrice;
        double subtotal = qty * unitCost;
        double tax = subtotal * config.taxRate;
        double total = subtotal + tax;
        
        string fileName = "PO_" + to_string(pId) + "_" + Utils::getCurrentDate() + ".txt";
        ofstream po(fileName);
        po << "==============================================\n";
        po << "         PURCHASE ORDER - SmartStock\n";
        po << "==============================================\n";
        po << "PO Number: PO-" << nextTransId++ << "\n";
        po << "Date: " << Utils::getCurrentDate() << "\n";
        po << "Supplier: " << supIt->name << " (ID: " << sId << ")\n";
        po << "----------------------------------------------\n";
        po << "Item: " << product->data.name << "\n";
        po << "Quantity: " << qty << " units\n";
        po << "Unit Cost: $" << fixed << setprecision(2) << unitCost << "\n";
        po << "Subtotal: $" << subtotal << "\n";
        po << "Tax (" << config.taxRate*100 << "%): $" << tax << "\n";
        po << "TOTAL: $" << total << "\n";
        po << "----------------------------------------------\n";
        po << "Expected Delivery: " << supIt->avgDeliveryDays << " days\n";
        po << "==============================================\n";
        po << "Generated by: SmartStock System v2.0\n";
        po.close();
        
        Transaction t;
        t.transId = nextTransId - 1;
        t.productId = pId;
        t.productName = product->data.name;
        t.quantity = qty;
        t.unitPrice = unitCost;
        t.totalAmount = total;
        t.timestamp = Utils::getCurrentDate();
        t.type = "RESTOCK";
        transactions.push_back(t);
        
        logActivity("PO Generated: " + fileName + " for " + product->data.name);
        cout << Utils::COLOR_GREEN << "\n[Success] Purchase Order created: " << fileName << Utils::COLOR_RESET << endl;
        cout << "Total Amount: $" << fixed << setprecision(2) << total << endl;
    }

    // =========================================================
    // MODULE D: DATA PERSISTENCE - CSV SAVE/LOAD
    // =========================================================

    void saveAllData() {
        Utils::printHeader("SAVE ALL DATA TO CSV");
        bool success = true;

        // --- A. Save Products ---
        ofstream prodFile("inventory_data.csv");
        if (prodFile.is_open()) {
            prodFile << "ID,Name,Category,Stock,PurchasePrice,SellingPrice,Velocity,ExpDate,ReorderPoint,EOQ,ABCClass,DateAdded\n";
            Node* curr = head;
            while (curr) {
                prodFile << curr->data.id << ","
                         << escapeCSV(curr->data.name) << ","
                         << escapeCSV(curr->data.category) << ","
                         << curr->data.stock << ","
                         << fixed << setprecision(2) << curr->data.purchasePrice << ","
                         << curr->data.sellingPrice << ","
                         << curr->data.salesVelocity << ","
                         << escapeCSV(curr->data.expirationDate) << ","
                         << curr->data.reorderPoint << ","
                         << curr->data.economicOrderQty << ","
                         << curr->data.abcClass << ","
                         << escapeCSV(curr->data.dateAdded) << "\n";
                curr = curr->next;
            }
            prodFile.close();
            cout << " [OK] Products saved to inventory_data.csv" << endl;
        } else {
            cout << Utils::COLOR_RED << "[Error] Cannot save products!" << Utils::COLOR_RESET << endl;
            success = false;
        }

        // --- B. Save Suppliers ---
        ofstream supFile("suppliers_data.csv");
        if (supFile.is_open()) {
            supFile << "SupplierID,Name,Contact,Category,Address,AvgDeliveryDays,ReliabilityScore\n";
            for (const auto& s : suppliers) {
                supFile << s.supplierId << ","
                        << escapeCSV(s.name) << ","
                        << escapeCSV(s.contact) << ","
                        << escapeCSV(s.category) << ","
                        << escapeCSV(s.address) << ","
                        << fixed << setprecision(2) << s.avgDeliveryDays << ","
                        << s.reliabilityScore << "\n";
            }
            supFile.close();
            cout << " [OK] Suppliers saved to suppliers_data.csv" << endl;
        } else {
            cout << Utils::COLOR_RED << "[Error] Cannot save suppliers!" << Utils::COLOR_RESET << endl;
            success = false;
        }

        // --- C. Save Transactions ---
        ofstream transFile("transactions_data.csv");
        if (transFile.is_open()) {
            transFile << "TransID,ProductID,ProductName,Quantity,UnitPrice,TotalAmount,Timestamp,Type\n";
            for (const auto& t : transactions) {
                transFile << t.transId << ","
                          << t.productId << ","
                          << escapeCSV(t.productName) << ","
                          << t.quantity << ","
                          << fixed << setprecision(2) << t.unitPrice << ","
                          << t.totalAmount << ","
                          << escapeCSV(t.timestamp) << ","
                          << escapeCSV(t.type) << "\n";
            }
            transFile.close();
            cout << " [OK] Transactions saved to transactions_data.csv" << endl;
        } else {
            cout << Utils::COLOR_RED << "[Error] Cannot save transactions!" << Utils::COLOR_RESET << endl;
            success = false;
        }

        if (success) {
            cout << Utils::COLOR_GREEN << "\n[Success] All data exported successfully!" << Utils::COLOR_RESET << endl;
            logActivity("All data exported to CSV files");
        }
    }

    void loadAllData() {
        // --- A. Load Products ---
        ifstream prodFile("inventory_data.csv");
        if (prodFile.is_open()) {
            string line;
            getline(prodFile, line); // Skip header
            int count = 0;
            while (getline(prodFile, line)) {
                vector<string> fields;
                string field;
                bool inQuotes = false;
                for (char c : line) {
                    if (c == '"') inQuotes = !inQuotes;
                    else if (c == ',' && !inQuotes) {
                        fields.push_back(field);
                        field.clear();
                    } else field += c;
                }
                fields.push_back(field);
                
                if (fields.size() >= 7) {
                    Node* newNode = new Node();
                    newNode->data.id = stoi(fields[0]);
                    newNode->data.name = fields[1];
                    newNode->data.category = fields[2];
                    newNode->data.stock = stoi(fields[3]);
                    newNode->data.purchasePrice = stod(fields[4]);
                    newNode->data.sellingPrice = stod(fields[5]);
                    newNode->data.salesVelocity = (fields.size() > 6) ? stoi(fields[6]) : 0;
                    newNode->data.expirationDate = (fields.size() > 7) ? fields[7] : "N/A";
                    newNode->data.reorderPoint = (fields.size() > 8) ? stod(fields[8]) : 10;
                    newNode->data.economicOrderQty = (fields.size() > 9) ? stod(fields[9]) : 0;
                    newNode->data.abcClass = (fields.size() > 10) ? fields[10][0] : 'C';
                    newNode->data.dateAdded = (fields.size() > 11) ? fields[11] : Utils::getCurrentDate();
                    
                    newNode->next = nullptr;
                    newNode->prev = tail;
                    if (!head) head = tail = newNode;
                    else { tail->next = newNode; tail = newNode; }
                    count++;
                }
            }
            prodFile.close();
            cout << " [OK] Loaded " << count << " products." << endl;
        }

        // --- B. Load Suppliers ---
        ifstream supFile("suppliers_data.csv");
        if (supFile.is_open()) {
            string line;
            getline(supFile, line); // Skip header
            while (getline(supFile, line)) {
                vector<string> fields;
                string field;
                bool inQuotes = false;
                for (char c : line) {
                    if (c == '"') inQuotes = !inQuotes;
                    else if (c == ',' && !inQuotes) {
                        fields.push_back(field);
                        field.clear();
                    } else field += c;
                }
                fields.push_back(field);
                
                if (fields.size() >= 5) {
                    Supplier s;
                    s.supplierId = stoi(fields[0]);
                    s.name = fields[1];
                    s.contact = fields[2];
                    s.category = fields[3];
                    s.address = (fields.size() > 4) ? fields[4] : "";
                    s.avgDeliveryDays = (fields.size() > 5) ? stod(fields[5]) : 7.0;
                    s.reliabilityScore = (fields.size() > 6) ? stod(fields[6]) : 0.85;
                    suppliers.push_back(s);
                }
            }
            supFile.close();
            cout << " [OK] Loaded " << suppliers.size() << " suppliers." << endl;
        }

        // --- C. Load Transactions ---
        ifstream transFile("transactions_data.csv");
        if (transFile.is_open()) {
            string line;
            getline(transFile, line); // Skip header
            while (getline(transFile, line)) {
                vector<string> fields;
                string field;
                bool inQuotes = false;
                for (char c : line) {
                    if (c == '"') inQuotes = !inQuotes;
                    else if (c == ',' && !inQuotes) {
                        fields.push_back(field);
                        field.clear();
                    } else field += c;
                }
                fields.push_back(field);
                
                if (fields.size() >= 6) {
                    Transaction t;
                    t.transId = stoi(fields[0]);
                    t.productId = stoi(fields[1]);
                    t.productName = fields[2];
                    t.quantity = stoi(fields[3]);
                    t.unitPrice = stod(fields[4]);
                    t.totalAmount = stod(fields[5]);
                    t.timestamp = (fields.size() > 6) ? fields[6] : "";
                    t.type = (fields.size() > 7) ? fields[7] : "UNKNOWN";
                    transactions.push_back(t);
                    
                    if (t.transId >= nextTransId) nextTransId = t.transId + 1;
                }
            }
            transFile.close();
            cout << " [OK] Loaded " << transactions.size() << " transactions." << endl;
        }
        
        logActivity("All data loaded from CSV files");
    }

    void autoSaveAll() {
        if (config.autoBackup) {
            system("mkdir -p ./backups 2>/dev/null"); 
            
            string timestamp = Utils::getCurrentDate() + "_" + to_string(time(nullptr) % 86400);
            
            string cmd = "cp inventory_data.csv ./backups/backup_products_" + timestamp + ".csv 2>/dev/null";
            system(cmd.c_str());
            
            cmd = "cp suppliers_data.csv ./backups/backup_suppliers_" + timestamp + ".csv 2>/dev/null";
            system(cmd.c_str());
            
            cmd = "cp transactions_data.csv ./backups/backup_trans_" + timestamp + ".csv 2>/dev/null";
            system(cmd.c_str());
            
            logActivity("Auto-backup created at ./backups/");
        }
        saveAllData(); 
    }

    void saveConfiguration() {
        ofstream cfg("smartstock.cfg");
        cfg << "company=" << config.companyName << "\n";
        cfg << "currency=" << config.currency << "\n";
        cfg << "taxrate=" << config.taxRate << "\n";
        cfg << "lowstockalert=" << (config.enableLowStockAlert ? "1" : "0") << "\n";
        cfg << "lowstockthreshold=" << config.lowStockThreshold << "\n";
        cfg << "autobackup=" << (config.autoBackup ? "1" : "0") << "\n";
        cfg << "backuppath=" << config.backupPath << "\n";
        cfg.close();
    }
    
    void loadConfiguration() {
        ifstream cfg("smartstock.cfg");
        if (!cfg.is_open()) return;  
        
        string line;
        while (getline(cfg, line)) {
            size_t eq = line.find('=');
            if (eq == string::npos) continue;
            string key = line.substr(0, eq);
            string val = line.substr(eq + 1);
            
            if (key == "company") config.companyName = val;
            else if (key == "currency") config.currency = val;
            else if (key == "taxrate") config.taxRate = stod(val);
            else if (key == "lowstockalert") config.enableLowStockAlert = (val == "1");
            else if (key == "lowstockthreshold") config.lowStockThreshold = stoi(val);
            else if (key == "autobackup") config.autoBackup = (val == "1");
            else if (key == "backuppath") config.backupPath = val;
        }
        cfg.close();
    }

    void sortData() {
        if (!head) return;
        _quickSort(head, tail);
        cout << Utils::COLOR_GREEN << "[System] Data sorted by ID using Quick Sort" << Utils::COLOR_RESET << endl;
        logActivity("Inventory sorted by ID");
    }

    void searchProduct() {
        int id = Utils::getIntInput("Enter Product ID: ");
        Node* curr = findProductNode(id);
        if (curr) {
            cout << "\n" << Utils::COLOR_BOLD << "Product Found:" << Utils::COLOR_RESET << endl;
            cout << "Name: " << curr->data.name << " | Category: " << curr->data.category << endl;
            cout << "Stock: " << curr->data.stock << " | Prices: $" << curr->data.purchasePrice 
                 << " -> $" << curr->data.sellingPrice << endl;
            cout << "ABC: " << curr->data.abcClass << " | EOQ: " << curr->data.economicOrderQty << endl;
        } else {
            cout << Utils::COLOR_RED << "[Error] Product not found." << Utils::COLOR_RESET << endl;
        }
    }

    void logActivity(string msg) {
        ofstream log("audit_trail.txt", ios::app);
        log << "[" << Utils::getCurrentDate() << "] " << msg << endl;
        log.close();
    }
    
    void viewAuditTrail() {
        Utils::printHeader("SYSTEM AUDIT TRAIL");
        ifstream log("audit_trail.txt");
        if (!log.is_open()) { cout << "[Info] No audit log found." << endl; return; }
        
        string line;
        int count = 0;
        cout << left << setw(12) << "Timestamp" << setw(60) << "Activity" << endl;
        cout << string(75, '-') << endl;
        
        while (getline(log, line)) {
            cout << line << endl;
            count++;
        }
        log.close();
        cout << "\nTotal entries: " << count << endl;
    }
    
    void showHelp() {
        Utils::printHeader("SMARTSTOCK HELP");
        cout << "Available Commands by Module:\n\n";
        cout << Utils::COLOR_BOLD << "[Inventory Management]" << Utils::COLOR_RESET << endl;
        cout << "  1.1  Add new product with full details\n";
        cout << "  1.2  View all inventory with status indicators\n";
        cout << "  1.3  Sort inventory by ID (Quick Sort)\n";
        cout << "  1.4  Search product by exact ID\n";
        cout << "  1.5  Search products by category\n";
        cout << "  1.6  Search products by name (partial match)\n";
        cout << "  1.7  Search products by price range\n";
        cout << "  1.8  Edit existing product details\n";
        cout << "  1.9  Delete product (with confirmation)\n\n";
        
        cout << Utils::COLOR_BOLD << "[Analytics & Reporting]" << Utils::COLOR_RESET << endl;
        cout << "  2.1  Predictive restock analysis\n";
        cout << "  2.2  Profit margin calculation\n";
        cout << "  2.3  ABC inventory classification\n\n";
        
        cout << Utils::COLOR_BOLD << "[Supplier Management]" << Utils::COLOR_RESET << endl;
        cout << "  3.1  View supplier database\n";
        cout << "  3.2  Register new supplier\n";
        cout << "  3.3  Generate purchase order (PO)\n\n";
        
        cout << Utils::COLOR_BOLD << "[System]" << Utils::COLOR_RESET << endl;
        cout << "  4.1  Save ALL data to CSV (Products+Suppliers+Trans)\n";
        cout << "  4.2  Load ALL data from CSV\n";
        cout << "  4.3  View audit trail\n";
        cout << "  4.4  Save configuration\n";
        cout << "  4.5  Show this help\n";
        cout << "  0    Exit application\n\n";
        
        cout << Utils::COLOR_YELLOW << "Tips:" << Utils::COLOR_RESET << endl;
        cout << "  - Use Enter to skip optional fields\n";
        cout << "  - All numeric inputs are validated\n";
        cout << "  - Critical stock items highlighted in red\n";
        cout << "  - Auto-backup on exit (configurable)\n";
    }
};

// =========================================================
// MAIN APPLICATION LOOP
// =========================================================

int main() {
    Utils::initColors();
    Utils::printSplashScreen(); 
    SmartStock app;
    int mainChoice, subChoice;
    
    do {
        Utils::printHeader("SMARTSTOCK MAIN MENU");
        cout << Utils::COLOR_BOLD << "1." << Utils::COLOR_RESET << " Inventory Management\n";
        cout << Utils::COLOR_BOLD << "2." << Utils::COLOR_RESET << " Analytics & Reporting\n";
        cout << Utils::COLOR_BOLD << "3." << Utils::COLOR_RESET << " Supplier Management\n";
        cout << Utils::COLOR_BOLD << "4." << Utils::COLOR_RESET << " System Utilities\n";
        cout << Utils::COLOR_BOLD << "0." << Utils::COLOR_RESET << " Exit Application\n";
        cout << string(40, '-') << endl;
        cout << "Select option (0-4): ";
        
        mainChoice = Utils::getIntInput("", 0, 4);
        
        switch(mainChoice) {
            case 1: 
                do {
                    Utils::printHeader("INVENTORY MANAGEMENT");
                    cout << "1. Add Product\n2. View All Products\n3. Sort by ID\n";
                    cout << "4. Search by ID\n5. Search by Category\n6. Search by Name\n";
                    cout << "7. Search by Price\n8. Edit Product\n9. Delete Product\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choice: ";
                    subChoice = Utils::getIntInput("", 0, 9);
                    
                    switch(subChoice) {
                        case 1: app.addProduct(); break;
                        case 2: app.displayAll(); break;
                        case 3: app.sortData(); break;
                        case 4: app.searchProduct(); break;
                        case 5: app.searchByCategory(); break;
                        case 6: app.searchByName(); break;
                        case 7: app.searchByPriceRange(); break;
                        case 8: app.editProduct(); break;
                        case 9: app.deleteProduct(); break;
                        case 0: break;
                        default: cout << Utils::COLOR_RED << "Invalid option!" << Utils::COLOR_RESET << endl;
                    }
                    if (subChoice != 0) {
                        cout << "\nPress Enter to continue...";
                        cin.get();
                        system("clear");
                    }
                } while (subChoice != 0);
                break;
                
            case 2: 
                do {
                    Utils::printHeader("ANALYTICS & REPORTING");
                    cout << "1. Predictive Restock Report\n";
                    cout << "2. Profit Margin Analysis\n";
                    cout << "3. ABC Classification Report\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choice: ";
                    subChoice = Utils::getIntInput("", 0, 3);
                    
                    switch(subChoice) {
                        case 1: app.runPredictiveRestockReport(); break;
                        case 2: app.calculateProfitMargins(); break;
                        case 3: app.generateABCAnalysis(); break;
                        case 0: break;
                        default: cout << Utils::COLOR_RED << "Invalid option!" << Utils::COLOR_RESET << endl;
                    }
                    if (subChoice != 0) {
                        cout << "\nPress Enter to continue...";
                        cin.get();
                        system("clear");
                    }
                } while (subChoice != 0);
                break;
                
            case 3: 
                do {
                    Utils::printHeader("SUPPLIER MANAGEMENT");
                    cout << "1. View Suppliers\n2. Add Supplier\n3. Generate PO\n";
                    cout << "0. Back to Main Menu\n";
                    cout << "Choice: ";
                    subChoice = Utils::getIntInput("", 0, 3);
                    
                    switch(subChoice) {
                        case 1: app.displaySuppliers(); break;
                        case 2: app.addSupplier(); break;
                        case 3: app.generatePurchaseOrder(); break;
                        case 0: break;
                        default: cout << Utils::COLOR_RED << "Invalid option!" << Utils::COLOR_RESET << endl;
                    }
                    if (subChoice != 0) {
                        cout << "\nPress Enter to continue...";
                        cin.get();
                        system("clear");
                    }
                } while (subChoice != 0);
                break;
                
            case 4: 
                do {
                    Utils::printHeader("SYSTEM UTILITIES");
                    cout << "1. Save ALL Data to CSV (Products+Suppliers+Trans)\n";
                    cout << "2. Load ALL Data from CSV\n";
                    cout << "3. View Audit Trail\n4. Save Configuration\n";
                    cout << "5. Show Help\n0. Back to Main Menu\n";
                    cout << "Choice: ";
                    subChoice = Utils::getIntInput("", 0, 5);
                    
                    switch(subChoice) {
                        case 1: app.saveAllData(); break;      // Updated: call new function
                        case 2: app.loadAllData(); break;      // Updated: call new function
                        case 3: app.viewAuditTrail(); break;
                        case 4: app.saveConfiguration(); break;
                        case 5: app.showHelp(); break;
                        case 0: break;
                        default: cout << Utils::COLOR_RED << "Invalid option!" << Utils::COLOR_RESET << endl;
                    }
                    if (subChoice != 0) {
                        cout << "\nPress Enter to continue...";
                        cin.get();
                        system("clear");
                    }
                } while (subChoice != 0);
                break;
                
            case 0:
                cout << Utils::COLOR_YELLOW << "\nSaving configuration and shutting down..." << Utils::COLOR_RESET << endl;
                // Auto-save sudah dipanggil di destructor, jadi cukup goodbye message
                cout << "[OK] Goodbye! Thank you for using SmartStock." << endl;
                break;
                
            default:
                cout << Utils::COLOR_RED << "Invalid selection. Please try again." << Utils::COLOR_RESET << endl;
        }
        
        if (mainChoice != 0) {
            cout << "\n" << string(50, '-') << endl;
            cout << "Press Enter to return to main menu...";
            cin.get();
            system("clear");
        }
        
    } while (mainChoice != 0);
    
    return 0;
}
