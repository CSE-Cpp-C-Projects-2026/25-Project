//Warehouse Inventory and goods dispatch management system
#include <iostream>
#include <string>
#include <fstream>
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
    string getDescription() { return description; }
    string getUnit() { return unit; }
    string getBatch() { return batch; }
    int getReorderLevel() { return reorderLevel; }
    string getStorage() { return storage; }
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

int itemCount = 0;
Item items[MAX_ITEMS];
int stock[MAX_ITEMS] = {0};

int searchItem(int id)
{
    for(int i = 0; i < itemCount; i++)
    {
        if(items[i].getId() == id)
            return i;
    }

    return -1;
}

void addItem()
{
    if(itemCount == MAX_ITEMS)
    {
        cout << "Warehouse is full!" << endl;
        return;
    }

    int id, reorder;
    string description, unit, batch, storage;

    cout << "Enter Item ID: ";
    cin >> id;

    if(searchItem(id) != -1)
    {
        cout << "Item ID already exists!" << endl;
        return;
    }

    cin.ignore();

    cout << "Enter Description: ";
    getline(cin, description);

    cout << "Enter Unit: ";
    getline(cin, unit);

    cout << "Enter Batch: ";
    getline(cin, batch);

    cout << "Enter Reorder Level: ";
    cin >> reorder;

    if(reorder < 0)
    {
        cout << "Invalid reorder level!" << endl;
        return;
    }

    cin.ignore();

    cout << "Enter Storage Location: ";
    getline(cin, storage);

    items[itemCount] = Item(id, description, unit,
                            batch, reorder, storage);

    stock[itemCount] = 0;
    itemCount++;

    cout << "Item added successfully!" << endl;
}

