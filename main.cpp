//Warehouse Inventory and goods dispatch management system
#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;
class Item {
private:
    int id;
    string description;
    string unit;
    string batch;
    int reorderLevel;
    string storage;

public:
    Item() {
        id = 0;
        reorderLevel = 0;
    }
    Item(int i, string d, string u, string b, int r, string s)
        : id(i), description(d), unit(u), batch(b), reorderLevel(r), storage(s) {
    }

    int getId() { return id; }

    void setDescription(string d) { description = d; }
    void setReorderLevel(int r) { reorderLevel = r; }

    void display() {
        cout << "ID: " << id << endl;
        cout << "Description: " << description << endl;
        cout << "Unit: " << unit << endl;
        cout << "Batch: " << batch << endl;
        cout << "Reorder level: " << reorderLevel << endl;
        cout << "Storage: " << storage << endl;
    }
};
