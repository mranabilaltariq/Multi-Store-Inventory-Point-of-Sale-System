#include<iostream>
#include<string>
#include<iomanip>
#include<limits>
#include<vector>
#include<fstream>
using namespace std;
class Product {
private:
    string sku, name, category;
    double price, costPrice;
    int stock, reorderLevel;
public:
    Product() {
        sku = ""; name = ""; category = "";
        price = 0; costPrice = 0; stock = 0; reorderLevel = 0;
    }
    void setProduct(string s, string n, string c, double p, double cost, int qty, int level) {
        sku = s; name = n; category = c;
        if (p >= 0) price = p;
        if (cost >= 0) costPrice = cost;
        if (qty >= 0) stock = qty;
        if (level >= 0) reorderLevel = level;
    }
    string getSKU() { return sku; }
    string getName() { return name; }
    string getCategory() { return category; }
    double getPrice() { return price; }
    double getCostPrice() { return costPrice; }
    int getStock() { return stock; }
    int getReorderLevel() { return reorderLevel; }
    bool addStock(int qty) {
        if (qty <= 0) return false;
        stock += qty;
        return true;
    }

    bool sellStock(int qty) {
        if (qty <= 0 || qty > stock) return false;
        stock -= qty;
        return true;
    }
    void display() {
        cout << sku << " | " << name << " | " << category
             << " | Price: "<< fixed << setprecision(2)<< price << " | Stock: " << stock
             << " | Reorder level: " << reorderLevel << endl;
    }

    bool isLowStock() { return stock <= reorderLevel; }
};
class PhysicalProduct : public Product {
public:
    void showType() { cout << "Product type: Physical product" << endl; }
};

class DigitalProduct : public Product {
public:
    void showType() { cout << "Product type: Digital product" << endl; }
};

class Inventory {
private:
    vector<Product> products;
public:
    int findProduct(string sku) {
        for (int i = 0; i < products.size(); i++)
            if (products[i].getSKU() == sku) return i;
        return -1;
    }

    bool addProduct(string sku, string name, string category,
                    double price, double cost, int qty, int level) {
        if ( findProduct(sku) != -1 ||
            sku == "" || name == "" || price < 0 || cost < 0 || qty < 0 || level < 0)
            return false;

        Product p;
        p.setProduct(sku, name, category, price, cost, qty, level);
        products.push_back(p);
        return true;
    }

    void showProducts() {
        if (products.empty()) cout << "No products registered." << endl;
        for (int i = 0; i < products.size(); i++) products[i].display();
    }

    bool receiveStock(string sku, int qty) {
        int i = findProduct(sku);
        if (i == -1) return false;
        return products[i].addStock(qty);
    }

    bool sellStock(string sku, int qty) {
        int i = findProduct(sku);
        if (i == -1) return false;
        return products[i].sellStock(qty);
    }

    Product* getProduct(string sku) {
        int i = findProduct(sku);
        if (i == -1) return nullptr;
        return &products[i];
    }

    Product* getProductAt(int i) {
        if (i < 0 || i >= products.size()) return nullptr;
        return &products[i];
    }

    void showLowStock() {
        bool found = false;
        for (int i = 0; i < products.size(); i++) {
            if (products[i].isLowStock()) {
                products[i].display();
                found = true;
            }
        }
        if (!found) cout << "No low-stock products." << endl;
    }
    void saveToFile(string filename){
    ofstream file(filename);
    if (!file) {
            cout << "Error saving inventory." << endl;
            return;
        }
        for (int i = 0; i < products.size(); i++) {
            file << products[i].getSKU() << "|"
                 << products[i].getName() << "|"
                 << products[i].getCategory() << "|"
                 << products[i].getPrice() << "|"
                 << products[i].getCostPrice() << "|"
                 << products[i].getStock() << "|"
                 << products[i].getReorderLevel() << "\n";
        }
        file.close();
    }
    void loadFromFile(string filename) {
        ifstream file(filename);
        if (!file) return;

        products.clear();
        string sku, name, category, temp;
        double price, cost;
        int qty, level;

        while (getline(file, sku, '|')) {
            getline(file, name, '|');
            getline(file, category, '|');
            getline(file, temp, '|'); price = stod(temp);
            getline(file, temp, '|'); cost = stod(temp);
            getline(file, temp, '|'); qty = stoi(temp);
            getline(file, temp);      level = stoi(temp);

            addProduct(sku, name, category, price, cost, qty, level);
        }
        file.close();
    }
    void clearData() { products.clear(); }
};

