#include <iostream>
#include <cmath>
#include <limits>
#include <string>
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
        if (qty <= 0 || qty > numeric_limits<int>::max() - stock) return false;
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
             << " | Price: " << price << " | Stock: " << stock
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
    Product products[100];
    int count;

public:
    Inventory() { count = 0; }

    int findProduct(string sku) {
        for (int i = 0; i < count; i++)
            if (products[i].getSKU() == sku) return i;
        return -1;
    }

    bool addProduct(string sku, string name, string category,
                    double price, double cost, int qty, int level) {
        if (count >= 100 || findProduct(sku) != -1 ||
            sku == "" || name == "" || !isfinite(price) || !isfinite(cost) ||
            price < 0 || cost < 0 || qty < 0 || level < 0)
            return false;

        products[count].setProduct(sku, name, category, price, cost, qty, level);
        count++;
        return true;
    }

    void showProducts() {
        if (count == 0) cout << "No products registered." << endl;
        for (int i = 0; i < count; i++) products[i].display();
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
        if (i == -1) return 0;
        return &products[i];
    }

    int getCount() { return count; }

    Product* getProductAt(int i) {
        if (i < 0 || i >= count) return 0;
        return &products[i];
    }

    void showLowStock() {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (products[i].isLowStock()) {
                products[i].display();
                found = true;
            }
        }
        if (!found) cout << "No low-stock products." << endl;
    }
};

class Discount {
public:
    virtual double calculate(double amount) = 0;
    virtual string getName() = 0;
};

class NoDiscount : public Discount {
public:
    double calculate(double amount) { return amount; }
    string getName() { return "No discount"; }
};

class PercentageDiscount : public Discount {
private:
    double percentage;
public:
    PercentageDiscount(double p) { percentage = p; }
    double calculate(double amount) {
        if (!isfinite(percentage) || percentage < 0 || percentage > 100) return amount;
        return amount - (amount * percentage / 100);
    }
    string getName() { return "Percentage discount"; }
};

class FlatDiscount : public Discount {
private:
    double amountOff;
public:
    FlatDiscount(double a) { amountOff = a; }
    double calculate(double amount) {
        if (!isfinite(amountOff) || amountOff < 0) return amount;
        if (amountOff > amount) return 0;
        return amount - amountOff;
    }
    string getName() { return "Flat discount"; }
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
        if (p == 0 || qty <= 0 || qty > p->getStock()) return false;

        double line = p->getPrice() * qty;
        subtotal += line;
        return true;
    }

    bool completeSale(Inventory &inventory, string sku, int qty) {
        Product *p = inventory.getProduct(sku);
        if (p == 0 || qty <= 0 || qty > p->getStock()) return false;
        if (!inventory.sellStock(sku, qty)) return false;
        subtotal += p->getPrice() * qty;
        return true;
    }

    void applyDiscount(Discount &d) {
        double newAmount = d.calculate(subtotal);
        if (!isfinite(newAmount) || newAmount < 0) newAmount = 0;
        if (newAmount > subtotal) newAmount = subtotal;
        discountAmount = subtotal - newAmount;
    }

    void calculateTotal(double taxRate) {
        if (!isfinite(taxRate) || taxRate < 0) taxRate = 0;
        double discountedSubtotal = subtotal - discountAmount;
        tax = discountedSubtotal * taxRate / 100;
        total = discountedSubtotal + tax;
    }

    void printInvoice() {
        cout << "\n========== INVOICE ==========" << endl;
        cout << "Invoice number: " << invoiceNumber << endl;
        cout << "Subtotal: " << subtotal << endl;
        cout << "Discount: " << discountAmount << endl;
        cout << "Subtotal after discount: " << subtotal - discountAmount << endl;
        cout << "Tax: " << tax << endl;
        cout << "Grand total: " << total << endl;
        cout << "=============================" << endl;
    }

    double getTotal() { return total; }
    double getSubtotal() { return subtotal - discountAmount; }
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
    Supplier suppliers[50];
    PurchaseOrder orders[100];
    int supplierCount, orderCount, nextOrder;
