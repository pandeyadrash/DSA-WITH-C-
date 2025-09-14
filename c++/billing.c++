#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class product {
    int pno;
    string name;
    float price, qty, dis;

public:
    void create_product() {
        cout << "\nPlease Enter The Product No. of The Product: ";
        cin >> pno;
        cin.ignore(); // To handle newline characters
        cout << "\nPlease Enter The Name of The Product: ";
        getline(cin, name);
        cout << "\nPlease Enter The Price of The Product: ";
        cin >> price;
        cout << "\nPlease Enter The Discount (%): ";
        cin >> dis;
    }

    void show_product() const {
        cout << "\nProduct No.: " << pno;
        cout << "\nName: " << name;
        cout << "\nPrice: " << fixed << setprecision(2) << price;
        cout << "\nDiscount: " << dis << "%";
    }

    int retpno() const { return pno; }
    float retprice() const { return price; }
    string retname() const { return name; }
    float retdis() const { return dis; }
};

// Global declarations
fstream fp;
product pr;

void write_product() {
    fp.open("Shop.dat", ios::out | ios::app);
    pr.create_product();
    fp.write(reinterpret_cast<char*>(&pr), sizeof(product));
    fp.close();
    cout << "\n\nProduct has been created.";
}

void display_all() {
    fp.open("Shop.dat", ios::in);
    if (!fp) {
        cout << "ERROR!!! FILE COULD NOT BE OPENED\n";
        return;
    }
    cout << "\n\nDISPLAYING ALL RECORDS:\n\n";
    while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product))) {
        pr.show_product();
        cout << "\n============================\n";
    }
    fp.close();
}

void display_sp(int n) {
    int flag = 0;
    fp.open("Shop.dat", ios::in);
    while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product))) {
        if (pr.retpno() == n) {
            pr.show_product();
            flag = 1;
        }
    }
    fp.close();
    if (flag == 0) {
        cout << "\n\nRecord not found.";
    }
}

void modify_product() {
    int no, found = 0;
    cout << "\nPlease Enter The Product No. of The Product to Modify: ";
    cin >> no;
    fp.open("Shop.dat", ios::in | ios::out);
    while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product)) && found == 0) {
        if (pr.retpno() == no) {
            cout << "\nCurrent Product Details:";
            pr.show_product();
            cout << "\n\nPlease Enter New Details:\n";
            pr.create_product();
            int pos = -static_cast<int>(sizeof(product));
            fp.seekp(pos, ios::cur);
            fp.write(reinterpret_cast<char*>(&pr), sizeof(product));
            cout << "\n\nRecord Updated.";
            found = 1;
        }
    }
    fp.close();
    if (found == 0) {
        cout << "\n\nRecord Not Found.";
    }
}

void delete_product() {
    int no;
    cout << "\nPlease Enter The Product No. to Delete: ";
    cin >> no;
    fstream temp;
    fp.open("Shop.dat", ios::in);
    temp.open("Temp.dat", ios::out);
    while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product))) {
        if (pr.retpno() != no) {
            temp.write(reinterpret_cast<char*>(&pr), sizeof(product));
        }
    }
    fp.close();
    temp.close();
    remove("Shop.dat");
    rename("Temp.dat", "Shop.dat");
    cout << "\n\nRecord Deleted.";
}

void menu() {
    fp.open("Shop.dat", ios::in);
    if (!fp) {
        cout << "ERROR!!! FILE COULD NOT BE OPENED\n";
        return;
    }
    cout << "\n\nProduct MENU\n\n";
    cout << "========================================\n";
    cout << "P.NO.\tNAME\t\tPRICE\n";
    cout << "========================================\n";
    while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product))) {
        cout << pr.retpno() << "\t" << pr.retname() << "\t\t" << pr.retprice() << endl;
    }
    fp.close();
}

void place_order() {
    int order_arr[50], quan[50], c = 0;
    float amt, damt, total = 0;
    char ch = 'Y';
    menu();
    cout << "\n\nPLACE YOUR ORDER\n";
    do {
        cout << "\nEnter The Product No.: ";
        cin >> order_arr[c];
        cout << "Quantity: ";
        cin >> quan[c];
        c++;
        cout << "\nDo You Want to Order Another Product? (Y/N): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << "\n\nThank You for Placing the Order\n";
    cout << "\nINVOICE\n";
    cout << "P.NO.\tNAME\tQUANTITY\tPRICE\tAMOUNT\tFINAL AMOUNT\n";
    for (int x = 0; x < c; x++) {
        fp.open("Shop.dat", ios::in);
        while (fp.read(reinterpret_cast<char*>(&pr), sizeof(product))) {
            if (pr.retpno() == order_arr[x]) {
                amt = pr.retprice() * quan[x];
                damt = amt - (amt * pr.retdis() / 100);
                cout << pr.retpno() << "\t" << pr.retname() << "\t" << quan[x] << "\t\t"
                     << pr.retprice() << "\t" << amt << "\t" << damt << endl;
                total += damt;
            }
        }
        fp.close();
    }
    cout << "\nTOTAL: " << total;
}

void intro() {
    cout << "\nSUPER MARKET BILLING PROJECT\n";
    cout << "MADE BY : Your Name\n";
}

void admin_menu() {
    char ch2;
    do {
        cout << "\n\nADMIN MENU";
        cout << "\n1. CREATE PRODUCT";
        cout << "\n2. DISPLAY ALL PRODUCTS";
        cout << "\n3. QUERY";
        cout << "\n4. MODIFY PRODUCT";
        cout << "\n5. DELETE PRODUCT";
        cout << "\n6. VIEW MENU";
        cout << "\n7. BACK TO MAIN MENU";
        cout << "\n\nEnter Choice: ";
        cin >> ch2;
        switch (ch2) {
        case '1': write_product(); break;
        case '2': display_all(); break;
        case '3': {
            int num;
            cout << "Enter Product No.: ";
            cin >> num;
            display_sp(num);
            break;
        }
        case '4': modify_product(); break;
        case '5': delete_product(); break;
        case '6': menu(); break;
        case '7': return;
        default: cout << "\nInvalid Choice!";
        }
    } while (true);
}

int main() {
    char ch;
    intro();
    do {
        cout << "\n\nMAIN MENU";
        cout << "\n1. CUSTOMER";
        cout << "\n2. ADMINISTRATOR";
        cout << "\n3. EXIT";
        cout << "\nEnter Choice: ";
        cin >> ch;
        switch (ch) {
        case '1': place_order(); break;
        case '2': admin_menu(); break;
        case '3': exit(0);
        default: cout << "\nInvalid Choice!";
        }
    } while (ch != '3');
    return 0;
}