class Discount {
public:
    virtual double calculate(double amount) = 0;
    virtual string getName() = 0;
    virtual ~Discount() {}
};

class NoDiscount : public Discount {
public:
    double calculate(double amount) override { return amount; }
    string getName() override { return "No discount"; }
};

class PercentageDiscount : public Discount {
private:
    double percentage;
public:
    PercentageDiscount(double p) { percentage = p; }
    double calculate(double amount) override{
        if (percentage < 0 || percentage > 100) return amount;
        return amount - (amount * percentage / 100);
    }
    string getName() override { return "Percentage discount"; }
};

class FlatDiscount : public Discount {
private:
    double amountOff;
public:
    FlatDiscount(double a) { amountOff = a; }
    double calculate(double amount) override {
        if (amountOff < 0) return amount;
        if (amountOff > amount) return 0;
        return amount - amountOff;
    }
    string getName() override { return "Flat discount"; }
};

class Billing {
private:
    int invoiceNumber;
    static int nextInvoice;
    double subtotal, discountAmount, tax, total;

public:
    Billing() {
        invoiceNumber = nextInvoice++;
        subtotal = 0; discountAmount = 0; tax = 0; total = 0;
    }

    bool addItem(Inventory &inventory, string sku, int qty) {
        Product *p = inventory.getProduct(sku);
        if (p == nullptr || qty <= 0 || qty > p->getStock()) return false;

        double line = p->getPrice() * qty;
        subtotal += line;
        return true;
    }

    bool completeSale(Inventory &inventory, string sku, int qty) {
        Product *p = inventory.getProduct(sku);
        if (p == nullptr || qty <= 0 || qty > p->getStock()) return false;
        subtotal += p->getPrice() * qty;
        if (!inventory.sellStock(sku, qty)) return false;
        return true;
    }

    void applyDiscount(Discount &d) {
        double newAmount = d.calculate(subtotal);
        if (newAmount < 0) newAmount = 0;
        discountAmount = subtotal - newAmount;
        subtotal = newAmount;
    }

    void calculateTotal(double taxRate) {
        if (taxRate < 0) taxRate = 0;
        tax = subtotal * taxRate / 100;
        total = subtotal + tax;
    }

    void printInvoice() {
        cout << fixed << setprecision(2);
        cout << "\n========== INVOICE ==========" << endl;
        cout << "Invoice number: " << invoiceNumber << endl;
        cout << "Original subtotal: " << (subtotal + discountAmount) << endl;
        cout << "Discount: " << discountAmount << endl;
        cout << "Subtotal after discount: " << subtotal << endl;
        cout << "Tax: " << tax << endl;
        cout << "Grand total: " << total << endl;
        cout << "=============================" << endl;
    }

    double getTotal() { return total; }
    double getSubtotal() { return subtotal; }
    static void saveNextInvoice(string filename) {
        ofstream file(filename);
        if (!file) return;
        file << nextInvoice;
        file.close();
    }

    static void loadNextInvoice(string filename) {
        ifstream file(filename);
        if (!file) return;
        file >> nextInvoice;
        file.close();
    }
    static void resetNextInvoice() { nextInvoice = 1001; }
};
int Billing::nextInvoice = 1001;
class Supplier {
private:
    int supplierID;
    string name, phone;
public:
    Supplier() { supplierID = 0; name = ""; phone = ""; }
    void setSupplier(int id, string n, string p) {
        supplierID = id; name = n; phone = p;
    }
    int getID() { return supplierID; }
    string getName() { return name; }
    string getPhone() { return phone; }
    void display() {
        cout << "Supplier ID: " << supplierID << " | Name: " << name
             << " | Phone: " << phone << endl;
    }
};

