//Warehouse Inventory and goods dispatch management system
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <algorithm>
using namespace std;

const int MAX_ITEMS = 100;

// Maximum number of warehouse locations and suppliers
const int MAX_LOCATIONS = 100;
const int MAX_SUPPLIERS = 100;

// Warehouse location details
struct Location
{
    string locationId;
    string zone;
    string rack;
    string bin;
    int capacity;
    int usedCapacity;
};

// Supplier details
struct Supplier
{
    int supplierId;
    string name;
    string contact;
};

// Global location and supplier records
int locationCount = 0;
Location locations[MAX_LOCATIONS];

int supplierCount = 0;
Supplier suppliers[MAX_SUPPLIERS];

const int MAX_RECEIPTS = 100;

struct GoodsReceipt
{
    string receiptId;
    int supplierId;
    int itemId;
    int receivedQuantity;
    int acceptedQuantity;
    int rejectedQuantity;
    int putAwayQuantity;
};

int receiptCount = 0;
GoodsReceipt receipts[MAX_RECEIPTS];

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
int readNumber(const string& message, int minimum);
string readText(const string& message);
void saveDayOneData();
void addGoodsReceipt();
void displayGoodsReceipts();
void saveDayTwoData();
void adjustStock();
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
    if (itemCount >= MAX_ITEMS)
    {
        cout << "Warehouse is full!\n";
        return;
    }

    int id = readNumber("Enter Item ID: ", 1);

    if (searchItem(id) != -1)
    {
        cout << "Item ID already exists!\n";
        return;
    }

    string description = readText("Enter Description: ");
    string unit = readText("Enter Unit: ");
    string batch = readText("Enter Batch: ");

    int reorder = readNumber("Enter Reorder Level: ", 0);

    string storage = readText("Enter Storage Location: ");

    items[itemCount] = Item(id, description, unit,
                            batch, reorder, storage);

    stock[itemCount] = 0;
    itemCount++;

    cout << "Item added successfully!\n";

    saveDayOneData();
}

// Displays all registered items.
void displayItems()
{
    if (itemCount == 0)
    {
        cout << "No items registered yet.\n";
        return;
    }

    cout << "\n========== ITEM DETAILS ==========\n";

    for (int i = 0; i < itemCount; i++)
    {
        items[i].display();
        cout << "Available stock: " << stock[i] << "\n";
        cout << "----------------------------------\n";
    }
}
// Updates existing item details.
void updateItem()
{
    int id = readNumber("Enter item ID to update: ", 1);
    int index = searchItem(id);

    if (index == -1)
    {
        cout << "Item not found.\n";
        return;
    }

    string description = readText("Enter new description: ");
    int reorder = readNumber("Enter new reorder level: ", 0);

    items[index].setDescription(description);
    items[index].setReorderLevel(reorder);

    cout << "Item updated successfully!\n";
    saveDayOneData();

}
// Adds a new warehouse location.
void addLocation()
{
    if (locationCount == MAX_LOCATIONS)
    {
        cout << "Location storage is full!\n";
        return;
    }

    string id = readText("Enter location ID: ");

    for (int i = 0; i < locationCount; i++)
    {
        if (locations[i].locationId == id)
        {
            cout << "Location ID already exists!\n";
            return;
        }
    }

    locations[locationCount].locationId = id;
    locations[locationCount].zone = readText("Enter zone: ");
    locations[locationCount].rack = readText("Enter rack: ");
    locations[locationCount].bin = readText("Enter bin: ");

    locations[locationCount].capacity =
        readNumber("Enter bin capacity: ", 1);

    locations[locationCount].usedCapacity = 0;

    locationCount++;
    saveDayOneData();
    cout << "Storage location added successfully!\n";
}

// Displays all storage locations.
void displayLocations()
{
    if (locationCount == 0)
    {
        cout << "No storage locations registered.\n";
        return;
    }

    cout << "\nLOCATION ID\tZONE\tRACK\tBIN\tCAPACITY\tUSED\tAVAILABLE\n";

    for (int i = 0; i < locationCount; i++)
    {
        cout << locations[i].locationId << "\t\t"
             << locations[i].zone << "\t"
             << locations[i].rack << "\t"
             << locations[i].bin << "\t"
             << locations[i].capacity << "\t"
             << locations[i].usedCapacity << "\t"
             << locations[i].capacity - locations[i].usedCapacity
             << "\n";
    }
}

