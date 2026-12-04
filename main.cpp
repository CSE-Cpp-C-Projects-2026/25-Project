//Warehouse Inventory and goods dispatch management system
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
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

// Additional records used in Day 1.

const int MAX_LOCATIONS = 100;
const int MAX_SUPPLIERS = 100;

struct Location
{
    string locationId;
    string zone;
    string rack;
    string bin;
    int capacity;
};

struct Supplier
{
    int supplierId;
    string name;
    string contact;
};

Location locations[MAX_LOCATIONS];
Supplier suppliers[MAX_SUPPLIERS];

int locationCount = 0;
int supplierCount = 0;

// Safely reads an integer from the user.
int readNumber(const string& message, int minimum)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value && value >= minimum)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a mandatory text field.
string readText(const string& message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (value.find_first_not_of(" \t") != string::npos)
            return value;

        cout << "This field cannot be empty.\n";
    }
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

    locationCount++;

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

    cout << "\nLOCATION ID\tZONE\tRACK\tBIN\tCAPACITY\n";

    for (int i = 0; i < locationCount; i++)
    {
        cout << locations[i].locationId << "\t\t"
             << locations[i].zone << "\t"
             << locations[i].rack << "\t"
             << locations[i].bin << "\t"
             << locations[i].capacity << "\n";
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
                     << locations[i].capacity << "\n";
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
                break;

            case 0:
                saveDayOneData();
                cout << "Program closed. Thank you!\n";
                break;

            default:
                cout << "Invalid menu option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}