class PurchaseOrder {
private:
    int orderNumber, supplierID, quantity;
    string sku, status;
public:
    PurchaseOrder() {
        orderNumber = 0; supplierID = 0; quantity = 0; sku = ""; status = "Pending";
    }
    void create(int no, int sid, string s, int qty) {
        orderNumber = no; supplierID = sid; sku = s; quantity = qty; status = "Pending";
    }
    void markShipped() {
        if (status == "Pending") status = "Shipped";
        else cout << "Order cannot be shipped from its current status." << endl;
    }
    void markDelivered() {
        if (status == "Shipped") status = "Delivered";
        else cout << "Order must be shipped before delivery." << endl;
    }
    void display() {
        cout << "PO #" << orderNumber << " | SKU: " << sku
             << " | Quantity: " << quantity << " | Supplier ID: "
             << supplierID << " | Status: " << status << endl;
    }
};

class SupplierManager {
private:
    vector<Supplier> suppliers;
    vector<PurchaseOrder> orders;
    int  nextOrder;
public:
    SupplierManager() { nextOrder = 881; }

    bool addSupplier(int id, string name, string phone) {
        if ( id <= 0 || name == "") return false;
        for (int i = 0; i < suppliers.size(); i++)
            if (suppliers[i].getID() == id) return false;
        Supplier s;
        s.setSupplier(id, name, phone);
        suppliers.push_back(s);
        return true;
    }

    void showSuppliers() {
        if (suppliers.empty()) cout << "No suppliers registered." << endl;
        for (int i = 0; i < suppliers.size(); i++) suppliers[i].display();
    }

    bool createOrder(int supplierID, string sku, int qty) {
        if ( qty <= 0) return false;
        bool found = false;
        for (int i = 0; i < suppliers.size(); i++)
            if (suppliers[i].getID() == supplierID) found = true;
        if (!found) return false;
        PurchaseOrder p1;
        p1.create(nextOrder++, supplierID, sku, qty);
        orders.push_back(p1);
        return true;
    }

    void showOrders() {
        if (orders.empty()) cout << "No purchase orders." << endl;
        for (int i = 0; i < orders.size(); i++) orders[i].display();
    }

    void autoReorder(Inventory &inventory, int supplierID, string sku, int orderQty) {
        Product *p = inventory.getProduct(sku);
        if (p == nullptr) { cout << "Product not found." << endl; return; }
        if (p->isLowStock()) {
            if (createOrder(supplierID, sku, orderQty))
                cout << "Low stock! Purchase order created successfully." << endl;
            else cout << "Could not create purchase order. Check supplier and order quantity." << endl;
        } else cout << "Stock level is sufficient. No order required." << endl;
    }
};

class Payment {
public:
    virtual bool pay(double amount) = 0;
    virtual string paymentName() = 0;
    virtual ~Payment() {}
};

class CashPayment : public Payment {
private:
    double cashReceived;
public:
    CashPayment(double cash) { cashReceived = cash; }
    bool pay(double amount) override {
        if (cashReceived < amount || amount < 0) return false;
        cout << fixed << setprecision(2) << "Change returned: " << cashReceived - amount << endl;
        return true;
    }
    string paymentName() override { return "Cash"; }
};

class CardPayment : public Payment {
private:
    string cardNumber;
public:
    CardPayment(string card) { cardNumber = card; }
    bool pay(double amount) override {
        if (cardNumber == "" || amount <= 0) return false;
        cout << "Card payment approved (simulation)." << endl;
        return true;
    }
    string paymentName() override { return "Credit/Debit Card"; }
};

class WalletPayment : public Payment {
private:
    double balance;
public:
    WalletPayment(double b) { balance = b; }
    bool pay(double amount) override{
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        cout << fixed << setprecision(2) << "Remaining wallet balance: " << balance << endl;
        return true;
    }
    string paymentName() override { return "Digital Wallet"; }
};

class SalesAnalytics {
private:
    double totalRevenue, totalCost;
    int totalUnits, transactions;
public:
    SalesAnalytics() {
        totalRevenue = 0; totalCost = 0; totalUnits = 0; transactions = 0;
    }

    void recordSale(double revenue, double cost, int units) {
        if (revenue < 0 || cost < 0 || units <= 0) return;
        totalRevenue += revenue;
        totalCost += cost;
        totalUnits += units;
        transactions++;
    }