// Registers a new supplier.
void addSupplier()
{
    if (supplierCount == MAX_SUPPLIERS)
    {
        cout << "Supplier storage is full!\n";
        return;
    }

    int id = readNumber("Enter supplier ID: ", 1);

    for (int i = 0; i < supplierCount; i++)
    {
        if (suppliers[i].supplierId == id)
        {
            cout << "Supplier ID already exists!\n";
            return;
        }
    }

    suppliers[supplierCount].supplierId = id;

    suppliers[supplierCount].name =
        readText("Enter supplier name: ");

    suppliers[supplierCount].contact =
        readText("Enter supplier contact: ");

    supplierCount++;
    saveDayOneData();
    cout << "Supplier registered successfully!\n";
}

// Displays registered suppliers.
void displaySuppliers()
{
    if (supplierCount == 0)
    {
        cout << "No suppliers registered yet.\n";
        return;
    }

    cout << "\nSUPPLIER ID\tNAME\t\tCONTACT\n";

    for (int i = 0; i < supplierCount; i++)
    {
        cout << suppliers[i].supplierId << "\t\t"
             << suppliers[i].name << "\t\t"
             << suppliers[i].contact << "\n";
    }
}
// Sorts items by Item ID using bubble sort.
void sortItems()
{
    if (itemCount == 0)
    {
        cout << "No items available for sorting.\n";
        return;
    }

    for (int i = 0; i < itemCount - 1; i++)
    {
        for (int j = 0; j < itemCount - i - 1; j++)
        {
            if (items[j].getId() > items[j + 1].getId())
            {
                swap(items[j], items[j + 1]);
                swap(stock[j], stock[j + 1]);
            }
        }
    }

    cout << "Items sorted by Item ID successfully!\n";
    displayItems();
}