public:
    SupplierManager() { supplierCount = 0; orderCount = 0; nextOrder = 881; }

    bool addSupplier(int id, string name, string phone) {
        if (supplierCount >= 50 || id <= 0 || name == "") return false;
        for (int i = 0; i < supplierCount; i++)
            if (suppliers[i].getID() == id) return false;
        suppliers[supplierCount].setSupplier(id, name, phone);
        supplierCount++;
        return true;
    }

    void showSuppliers() {
        if (supplierCount == 0) cout << "No suppliers registered." << endl;
        for (int i = 0; i < supplierCount; i++) suppliers[i].display();
    }

    bool createOrder(int supplierID, string sku, int qty) {
        if (orderCount >= 100 || qty <= 0) return false;
        bool found = false;
        for (int i = 0; i < supplierCount; i++)
            if (suppliers[i].getID() == supplierID) found = true;
        if (!found) return false;
        orders[orderCount].create(nextOrder++, supplierID, sku, qty);
        orderCount++;
        return true;
    }

    void showOrders() {
        if (orderCount == 0) cout << "No purchase orders." << endl;
        for (int i = 0; i < orderCount; i++) orders[i].display();
    }

    void autoReorder(Inventory &inventory, int supplierID, string sku, int orderQty) {
        Product *p = inventory.getProduct(sku);
        if (p == 0) { cout << "Product not found." << endl; return; }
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
};

class CashPayment : public Payment {
private:
    double cashReceived;
public:
    CashPayment(double cash) { cashReceived = cash; }
    bool pay(double amount) {
        if (!isfinite(cashReceived) || !isfinite(amount) ||
            cashReceived < amount || amount < 0) return false;
        cout << "Change returned: " << cashReceived - amount << endl;
        return true;
    }
    string paymentName() { return "Cash"; }
};

class CardPayment : public Payment {
private:
    string cardNumber;
public:
    CardPayment(string card) { cardNumber = card; }
    bool pay(double amount) {
        if (cardNumber == "" || !isfinite(amount) || amount <= 0) return false;
        cout << "Card payment approved (simulation)." << endl;
        return true;
    }
    string paymentName() { return "Credit/Debit Card"; }
};

class WalletPayment : public Payment {
private:
    double balance;
public:
    WalletPayment(double b) { balance = b; }
    bool pay(double amount) {
        if (!isfinite(balance) || !isfinite(amount) || amount <= 0 || amount > balance) return false;
        balance -= amount;
        cout << "Remaining wallet balance: " << balance << endl;
        return true;
    }
    string paymentName() { return "Digital Wallet"; }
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
        if (!isfinite(revenue) || !isfinite(cost) ||
            revenue < 0 || cost < 0 || units <= 0) return;
        totalRevenue += revenue;
        totalCost += cost;
        totalUnits += units;
        transactions++;
    }

    double getProfit() { return totalRevenue - totalCost; }

    void showReport() {
        cout << "\n========== DAILY SALES REPORT ==========" << endl;
        cout << "Total transactions: " << transactions << endl;
        cout << "Units sold: " << totalUnits << endl;
        cout << "Total revenue: " << totalRevenue << endl;
        cout << "Total cost: " << totalCost << endl;
        cout << "Gross profit: " << getProfit() << endl;
        if (totalRevenue > 0)
            cout << "Profit margin: " << (getProfit() / totalRevenue) * 100 << "%" << endl;
        else cout << "Profit margin: 0%" << endl;
        cout << "========================================" << endl;
    }
};

int main() {
    Inventory inventory;
    SupplierManager supplierManager;
    SalesAnalytics analytics;
    int choice = 0;

    while (choice != 10) {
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
        cout << "10. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string sku, name, category;
            double price, cost;
            int qty, level;
            cout << "Enter SKU: "; cin >> sku;
            cout << "Enter product name (one word): "; cin >> name;
            cout << "Enter category: "; cin >> category;
            cout << "Enter selling price: "; cin >> price;
            cout << "Enter cost price: "; cin >> cost;
            cout << "Enter opening stock: "; cin >> qty;
            cout << "Enter reorder level: "; cin >> level;
            if (inventory.addProduct(sku, name, category, price, cost, qty, level))
                cout << "Product added successfully." << endl;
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
            if (inventory.receiveStock(sku, qty))
                cout << "Stock updated." << endl;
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
            if (p == 0 || qty <= 0 || qty > p->getStock()) {
                cout << "Product not found or insufficient stock." << endl;
                continue;
            }

            Billing bill;
            double originalAmount = p->getPrice() * qty;
            if (!bill.completeSale(inventory, sku, qty)) {
                cout << "Sale could not be completed. Stock was not changed." << endl;
                continue;
            }
            cout << "Subtotal: " << originalAmount << endl;
            cout << "Discount: 0 None, 1 Percentage, 2 Flat amount: ";
            cin >> discountChoice;

            switch (discountChoice) {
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
                break;
            }
            }

            if (paid) {
                analytics.recordSale(bill.getSubtotal(), p->getCostPrice() * qty, qty);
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
            cout << "Supplier name: "; cin >> name;
            cout << "Supplier phone: "; cin >> phone;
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
            cout << "Thank you for using the POS System." << endl;
            break; // Added missing break

        default:
            cout << "Invalid menu choice." << endl;
            break;
        }
    }
    return 0;
}