    double getProfit() { return totalRevenue - totalCost; }

    void showReport() {
        cout << fixed << setprecision(2);
        cout << "\n========== DAILY SALES REPORT ==========" << endl;
        cout << "Total transactions: " << transactions << endl;
        cout << "Units sold: " << totalUnits << endl;
        cout << "Total revenue: " << totalRevenue << endl;
        cout << "Total cost: " << totalCost << endl;
        cout << "Gross profit: " << getProfit() << endl;
        if (totalRevenue > 0)
            cout << "Profit margin: " << (getProfit() / totalRevenue) * 100 << "%" << endl;
        else cout << "Profit margin: 0.00%" << endl;
        cout << "========================================" << endl;
    }
    void logTransaction(string sku, int qty, double total) {
        ofstream file("transactions.txt", ios::app);
        if (!file) return;
        file << fixed << setprecision(2)
             << sku << " | Qty: " << qty << " | Total: " << total << "\n";
        file.close();
    }

    void saveToFile(string filename) {
        ofstream file(filename);
        if (!file) return;
        file << totalRevenue << "\n"
             << totalCost << "\n"
             << totalUnits << "\n"
             << transactions << "\n";
        file.close();
    }

    void loadFromFile(string filename) {
        ifstream file(filename);
        if (!file) return;
        file >> totalRevenue >> totalCost >> totalUnits >> transactions;
        file.close();
    }
    void clearData() {
    totalRevenue = 0; totalCost = 0; totalUnits = 0; transactions = 0;
}
};

