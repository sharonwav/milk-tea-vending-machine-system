#include <iostream>
using namespace std;

struct Menu {
    int no;
    string item;
    int price;
    int stock;
};

struct Order {
    int menu_number;
    string item_name;
    int qty;
    int item_total_price;
};

double sum(double x, double y) {
    return x + y;
};

double subtract(double x, double y) { //
    return x - y;
};

double multiply(double x, double y) {
    return x * y;
};

double tax(double x) {
    double tax_rate = 0.11;
    return x * tax_rate;
};

void showMenu(Menu menu[]) {
    int i;
    cout << "=== MENU ===" << endl;
    for(i=0; i<3; i++){
        cout << menu[i].no << ". " << menu[i].item << ": " << menu[i].price << endl; 
    };
};

void showReceipt(Order order[], double tax_total, double subtotal, double total) {
    int i;
    string order_number_default = "ORDER NUMBER 20260112-00";

    cout << "=== RECEIPT ===" << endl;

    cout << order_number_default << endl; 

    cout << "Subtotal (including tax 11%)" << endl;
    cout << "Tax: " << tax_total << endl;

    cout << "Subtotal: " << subtotal << endl;
    cout << "Total: Rp " << total << endl;
};


int main() {
    Menu menu[3];
    Order order[2];
    double tax_total = 0;
    double subtotal = 0;
    double total = 0;
    int i;

    // Input Menu
    for(i=0; i<3; i++){
        menu[i].no = i + 1;

        cout << "Input Item Name: " << endl;
        getline(cin >> ws, menu[i].item);

        cout << "Input Price: " << endl;
        cin >> menu[i].price;

        cout << "Input Stock: " << endl;
        cin >> menu[i].stock;
    };

    showMenu(menu); 

    cout << "=== MILK TEA VENDING MACHINE ===" << endl;

    for(i=0; i<2; i++){
        cout << "Choose Menu Number: " << endl;
        cin >> order[i].menu_number;

        while(menu[order[i].menu_number - 1].stock == 0){
            cout << "Stock not available" << endl;
            cout << "Choose Menu Number: " << endl;
            cin >> order[i].menu_number;
        };

        order[i].qty = 1;

        cout << "Qty: " << endl;
        cin >> order[i].qty;

        // cout << "Stock: " << menu[order[i].menu_number - 1].stock << endl; debug 

        while(order[i].qty > menu[order[i].menu_number - 1].stock){
            cout << "Stock is limited. Try again." << endl;
            cout << "Qty: " << endl;
            cin >> order[i].qty;
        };

        menu[order[i].menu_number - 1].stock = subtract(menu[order[i].menu_number - 1].stock, order[i].qty);
       
        order[i].item_total_price = multiply(menu[order[i].menu_number - 1].price, order[i].qty);
        cout << menu[order[i].menu_number - 1].item << " Qty " << order[i].qty << "x, " << order[i].item_total_price << endl;
    };

    for(i=0; i<2; i++){
        subtotal += order[i].item_total_price;
    };

    tax_total = tax(subtotal);
    subtotal = sum(subtotal, tax_total);
    total = sum(total, subtotal);

    showReceipt(order, tax_total, subtotal, total);
    return 0;
}