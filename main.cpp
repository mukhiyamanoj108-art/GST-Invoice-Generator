#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <limits>
#include <ctime>

using namespace std;

const string INVOICE_FILE = "invoices.txt";

class Item {
protected:
    string name;
    int quantity;
    double unitPrice;

public:
    Item(const string& n, int q, double price)
        : name(n), quantity(q), unitPrice(price) {}

    virtual ~Item() {}

    double taxableValue() const {
        return quantity * unitPrice;
    }

    virtual double taxRate() const = 0;

    virtual double tax() const {
        return taxableValue() * taxRate() / 100.0;
    }

    virtual string itemType() const = 0;

    virtual void display(ostream& out) const {
        out << left << setw(22) << name
            << setw(12) << itemType()
            << right << setw(8) << quantity
            << setw(12) << fixed << setprecision(2) << unitPrice
            << setw(14) << taxableValue()
            << setw(9) << taxRate() << "%"
            << setw(12) << tax() << '\n';
    }
};

class GoodsItem : public Item {
    double rate;

public:
    GoodsItem(const string& n, int q, double price, double gstRate)
        : Item(n, q, price), rate(gstRate) {}

    double taxRate() const override { return rate; }
    double tax() const override { return Item::tax(); }
    string itemType() const override { return "Goods"; }
};

class ServiceItem : public Item {
    double rate;

public:
    ServiceItem(const string& n, int q, double price, double gstRate)
        : Item(n, q, price), rate(gstRate) {}

    double taxRate() const override { return rate; }
    double tax() const override { return Item::tax(); }
    string itemType() const override { return "Service"; }
};

class ExemptItem : public Item {
public:
    ExemptItem(const string& n, int q, double price)
        : Item(n, q, price) {}

    double taxRate() const override { return 0.0; }
    double tax() const override { return 0.0; }
    string itemType() const override { return "Exempt"; }
};

class Invoice {
    string customerName;
    string invoiceNumber;
    int itemCount;
    Item** items;

    static int nextInvoiceNumber;

    static string makeInvoiceNumber() {
        time_t now = time(nullptr);
        tm* local = localtime(&now);
        char datePart[20];
        strftime(datePart, sizeof(datePart), "%Y%m%d-%H%M%S", local);
        return string("GST-") + datePart + "-" + to_string(++nextInvoiceNumber);
    }

public:
    Invoice(const string& customer, int count)
        : customerName(customer), invoiceNumber(makeInvoiceNumber()),
          itemCount(count), items(new Item*[count]) {
        for (int i = 0; i < itemCount; ++i) items[i] = nullptr;
    }

    ~Invoice() {
        for (int i = 0; i < itemCount; ++i) delete items[i];
        delete[] items;
    }

    Invoice(const Invoice&) = delete;
    Invoice& operator=(const Invoice&) = delete;

    void setItem(int index, Item* item) {
        if (index >= 0 && index < itemCount) items[index] = item;
    }

    double taxableTotal() const {
        double total = 0;
        for (int i = 0; i < itemCount; ++i)
            if (items[i]) total += items[i]->taxableValue();
        return total;
    }

    double taxTotal() const {
        double total = 0;
        for (int i = 0; i < itemCount; ++i)
            if (items[i]) total += items[i]->tax();
        return total;
    }

    double grandTotal() const {
        return taxableTotal() + taxTotal();
    }

    void print(ostream& out) const {
        out << "\n================ GST INVOICE ================\n";
        out << "Invoice No. : " << invoiceNumber << '\n';
        out << "Customer    : " << customerName << '\n';
        out << "----------------------------------------------\n";
        out << left << setw(22) << "Item"
            << setw(12) << "Category"
            << right << setw(8) << "Qty"
            << setw(12) << "Unit Price"
            << setw(14) << "Taxable"
            << setw(9) << "GST"
            << setw(12) << "Tax" << '\n';
        out << string(89, '-') << '\n';

        for (int i = 0; i < itemCount; ++i)
            if (items[i]) items[i]->display(out);

        out << string(89, '-') << '\n';
        out << fixed << setprecision(2);
        out << "Taxable value : Rs. " << taxableTotal() << '\n';
        out << "Total GST     : Rs. " << taxTotal() << '\n';
        out << "Grand total   : Rs. " << grandTotal() << '\n';
        out << "==============================================\n";
    }

    void saveToFile() const {
        ofstream file(INVOICE_FILE, ios::app);
        if (!file) {
            throw runtime_error("Could not open invoices.txt for writing.");
        }
        print(file);
        file << "\n";
    }
};

int Invoice::nextInvoiceNumber = 0;

int readInt(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a number from "
             << minValue << " to " << maxValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt, double minValue, double maxValue) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a value from "
             << minValue << " to " << maxValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void createInvoice() {
    string customer;
    cout << "\nEnter customer name: ";
    getline(cin, customer);
    if (customer.empty()) {
        cout << "Customer name cannot be empty.\n";
        return;
    }

    int count = readInt("Number of line items (1-50): ", 1, 50);

    try {
        Invoice invoice(customer, count);

        for (int i = 0; i < count; ++i) {
            cout << "\nItem " << i + 1 << '\n';
            string name;
            cout << "Enter item/service name: ";
            getline(cin, name);
            if (name.empty()) name = "Unnamed item";

            int type = readInt(
                "Category (1-Goods, 2-Service, 3-GST Exempt): ", 1, 3);
            int quantity = readInt("Quantity: ", 1, 100000);
            double price = readDouble("Unit price (Rs.): ", 0.0, 100000000.0);

            if (type == 1) {
                double rate = readDouble("GST rate (%): ", 0.0, 100.0);
                invoice.setItem(i, new GoodsItem(name, quantity, price, rate));
            } else if (type == 2) {
                double rate = readDouble("GST rate (%): ", 0.0, 100.0);
                invoice.setItem(i, new ServiceItem(name, quantity, price, rate));
            } else {
                invoice.setItem(i, new ExemptItem(name, quantity, price));
            }
        }

        invoice.print(cout);
        int save = readInt("Save this invoice? (1-Yes, 2-No): ", 1, 2);
        if (save == 1) {
            invoice.saveToFile();
            cout << "Invoice saved to " << INVOICE_FILE << ".\n";
        } else {
            cout << "Invoice was not saved.\n";
        }
    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << '\n';
    }
}

void listInvoices() {
    ifstream file(INVOICE_FILE);
    if (!file) {
        cout << "\nNo saved invoices found yet.\n";
        return;
    }

    cout << "\n=========== SAVED INVOICES ===========\n";
    string line;
    bool hasContent = false;
    while (getline(file, line)) {
        cout << line << '\n';
        if (!line.empty()) hasContent = true;
    }
    if (!hasContent) cout << "No saved invoices found yet.\n";
    cout << "======================================\n";
}

int main() {
    while (true) {
        cout << "\n========== GST INVOICE GENERATOR ==========\n";
        cout << "1. Create a new invoice\n";
        cout << "2. View saved invoices\n";
        cout << "3. Exit\n";

        int choice = readInt("Enter your choice: ", 1, 3);
        if (choice == 1) {
            createInvoice();
        } else if (choice == 2) {
            listInvoices();
        } else {
            cout << "Thank you for using GST Invoice Generator.\n";
            break;
        }
    }
    return 0;
}