int main() {
    Inventory inventory;
    SupplierManager supplierManager;
    SalesAnalytics analytics;
    inventory.loadFromFile("inventory.txt");
    analytics.loadFromFile("analytics.txt");
    Billing::loadNextInvoice("invoice_seq.txt");
    int choice = 0;

    while (choice != 11) {
        cout << "\n===== MULTI-STORE INVENTORY AND POS SYSTEM =====" << endl;
        cout << "1. Add product" << endl;
        cout << "2. View all products" << endl;
        cout << "3. Receive stock" << endl;
        cout << "4. Sell product / Checkout" << endl;
        cout << "5. View low-stock products" << endl;
        cout << "6. Add supplier" << endl;
        cout << "7. Create purchase order" << endl;
        cout << "8. View suppliers and purchase orders" << endl;
        cout << "9. View sales report" << endl;
        cout << "10. Reset/Remove all the data" << endl;
        cout << "11. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number." << endl;
                continue;
                }

        switch (choice) {
        case 1: {
            string sku, name, category;
            double price, cost;
            int qty, level;
            cout << "Enter SKU: "; cin >> sku;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter product name : "; getline(cin,name);
            cout << "Enter category: "; getline(cin ,category);
            cout << "Enter selling price: "; cin >> price;
            cout << "Enter cost price: "; cin >> cost;
            cout << "Enter opening stock: "; cin >> qty;
            cout << "Enter reorder level: "; cin >> level;
            if (inventory.addProduct(sku, name, category, price, cost, qty, level)){
                cout << "Product added successfully." << endl;
                inventory.saveToFile("inventory.txt");}
            else
                cout << "Invalid details, duplicate SKU or product limit reached." << endl;
            break;
        }
        case 2:
            inventory.showProducts();
            break;

        case 3: {
            string sku;
            int qty;
            cout << "Enter SKU: "; cin >> sku;
            cout << "Quantity to receive: "; cin >> qty;
            if (inventory.receiveStock(sku, qty)){
                cout << "Stock updated." << endl;
                inventory.saveToFile("inventory.txt");}
            else
                cout << "Stock update failed." << endl;
            break;
        }
        case 4: {
            string sku;
            int qty, discountChoice, paymentChoice;
            double taxRate, discountValue, cash;
            cout << "Enter SKU: "; cin >> sku;
            cout << "Enter quantity: "; cin >> qty;

            Product *p = inventory.getProduct(sku);
            if (p == nullptr || qty <= 0 || qty > p->getStock()) {
                cout << "Product not found or insufficient stock." << endl;
                continue;
            }

            Billing bill;
            double originalAmount = p->getPrice() * qty;
            bill.completeSale(inventory, sku, qty);
            cout << "Subtotal: " << originalAmount << endl;
            cout << "Discount: 0 None, 1 Percentage, 2 Flat amount: ";
            cin >> discountChoice;

            switch (discountChoice) {
            case 0: {
                NoDiscount d;
                bill.applyDiscount(d);
                break;
                }
            case 1: {
                cout << "Enter percentage (0-100): "; cin >> discountValue;
                PercentageDiscount d(discountValue);
                bill.applyDiscount(d);
                break;
            }
            case 2: {
                cout << "Enter discount amount: "; cin >> discountValue;
                FlatDiscount d(discountValue);
                bill.applyDiscount(d);
                break;}
            default:{
                cout << "Invalid discount option. No discount applied." << endl;
                break;
            }
            }

            cout << "Enter tax percentage: "; cin >> taxRate;
            bill.calculateTotal(taxRate);
            bill.printInvoice();

            cout << "Payment: 1 Cash, 2 Card, 3 Wallet: ";
            cin >> paymentChoice;
            bool paid = false;

            switch (paymentChoice) {
            case 1: {
                cout << "Cash received: "; cin >> cash;
                CashPayment method(cash);
                paid = method.pay(bill.getTotal());
                cout << "Payment method: " << method.paymentName() << endl;
                break;
            }
            case 2: {
                string card;
                cout << "Enter card number: "; cin >> card;
                CardPayment method(card);
                paid = method.pay(bill.getTotal());
                cout << "Payment method: " << method.paymentName() << endl;
                break;
            }
            case 3: {
                double balance;
                cout << "Enter wallet balance: "; cin >> balance;
                WalletPayment method(balance);
                paid = method.pay(bill.getTotal());
                cout << "Payment method: " << method.paymentName() << endl;
                break;}
            default:{
                cout << "Invalid payment option." << endl;
                break;
            }
            }
            if (paid) {
                analytics.recordSale(bill.getSubtotal(), p->getCostPrice() * qty, qty);
                analytics.logTransaction(sku, qty, bill.getTotal());
                inventory.saveToFile("inventory.txt");
                analytics.saveToFile("analytics.txt");
                Billing::saveNextInvoice("invoice_seq.txt");
                cout << "Checkout successful. Thank you!" << endl;
                if (p->isLowStock())
                    cout << "LOW STOCK ALERT: Reorder this product." << endl;
            } else {
                // Restore stock if payment is not approved.
                inventory.receiveStock(sku, qty);
                cout << "Payment failed. Sale cancelled and stock restored." << endl;
            }
            break; // Added missing break
        }
        case 5:
            inventory.showLowStock();
            break;

        case 6: {
            int id;
            string name, phone;
            cout << "Supplier ID: "; cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Supplier name: "; getline(cin ,name);
            cout << "Supplier phone: "; getline(cin ,phone);
            if (supplierManager.addSupplier(id, name, phone))
                cout << "Supplier added." << endl;
            else
                cout << "Supplier could not be added." << endl;
            break;
        }
        case 7: {
            int id, qty;
            string sku;
            cout << "Supplier ID: "; cin >> id;
            cout << "Product SKU: "; cin >> sku;
            cout << "Order quantity: "; cin >> qty;
            supplierManager.autoReorder(inventory, id, sku, qty);
            break;
        }
        case 8:
            cout << "\n--- SUPPLIERS ---" << endl;
            supplierManager.showSuppliers();
            cout << "--- PURCHASE ORDERS ---" << endl;
            supplierManager.showOrders();
            break;

        case 9:
            analytics.showReport();
            break;
        case 10:
            char confirm;
            cout << "Reset ALL saved data? (y/n): ";
             cin >> confirm;
            if (confirm == 'y' || confirm == 'Y') {
            inventory.clearData();
            analytics.clearData();
            Billing::resetNextInvoice();
            remove("inventory.txt");
            remove("analytics.txt");
            remove("transactions.txt");
            remove("invoice_seq.txt");
            cout << "All data has been reset." << endl;
}
        case 11:
            cout << "Thank you for using the POS System." << endl;
            break;

        default:
            cout << "Invalid menu choice." << endl;
            break;
        }
    }

    return 0;
}