int readNumber(const string& message, int minimum)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail())
        {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (value < minimum)
        {
            cout << "Value must be at least "
                 << minimum << ".\n";
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

string readText(const string& message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (value.empty())
        {
            cout << "Input cannot be empty! Try again.\n";
        }
        else
        {
            return value;
        }
    }
}

// Saves Day 1 master records in text files.
void saveDayOneData()
{
    ofstream itemFile("items_day1.txt");
    ofstream locationFile("locations_day1.txt");
    ofstream supplierFile("suppliers_day1.txt");

    if (!itemFile || !locationFile || !supplierFile)
    {
        cout << "Unable to open files for saving.\n";
        return;
    }

    itemFile << itemCount << "\n";

    for (int i = 0; i < itemCount; i++)
    {
        itemFile << items[i].getId() << "|"
                 << items[i].getDescription() << "|"
                 << items[i].getUnit() << "|"
                 << items[i].getBatch() << "|"
                 << items[i].getReorderLevel() << "|"
                 << items[i].getStorage() << "|"
                 << stock[i] << "\n";
    }

    locationFile << locationCount << "\n";

    for (int i = 0; i < locationCount; i++)
    {
        locationFile << locations[i].locationId << "|"
                     << locations[i].zone << "|"
                     << locations[i].rack << "|"
                     << locations[i].bin << "|"
                     << locations[i].capacity << "|"
                     << locations[i].usedCapacity << "\n";
    }

    supplierFile << supplierCount << "\n";

    for (int i = 0; i < supplierCount; i++)
    {
        supplierFile << suppliers[i].supplierId << "|"
                     << suppliers[i].name << "|"
                     << suppliers[i].contact << "\n";
    }

    cout << "Day 1 records saved successfully!\n";
}

void addGoodsReceipt()
{
    if (receiptCount >= MAX_RECEIPTS)
    {
        cout << "Receipt storage is full!\n";
        return;
    }

    string receiptId = readText("Enter Receipt ID: ");

    for (int i = 0; i < receiptCount; i++)
    {
        if (receipts[i].receiptId == receiptId)
        {
            cout << "Receipt ID already exists!\n";
            return;
        }
    }

    int supplierId = readNumber("Enter Supplier ID: ", 1);
    bool supplierFound = false;

    for (int i = 0; i < supplierCount; i++)
    {
        if (suppliers[i].supplierId == supplierId)
        {
            supplierFound = true;
            break;
        }
    }

    if (!supplierFound)
    {
        cout << "Supplier not found! Register supplier first.\n";
        return;
    }

    int itemId = readNumber("Enter Item ID: ", 1);
    int itemIndex = searchItem(itemId);

    if (itemIndex == -1)
    {
        cout << "Item not found! Register item first.\n";
        return;
    }

    int received = readNumber("Enter received quantity: ", 1);
    int accepted = readNumber("Enter accepted quantity: ", 0);

    if (accepted > received)
    {
        cout << "Accepted quantity cannot exceed received quantity.\n";
        return;
    }

    int rejected = readNumber("Enter rejected quantity: ", 0);

    if (accepted + rejected != received)
    {
        cout << "Accepted + rejected must equal received quantity.\n";
        return;
    }

    receipts[receiptCount].receiptId = receiptId;
    receipts[receiptCount].supplierId = supplierId;
    receipts[receiptCount].itemId = itemId;
    receipts[receiptCount].receivedQuantity = received;
    receipts[receiptCount].acceptedQuantity = accepted;
    receipts[receiptCount].rejectedQuantity = rejected;
    receipts[receiptCount].putAwayQuantity = 0;

    receiptCount++;

    cout << "\nGoods receipt recorded successfully!\n";
    cout << "Accepted quantity pending put-away: "<< accepted << "\n";
    cout << "Rejected quantity: " << rejected << "\n";

    saveDayOneData();
    saveDayTwoData();
}


void putAwayGoods()
{
    if (receiptCount == 0 || locationCount == 0)
    {
        cout << "Please add a goods receipt and storage location first.\n";
        return;
    }

    string receiptId = readText("Enter Receipt ID: ");
    int receiptIndex = -1;

    for (int i = 0; i < receiptCount; i++)
    {
        if (receipts[i].receiptId == receiptId)
        {
            receiptIndex = i;
            break;
        }
    }

    if (receiptIndex == -1)
    {
        cout << "Goods receipt not found!\n";
        return;
    }

    int pending = receipts[receiptIndex].acceptedQuantity -
                  receipts[receiptIndex].putAwayQuantity;

    if (pending == 0)
    {
        cout << "All accepted goods have already been put away.\n";
        return;
    }

    cout << "Pending quantity: " << pending << "\n";

    string locationId = readText("Enter Location ID: ");
    int locationIndex = -1;

    for (int i = 0; i < locationCount; i++)
    {
        if (locations[i].locationId == locationId)
        {
            locationIndex = i;
            break;
        }
    }

    if (locationIndex == -1)
    {
        cout << "Storage location not found!\n";
        return;
    }

    int quantity = readNumber("Enter quantity to put away: ", 1);

    if (quantity > pending)
    {
        cout << "Quantity exceeds pending accepted goods!\n";
        return;
    }

    int availableCapacity = locations[locationIndex].capacity -
                            locations[locationIndex].usedCapacity;

    if (quantity > availableCapacity)
    {
        cout << "Insufficient storage capacity!\n";
        cout << "Available capacity: " << availableCapacity << "\n";
        return;
    }

    int itemIndex = searchItem(receipts[receiptIndex].itemId);

    if (itemIndex == -1)
    {
        cout << "Item record not found!\n";
        return;
    }

    locations[locationIndex].usedCapacity += quantity;
    receipts[receiptIndex].putAwayQuantity += quantity;
    stock[itemIndex] += quantity;

    cout << "\nGoods put away successfully!\n";
    cout << "Quantity stored: " << quantity << "\n";
    cout << "Location: " << locationId << "\n";
    cout << "Available stock updated: " << stock[itemIndex] << "\n";

    saveDayOneData();
    saveDayTwoData();
}

void displayGoodsReceipts()
{
    if (receiptCount == 0)
    {
        cout << "No goods receipts recorded yet.\n";
        return;
    }

    cout << "\n========== GOODS RECEIPT DETAILS ==========\n";

    for (int i = 0; i < receiptCount; i++)
    {
        cout << "\nReceipt ID: "
             << receipts[i].receiptId << "\n";

        cout << "Supplier ID: "
             << receipts[i].supplierId << "\n";

        cout << "Item ID: "
             << receipts[i].itemId << "\n";

        cout << "Received: "
             << receipts[i].receivedQuantity << "\n";

        cout << "Accepted: "
             << receipts[i].acceptedQuantity << "\n";

        cout << "Rejected: "
             << receipts[i].rejectedQuantity << "\n";

        cout << "Put Away: "
             << receipts[i].putAwayQuantity << "\n";

        cout << "Pending Put Away: "
             << receipts[i].acceptedQuantity -
             receipts[i].putAwayQuantity << "\n";
             
        cout << "------------------------------------------\n";
    }
}

void saveDayTwoData()
{
    ofstream receiptFile("goods_receipts_day2.txt");

    if (!receiptFile)
    {
        cout << "Unable to save goods receipt records.\n";
        return;
    }

    receiptFile << receiptCount << "\n";

    for (int i = 0; i < receiptCount; i++)
    {
        receiptFile << receipts[i].receiptId << "|"
                    << receipts[i].supplierId << "|"
                    << receipts[i].itemId << "|"
                    << receipts[i].receivedQuantity << "|"
                    << receipts[i].acceptedQuantity << "|"
                    << receipts[i].rejectedQuantity << "|"
                    << receipts[i].putAwayQuantity << "\n";
    }

    cout << "Goods receipt records saved successfully!\n";
}

void putAwayGoods();


void adjustStock()
{
    int id = readNumber("Enter item ID: ", 1);
    int index = searchItem(id);

    if (index == -1)
    {
        cout << "Item not found!\n";
        return;
    }

    cout << "Current stock: " << stock[index] << "\n";

    cout << "1. Increase stock\n";
    cout << "2. Decrease stock\n";

    int choice = readNumber("Enter your choice: ", 1);

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid adjustment choice!\n";
        return;
    }

    int quantity = readNumber("Enter quantity: ", 1);
    string reason = readText("Enter adjustment reason: ");

    if (choice == 1)
    {
        stock[index] += quantity;
        cout << "Stock increased successfully!\n";
    }
    else
    {
        if (quantity > stock[index])
        {
            cout << "Insufficient stock for adjustment!\n";
            return;
        }

        stock[index] -= quantity;
        cout << "Stock decreased successfully!\n";
    }

    ofstream file("stock_adjustments.txt", ios::app);

    if (!file)
    {
        cout << "Unable to save adjustment record!\n";
        return;
    }

    file << id << "|"
         << choice << "|"
         << quantity << "|"
         << reason << "\n";

    saveDayOneData();

    cout << "Adjustment reason: " << reason << "\n";
    cout << "Updated stock: " << stock[index] << "\n";
}


// Displays the main menu.
void showMenu()
{
    cout << "\n===== WAREHOUSE INVENTORY MANAGEMENT =====\n";
    cout << "1. Add new item\n";
    cout << "2. Search item\n";
    cout << "3. Display all items\n";
    cout << "4. Update item\n";
    cout << "5. Add storage location\n";
    cout << "6. Display storage locations\n";
    cout << "7. Register supplier\n";
    cout << "8. Display suppliers\n";
    cout << "9. Save records\n";
    cout << "10. Sort items by ID\n";
    cout << "11. Add Goods Receipt\n";
    cout << "12. Display Goods Receipts\n";
    cout << "13. Put Away Goods\n";
    cout << "14. Adjust Stock\n";
    cout << "0. Save and exit\n";
    cout << "==========================================\n";
}



// Main function.
int main()
{
    int choice;

    do
    {
        showMenu();

        choice = readNumber("Enter your choice: ", 0);

        switch (choice)
        {
            case 1:
                addItem();
                break;

            case 2:
            {
                int id = readNumber("Enter item ID: ", 1);
                int index = searchItem(id);

                if (index == -1)
                    cout << "Item not found.\n";
                else
                {
                    items[index].display();
                    cout << "Available stock: "
                         << stock[index] << "\n";
                }
                break;
            }

            case 3:
                displayItems();
                break;

            case 4:
                updateItem();
                break;

            case 5:
                addLocation();
                break;

            case 6:
                displayLocations();
                break;

            case 7:
                addSupplier();
                break;

            case 8:
                displaySuppliers();
                break;

            case 9:
                saveDayOneData();
                saveDayTwoData();
                break;
            
            case 10:
                sortItems();
                break;
            case 11:
                addGoodsReceipt();
                break;

            case 12:
                displayGoodsReceipts();
                break;  
              
            case 13:
                putAwayGoods();
                break;
            
            case 14:
                adjustStock();
                break;

            case 0:
                saveDayOneData();
                saveDayTwoData();
                cout << "Program closed. Thank you!\n";
                break;

            default:
                cout << "Invalid menu option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}

