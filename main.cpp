//Warehouse Inventory and goods dispatch management system
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <stdexcept>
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

const int MAX_ORDERS = 100;
const int MAX_ORDER_LINES = 5;

struct DispatchOrder
{
    string orderId;
    string destination;
    int itemIds[MAX_ORDER_LINES];
    int quantities[MAX_ORDER_LINES];
    int picked[MAX_ORDER_LINES];
    int lineCount;
    string status;
};

DispatchOrder orders[MAX_ORDERS];
int orderCount = 0;

int reservedStock[MAX_ITEMS] = {0};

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
    friend bool operator==(const Item& a, const Item& b);
    friend ostream& operator<<(ostream& out, const Item& item);
};

bool operator==(const Item& a, const Item& b)
{
    return a.id == b.id;
}

ostream& operator<<(ostream& out, const Item& item)
{
    out << "Item ID: " << item.id << "\n";
    out << "Description: " << item.description << "\n";
    out << "Unit: " << item.unit << "\n";
    out << "Batch: " << item.batch << "\n";
    out << "Reorder Level: " << item.reorderLevel << "\n";
    out << "Storage: " << item.storage << "\n";

    return out;
}

int itemCount = 0;
Item items[MAX_ITEMS];
int stock[MAX_ITEMS] = {0};
// Stores the quantity of each item in each location.
int stockAtLocation[MAX_ITEMS][MAX_LOCATIONS] = {};
int readNumber(const string& message, int minimum);
string readText(const string& message);
void saveDayOneData();
void addGoodsReceipt();
void displayGoodsReceipts();
void saveDayTwoData();
void adjustStock();
void createDispatchOrder();
void createPickingList();
void packOrder();
void dispatchOrder();
void cancelOrder();
void displayDispatchOrders();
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


// Displays a complete inventory status report.
void displayInventoryReport()
{
    if (itemCount == 0)
    {
        cout << "No inventory records available.\n";
        return;
    }

    cout << "\n========== INVENTORY STATUS REPORT ==========\n";

    for (int i = 0; i < itemCount; i++)
    {
        int availableStock = stock[i] - reservedStock[i];

        if (availableStock < 0)
            availableStock = 0;

        cout << "\nItem ID          : " << items[i].getId();
        cout << "\nDescription      : " << items[i].getDescription();
        cout << "\nTotal Stock      : " << stock[i];
        cout << "\nReserved Stock   : " << reservedStock[i];
        cout << "\nAvailable Stock  : " << availableStock;
        cout << "\nReorder Level    : " << items[i].getReorderLevel();

        if (availableStock <= items[i].getReorderLevel())
            cout << "\nStock Status     : LOW STOCK - REORDER REQUIRED";
        else
            cout << "\nStock Status     : NORMAL";

        cout << "\nLocation Details:\n";

        for (int j = 0; j < locationCount; j++)
        {
            if (stockAtLocation[i][j] > 0)
            {
                cout << "  "
                     << locations[j].locationId
                     << " : "
                     << stockAtLocation[i][j]
                     << " units\n";
            }
        }

        cout << "---------------------------------------------\n";
    }

    cout << "\n========== END OF INVENTORY REPORT ==========\n";
}


// Transfers stock from one warehouse location to another.
void transferStock()
{
    if (itemCount == 0 || locationCount < 2)
    {
        cout << "Add items and at least two locations first.\n";
        return;
    }

    int itemId = readNumber("Enter Item ID: ", 1);
    int itemIndex = searchItem(itemId);

    if (itemIndex == -1)
    {
        cout << "Item not found!\n";
        return;
    }

    cout << "\nAvailable Locations:\n";
    for (int i = 0; i < locationCount; i++)
    {
        cout << locations[i].locationId
             << " - Available capacity: "
             << locations[i].capacity -
                locations[i].usedCapacity << "\n";
    }

    string sourceId = readText("Enter source Location ID: ");
    string destinationId =
        readText("Enter destination Location ID: ");

    int sourceIndex = -1;
    int destinationIndex = -1;

    for (int i = 0; i < locationCount; i++)
    {
        if (locations[i].locationId == sourceId)
            sourceIndex = i;

        if (locations[i].locationId == destinationId)
            destinationIndex = i;
    }

    if (sourceIndex == -1 || destinationIndex == -1)
    {
        cout << "Invalid location ID!\n";
        return;
    }

    if (sourceIndex == destinationIndex)
    {
        cout << "Source and destination cannot be the same.\n";
        return;
    }

    int quantity = readNumber("Enter quantity to transfer: ", 1);

    if (quantity > stockAtLocation[itemIndex][sourceIndex])
    {
        cout << "Insufficient stock at source location!\n";
        return;
    }

    int availableCapacity =
        locations[destinationIndex].capacity -
        locations[destinationIndex].usedCapacity;

    if (quantity > availableCapacity)
    {
        cout << "Insufficient capacity at destination!\n";
        return;
    }

    ofstream transferFile("stock_transfers.txt", ios::app);

    if (!transferFile)
    {
        cout << "Unable to record stock transfer.\n";
        return;
    }

    // Update location-wise stock.
    stockAtLocation[itemIndex][sourceIndex] -= quantity;
    stockAtLocation[itemIndex][destinationIndex] += quantity;

    // Update location capacity.
    locations[sourceIndex].usedCapacity -= quantity;
    locations[destinationIndex].usedCapacity += quantity;

    // Total stock remains unchanged.
    transferFile << itemId << "|"
                 << sourceId << "|"
                 << destinationId << "|"
                 << quantity << "\n";

    transferFile.close();

    saveDayOneData();

    cout << "\nStock transferred successfully!\n";
    cout << "Item ID: " << itemId << "\n";
    cout << "Quantity transferred: " << quantity << "\n";
    cout << "From: " << sourceId << "\n";
    cout << "To: " << destinationId << "\n";
    cout << "Total stock remains: " << stock[itemIndex] << "\n";
}


// Displays the history of stock transfers.
void displayStockTransferHistory()
{
    ifstream transferFile("stock_transfers.txt");

    if (!transferFile)
    {
        cout << "\nNo stock transfer history found.\n";
        return;
    }

    string line;
    bool found = false;

    cout << "\n========== STOCK TRANSFER HISTORY ==========\n";
    cout << left
         << setw(12) << "Item ID"
         << setw(18) << "Source"
         << setw(18) << "Destination"
         << setw(12) << "Quantity" << "\n";

    cout << "----------------------------------------------------------\n";

    while (getline(transferFile, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string itemId, source, destination, quantity;

        getline(ss, itemId, '|');
        getline(ss, source, '|');
        getline(ss, destination, '|');
        getline(ss, quantity, '|');

        cout << left
             << setw(12) << itemId
             << setw(18) << source
             << setw(18) << destination
             << setw(12) << quantity << "\n";

        found = true;
    }

    if (!found)
        cout << "No transfer records available.\n";

    cout << "==========================================================\n";

    transferFile.close();
}


// Displays storage capacity and utilization of each location.
void displayLocationUtilizationReport()
{
    if (locationCount == 0)
    {
        cout << "\nNo storage locations available.\n";
        return;
    }

    cout << "\n========== LOCATION UTILIZATION REPORT ==========\n";

    cout << left
         << setw(15) << "Location ID"
         << setw(15) << "Capacity"
         << setw(15) << "Used"
         << setw(15) << "Available"
         << setw(15) << "Utilization" << "\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < locationCount; i++)
    {
        int available = locations[i].capacity -
                        locations[i].usedCapacity;

        double percentage = 0.0;

        if (locations[i].capacity > 0)
        {
            percentage =
                (static_cast<double>(locations[i].usedCapacity) /
                 locations[i].capacity) * 100.0;
        }

        cout << left
             << setw(15) << locations[i].locationId
             << setw(15) << locations[i].capacity
             << setw(15) << locations[i].usedCapacity
             << setw(15) << available
             << fixed << setprecision(2)
             << percentage << "%\n";
    }

    cout << "============================================================\n";
}


// Displays items that have reached their reorder level.
void displayLowStockReport()
{
    if (itemCount == 0)
    {
        cout << "\nNo items available.\n";
        return;
    }

    bool lowStockFound = false;

    cout << "\n========== LOW STOCK ALERT REPORT ==========\n";

    cout << left
         << setw(12) << "Item ID"
         << setw(25) << "Description"
         << setw(18) << "Available Stock"
         << setw(15) << "Reorder Level"
         << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < itemCount; i++)
    {
        int availableStock = stock[i] - reservedStock[i];

        if (availableStock < 0)
            availableStock = 0;

        if (availableStock <= items[i].getReorderLevel())
        {
            cout << left
                 << setw(12) << items[i].getId()
                 << setw(25) << items[i].getDescription()
                 << setw(18) << availableStock
                 << setw(15) << items[i].getReorderLevel()
                 << "LOW STOCK - REORDER\n";

            lowStockFound = true;
        }
    }

    if (!lowStockFound)
    {
        cout << "\nAll items have sufficient stock.\n";
    }

    cout << "============================================\n";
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

                for (int k = 0; k < locationCount; k++)
                {
                    swap(stockAtLocation[j][k],
                    stockAtLocation[j + 1][k]);
                }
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
    ofstream locationStockFile("location_stock.txt");
    if (!itemFile || !locationFile || !supplierFile || !locationStockFile)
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

        // Save item-wise stock at each location
    locationStockFile << itemCount << " "
                      << locationCount << "\n";

    for (int i = 0; i < itemCount; i++)
    {
        for (int j = 0; j < locationCount; j++)
        {
            locationStockFile << stockAtLocation[i][j] << " ";
        }

        locationStockFile << "\n";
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
    stockAtLocation[itemIndex][locationIndex] += quantity;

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
    int itemIndex = searchItem(id);

    if (itemIndex == -1)
    {
        cout << "Item not found!\n";
        return;
    }

    if (locationCount == 0)
    {
        cout << "Please register a storage location first.\n";
        return;
    }

    cout << "\nRegistered Locations:\n";

    for (int i = 0; i < locationCount; i++)
    {
        cout << i + 1 << ". "
             << locations[i].locationId
             << " (Available capacity: "
             << locations[i].capacity -
                locations[i].usedCapacity << ")\n";
    }

    int locationChoice =
        readNumber("Choose location number: ", 1);

    if (locationChoice > locationCount)
    {
        cout << "Invalid location selection!\n";
        return;
    }

    int locationIndex = locationChoice - 1;

    cout << "\nCurrent total item stock: "
         << stock[itemIndex] << "\n";

    cout << "Stock at selected location: "
         << stockAtLocation[itemIndex][locationIndex]
         << "\n";

    cout << "\n1. Increase stock\n";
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
        int availableCapacity =
            locations[locationIndex].capacity -
            locations[locationIndex].usedCapacity;

        if (quantity > availableCapacity)
        {
            cout << "Insufficient location capacity!\n";
            return;
        }
    }
    else
    {
        if (quantity > stockAtLocation[itemIndex][locationIndex])
        {
            cout << "Insufficient stock at this location!\n";
            return;
        }
    }

    ofstream file("stock_adjustments.txt", ios::app);

    if (!file)
    {
        cout << "Unable to save adjustment record!\n";
        return;
    }

    file << id << "|"
         << locations[locationIndex].locationId << "|"
         << choice << "|"
         << quantity << "|"
         << reason << "\n";

    if (!file)
    {
        cout << "Unable to write adjustment record!\n";
        return;
    }

    if (choice == 1)
    {
        stock[itemIndex] += quantity;
        stockAtLocation[itemIndex][locationIndex] += quantity;
        locations[locationIndex].usedCapacity += quantity;

        cout << "Stock increased successfully!\n";
    }
    else
    {
        stock[itemIndex] -= quantity;
        stockAtLocation[itemIndex][locationIndex] -= quantity;
        locations[locationIndex].usedCapacity -= quantity;

        cout << "Stock decreased successfully!\n";
    }

    saveDayOneData();

    cout << "Adjustment reason: " << reason << "\n";
    cout << "Updated total stock: "
         << stock[itemIndex] << "\n";
}


int findOrder(string id)
{
    for (int i = 0; i < orderCount; i++)
    {
        if (orders[i].orderId == id)
            return i;
    }
    return -1;
}

void createDispatchOrder()
{
    if (orderCount >= MAX_ORDERS)
    {
        cout << "Dispatch order storage is full!\n";
        return;
    }

    string id = readText("Enter dispatch order ID: ");

    if (findOrder(id) != -1)
    {
        cout << "Duplicate dispatch order ID!\n";
        return;
    }

    string destination = readText("Enter destination: ");
    int lines = readNumber("Enter number of different items (1-5): ", 1);

    if (lines > MAX_ORDER_LINES)
    {
        cout << "Maximum 5 different items allowed.\n";
        return;
    }

    DispatchOrder temp;
    temp.orderId = id;
    temp.destination = destination;
    temp.lineCount = lines;
    temp.status = "Pending";

    for (int i = 0; i < lines; i++)
    {
        cout << "\nItem " << i + 1 << "\n";

        int itemId = readNumber("Enter item ID: ", 1);
        int index = searchItem(itemId);

        if (index == -1)
        {
            cout << "Item not found. Order cancelled.\n";
            return;
        }

        for (int j = 0; j < i; j++)
        {
            if (temp.itemIds[j] == itemId)
            {
                cout << "Duplicate item in this order!\n";
                return;
            }
        }

        int quantity = readNumber("Enter requested quantity: ", 1);

        if (quantity > stock[index] - reservedStock[index])
        {
            cout << "Insufficient available stock!\n";
            return;
        }

        temp.itemIds[i] = itemId;
        temp.quantities[i] = quantity;
        temp.picked[i] = 0;
    }

    // Reserve stock only after all lines are validated.
    for (int i = 0; i < lines; i++)
    {
        int index = searchItem(temp.itemIds[i]);
        reservedStock[index] += temp.quantities[i];
    }

    orders[orderCount] = temp;
    orderCount++;

    cout << "Dispatch order created successfully!\n";
    cout << "Stock reserved for this order.\n";
}

void createPickingList()
{
    string id = readText("Enter order ID: ");
    int index = findOrder(id);

    if (index == -1)
    {
        cout << "Order not found!\n";
        return;
    }

    if (orders[index].status != "Pending")
    {
        cout << "Picking list cannot be created for this status.\n";
        return;
    }

    cout << "\n========== PICKING LIST ==========\n";
    cout << "Order: " << id << "\n";
    cout << "Destination: " << orders[index].destination << "\n";

    for (int i = 0; i < orders[index].lineCount; i++)
    {
        cout << "Item ID: " << orders[index].itemIds[i]
             << " | Required: " << orders[index].quantities[i]
             << " | Picked: " << orders[index].picked[i] << "\n";
    }

    orders[index].status = "Picking";
    cout << "Picking list generated successfully!\n";
}

void packOrder()
{
    string id = readText("Enter order ID: ");
    int index = findOrder(id);

    if (index == -1)
    {
        cout << "Order not found!\n";
        return;
    }

    if (orders[index].status != "Picking")
    {
        cout << "Order is not in picking stage!\n";
        return;
    }

    for (int i = 0; i < orders[index].lineCount; i++)
    {
        int itemIndex = searchItem(orders[index].itemIds[i]);

        int remaining = orders[index].quantities[i] -
                        orders[index].picked[i];

        if (remaining > 0)
        {
            int quantity = readNumber(
                "Enter quantity picked for item " +
                to_string(orders[index].itemIds[i]) + ": ", 0);

            if (quantity > remaining)
            {
                cout << "Picked quantity exceeds pending quantity!\n";
                return;
            }

            orders[index].picked[i] += quantity;
        }
    }

    for (int i = 0; i < orders[index].lineCount; i++)
    {
        if (orders[index].picked[i] != orders[index].quantities[i])
        {
            cout << "Picking is incomplete. Order remains in picking stage.\n";
            return;
        }
    }

    orders[index].status = "Packed";
    cout << "All items picked and packed successfully!\n";
}


void dispatchOrder()
{
    string id = readText("Enter order ID: ");
    int index = findOrder(id);

    if (index == -1)
    {
        cout << "Order not found!\n";
        return;
    }

    if (orders[index].status != "Packed")
    {
        cout << "Only packed orders can be dispatched!\n";
        return;
    }

    // Validate stock before making changes
    for (int i = 0; i < orders[index].lineCount; i++)
    {
        int itemIndex = searchItem(orders[index].itemIds[i]);
        int quantity = orders[index].quantities[i];
        int locationStock = 0;

        if (itemIndex == -1 ||
            stock[itemIndex] < quantity ||
            reservedStock[itemIndex] < quantity)
        {
            cout << "Stock validation failed. Dispatch stopped.\n";
            return;
        }

        for (int loc = 0; loc < locationCount; loc++)
        {
            locationStock += stockAtLocation[itemIndex][loc];
        }

        if (locationStock < quantity)
        {
            cout << "Location-wise stock is insufficient. Dispatch stopped.\n";
            return;
        }
    }

    // Deduct stock from storage locations
    for (int i = 0; i < orders[index].lineCount; i++)
    {
        int itemIndex = searchItem(orders[index].itemIds[i]);
        int quantity = orders[index].quantities[i];
        int remaining = quantity;

        for (int loc = 0; loc < locationCount && remaining > 0; loc++)
        {
            int take = min(stockAtLocation[itemIndex][loc], remaining);

            stockAtLocation[itemIndex][loc] -= take;
            locations[loc].usedCapacity -= take;
            remaining -= take;
        }

        stock[itemIndex] -= quantity;
        reservedStock[itemIndex] -= quantity;
    }

    orders[index].status = "Dispatched";

    cout << "Order dispatched successfully!\n";
    cout << "Destination: " << orders[index].destination << "\n";

    saveDayOneData();
}


void cancelOrder()
{
    string id = readText("Enter order ID: ");
    int index = findOrder(id);

    if (index == -1)
    {
        cout << "Order not found!\n";
        return;
    }

    if (orders[index].status == "Dispatched" ||
        orders[index].status == "Cancelled")
    {
        cout << "This order cannot be cancelled.\n";
        return;
    }

    for (int i = 0; i < orders[index].lineCount; i++)
    {
        int itemIndex = searchItem(orders[index].itemIds[i]);

        if (itemIndex != -1)
        {
            reservedStock[itemIndex] -= orders[index].quantities[i];
        }
    }

    orders[index].status = "Cancelled";

    cout << "Order cancelled successfully!\n";
    cout << "Reserved stock released.\n";
}

void displayDispatchOrders()
{
    if (orderCount == 0)
    {
        cout << "No dispatch orders available.\n";
        return;
    }

    cout << "\n========== DISPATCH ORDERS ==========\n";

    for (int i = 0; i < orderCount; i++)
    {
        cout << "\nOrder ID: " << orders[i].orderId << "\n";
        cout << "Destination: " << orders[i].destination << "\n";
        cout << "Status: " << orders[i].status << "\n";

        for (int j = 0; j < orders[i].lineCount; j++)
        {
            cout << "Item: " << orders[i].itemIds[j]
                 << " | Required: " << orders[i].quantities[j]
                 << " | Picked: " << orders[i].picked[j] << "\n";
        }
    }
}


// Displays the status of all dispatch orders.
void displayDispatchStatusReport()
{
    if (orderCount == 0)
    {
        cout << "\nNo dispatch orders available.\n";
        return;
    }

    cout << "\n========== DISPATCH STATUS REPORT ==========\n";

    cout << left
         << setw(15) << "Order ID"
         << setw(25) << "Destination"
         << setw(20) << "Status"
         << "Items\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < orderCount; i++)
    {
        cout << left
             << setw(15) << orders[i].orderId
             << setw(25) << orders[i].destination
             << setw(20) << orders[i].status
             << orders[i].lineCount << "\n";
    }

    cout << "============================================\n";
}


// Displays items that are still pending for picking.
void displayPendingPickingReport()
{
    bool pendingFound = false;

    cout << "\n========== PENDING PICKING REPORT ==========\n";

    cout << left
         << setw(15) << "Order ID"
         << setw(18) << "Destination"
         << setw(12) << "Item ID"
         << setw(12) << "Required"
         << setw(12) << "Picked"
         << "Remaining\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < orderCount; i++)
    {
        if (orders[i].status == "Dispatched" ||
            orders[i].status == "Cancelled")
        {
            continue;
        }

        for (int j = 0; j < orders[i].lineCount; j++)
        {
            int remaining = orders[i].quantities[j] -
                            orders[i].picked[j];

            if (remaining > 0)
            {
                cout << left
                     << setw(15) << orders[i].orderId
                     << setw(18) << orders[i].destination
                     << setw(12) << orders[i].itemIds[j]
                     << setw(12) << orders[i].quantities[j]
                     << setw(12) << orders[i].picked[j]
                     << remaining << "\n";

                pendingFound = true;
            }
        }
    }

    if (!pendingFound)
    {
        cout << "\nNo pending picking items found.\n";
    }

    cout << "============================================\n";
}


void displayDamagedStockReport()
{
    ifstream file("stock_adjustments.txt");

    if (!file)
    {
        cout << "\nNo stock adjustment records found!\n";
        return;
    }

    string line, idField, locationId;
    string choiceField, quantityField, reason;

    int totalDamagedQuantity = 0;
    int damagedRecords = 0;

    cout << "\n========== DAMAGED STOCK REPORT ==========\n";
    cout << left
         << setw(12) << "Item ID"
         << setw(18) << "Description"
         << setw(15) << "Location"
         << setw(12) << "Quantity"
         << "Reason\n";

    cout << "---------------------------------------------------------------\n";

    while (getline(file, line))
    {
        stringstream ss(line);

        if (!getline(ss, idField, '|')) continue;
        if (!getline(ss, locationId, '|')) continue;
        if (!getline(ss, choiceField, '|')) continue;
        if (!getline(ss, quantityField, '|')) continue;
        if (!getline(ss, reason)) continue;

        // Only stock decreases with a damage-related reason are counted.
        if (choiceField != "2")
            continue;

        string searchReason = reason;

        for (int i = 0; i < searchReason.length(); i++)
        {
            if (searchReason[i] >= 'A' && searchReason[i] <= 'Z')
                searchReason[i] = searchReason[i] + 32;
        }

        if (searchReason.find("damage") == string::npos)
            continue;

        int id = atoi(idField.c_str());
        int quantity = atoi(quantityField.c_str());
        int index = searchItem(id);

        cout << left
             << setw(12) << id
             << setw(18) << (index == -1 ? "Unknown item" : items[index].getDescription())
             << setw(15) << locationId
             << setw(12) << quantity
             << reason << "\n";

        totalDamagedQuantity += quantity;
        damagedRecords++;
    }

    if (damagedRecords == 0)
    {
        cout << "\nNo damage-related stock adjustments found.\n";
    }

    cout << "\nTotal damaged quantity recorded: "
         << totalDamagedQuantity << "\n";

    cout << "Total damage records: " << damagedRecords << "\n";
    cout << "==========================================\n";

    file.close();
}


void displayStockMovementSummary()
{
    if (itemCount == 0)
    {
        cout << "\nNo inventory items available.\n";
        return;
    }

    int received[MAX_ITEMS] = {0};
    int dispatched[MAX_ITEMS] = {0};
    int transferred[MAX_ITEMS] = {0};
    int increased[MAX_ITEMS] = {0};
    int decreased[MAX_ITEMS] = {0};

    // Calculate goods received and put away.
    for (int i = 0; i < receiptCount; i++)
    {
        int index = searchItem(receipts[i].itemId);

        if (index != -1)
            received[index] += receipts[i].putAwayQuantity;
    }

    // Calculate quantities from completed dispatch orders.
    for (int i = 0; i < orderCount; i++)
    {
        if (orders[i].status == "Dispatched")
        {
            for (int j = 0; j < orders[i].lineCount; j++)
            {
                int index = searchItem(orders[i].itemIds[j]);

                if (index != -1)
                    dispatched[index] += orders[i].quantities[j];
            }
        }
    }

    // Read stock transfer history.
    ifstream transferFile("stock_transfers.txt");

    if (transferFile)
    {
        string line;

        while (getline(transferFile, line))
        {
            stringstream ss(line);
            string idField, source, destination, quantityField;

            getline(ss, idField, '|');
            getline(ss, source, '|');
            getline(ss, destination, '|');
            getline(ss, quantityField, '|');

            int index = searchItem(atoi(idField.c_str()));

            if (index != -1)
                transferred[index] += atoi(quantityField.c_str());
        }

        transferFile.close();
    }

    // Read stock adjustment history.
    ifstream adjustmentFile("stock_adjustments.txt");

    if (adjustmentFile)
    {
        string line;

        while (getline(adjustmentFile, line))
        {
            stringstream ss(line);
            string idField, location, choiceField, quantityField;

            getline(ss, idField, '|');
            getline(ss, location, '|');
            getline(ss, choiceField, '|');
            getline(ss, quantityField, '|');

            int index = searchItem(atoi(idField.c_str()));
            int quantity = atoi(quantityField.c_str());

            if (index != -1)
            {
                if (choiceField == "1")
                    increased[index] += quantity;
                else if (choiceField == "2")
                    decreased[index] += quantity;
            }
        }

        adjustmentFile.close();
    }

    cout << "\n========== STOCK MOVEMENT SUMMARY ==========\n";

    cout << left
         << setw(10) << "Item ID"
         << setw(18) << "Description"
         << setw(10) << "Received"
         << setw(12) << "Dispatched"
         << setw(12) << "Transfers"
         << setw(12) << "Increased"
         << setw(12) << "Decreased"
         << "Current\n";

    cout << "------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < itemCount; i++)
    {
        cout << left
             << setw(10) << items[i].getId()
             << setw(18) << items[i].getDescription()
             << setw(10) << received[i]
             << setw(12) << dispatched[i]
             << setw(12) << transferred[i]
             << setw(12) << increased[i]
             << setw(12) << decreased[i]
             << stock[i] << "\n";
    }

    cout << "==========================================================================================\n";
}


void displayPendingPutAwayReport()
{
    if (receiptCount == 0)
    {
        cout << "\nNo goods receipt records available.\n";
        return;
    }

    bool found = false;

    cout << "\n========== PENDING PUT-AWAY REPORT ==========\n";

    cout << left
         << setw(15) << "Receipt ID"
         << setw(12) << "Item ID"
         << setw(15) << "Accepted"
         << setw(15) << "Put Away"
         << "Pending\n";

    cout << "----------------------------------------------------------------\n";

    for (int i = 0; i < receiptCount; i++)
    {
        int pending = receipts[i].acceptedQuantity -
                      receipts[i].putAwayQuantity;

        if (pending > 0)
        {
            cout << left
                 << setw(15) << receipts[i].receiptId
                 << setw(12) << receipts[i].itemId
                 << setw(15) << receipts[i].acceptedQuantity
                 << setw(15) << receipts[i].putAwayQuantity
                 << pending << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "All accepted goods have been put away.\n";

    cout << "----------------------------------------------------------------\n";
    cout << "========== END OF PENDING PUT-AWAY REPORT ==========\n";
}


bool copyBackupFile(const string& source, const string& destination)
{
    ifstream input(source.c_str(), ios::binary);

    if (!input)
        return false;

    ofstream output(destination.c_str(), ios::binary | ios::trunc);

    if (!output)
        return false;

    output << input.rdbuf();

    return output.good();
}

void manageDataBackup()
{
    const string files[] = {
        "items_day1.txt",
        "locations_day1.txt",
        "suppliers_day1.txt",
        "location_stock.txt",
        "goods_receipts_day2.txt",
        "dispatch_orders.txt",
        "stock_adjustments.txt",
        "stock_transfers.txt"
    };

    const int fileCount = 8;
    int choice;

    cout << "\n========== DATA BACKUP AND RESTORE ==========\n";
    cout << "1. Create Backup\n";
    cout << "2. Restore Backup\n";

    choice = readNumber("Enter your choice: ", 1);

    if (choice == 1)
    {
        // Save the latest program data before backup.
        saveDayOneData();
        saveDayTwoData();
        saveDayThreeData();

        int successCount = 0;

        for (int i = 0; i < fileCount; i++)
        {
            string backupName = files[i] + ".bak";

            if (copyBackupFile(files[i], backupName))
                successCount++;
        }

        cout << "\nBackup completed: "
             << successCount << " of "
             << fileCount << " files copied.\n";
    }
    else if (choice == 2)
    {
        int successCount = 0;

        for (int i = 0; i < fileCount; i++)
        {
            string backupName = files[i] + ".bak";

            if (copyBackupFile(backupName, files[i]))
                successCount++;
        }

        cout << "\nRestore completed: "
             << successCount << " of "
             << fileCount << " files restored.\n";

        cout << "Restart the program to load restored data.\n";
    }
}


void manageTransactionBinaryFiles()
{
    int choice;

    cout << "\n====== TRANSACTION BINARY PERSISTENCE ======\n";
    cout << "1. Save Receipts and Dispatch Orders\n";
    cout << "2. Restore Receipts and Dispatch Orders\n";

    choice = readNumber("Enter choice: ", 1);

    if (choice == 1)
    {
        saveDayTwoData();
        saveDayThreeData();

        ofstream file("warehouse_transactions.dat", ios::binary);

        if (!file)
        {
            cout << "Unable to create transaction binary file.\n";
            return;
        }

        // Save goods receipts
        file.write((char*)&receiptCount, sizeof(int));

        for (int i = 0; i < receiptCount; i++)
        {
            writeBinaryString(file, receipts[i].receiptId);

            file.write((char*)&receipts[i].supplierId, sizeof(int));
            file.write((char*)&receipts[i].itemId, sizeof(int));
            file.write((char*)&receipts[i].receivedQuantity, sizeof(int));
            file.write((char*)&receipts[i].acceptedQuantity, sizeof(int));
            file.write((char*)&receipts[i].rejectedQuantity, sizeof(int));
            file.write((char*)&receipts[i].putAwayQuantity, sizeof(int));
        }

        // Save dispatch orders
        file.write((char*)&orderCount, sizeof(int));

        for (int i = 0; i < orderCount; i++)
        {
            writeBinaryString(file, orders[i].orderId);
            writeBinaryString(file, orders[i].destination);
            writeBinaryString(file, orders[i].status);

            file.write((char*)&orders[i].lineCount, sizeof(int));

            for (int j = 0; j < orders[i].lineCount; j++)
            {
                file.write((char*)&orders[i].itemIds[j], sizeof(int));
                file.write((char*)&orders[i].quantities[j], sizeof(int));
                file.write((char*)&orders[i].picked[j], sizeof(int));
            }
        }

        if (file.good())
            cout << "Transaction records saved in binary format.\n";
        else
            cout << "Error writing transaction binary file.\n";
    }
    else if (choice == 2)
    {
        ifstream file("warehouse_transactions.dat", ios::binary);

        if (!file)
        {
            cout << "Transaction binary file not found.\n";
            return;
        }

        int newReceiptCount;
        int newOrderCount;

        if (!file.read((char*)&newReceiptCount, sizeof(int)) ||
            newReceiptCount < 0 || newReceiptCount > MAX_RECEIPTS)
        {
            cout << "Invalid receipt data.\n";
            return;
        }

        for (int i = 0; i < newReceiptCount; i++)
        {
            if (!readBinaryString(file, receipts[i].receiptId) ||
                !file.read((char*)&receipts[i].supplierId, sizeof(int)) ||
                !file.read((char*)&receipts[i].itemId, sizeof(int)) ||
                !file.read((char*)&receipts[i].receivedQuantity, sizeof(int)) ||
                !file.read((char*)&receipts[i].acceptedQuantity, sizeof(int)) ||
                !file.read((char*)&receipts[i].rejectedQuantity, sizeof(int)) ||
                !file.read((char*)&receipts[i].putAwayQuantity, sizeof(int)))
            {
                cout << "Incomplete receipt data.\n";
                return;
            }
        }

        if (!file.read((char*)&newOrderCount, sizeof(int)) ||
            newOrderCount < 0 || newOrderCount > MAX_ORDERS)
        {
            cout << "Invalid dispatch order data.\n";
            return;
        }

        for (int i = 0; i < newOrderCount; i++)
        {
            if (!readBinaryString(file, orders[i].orderId) ||
                !readBinaryString(file, orders[i].destination) ||
                !readBinaryString(file, orders[i].status) ||
                !file.read((char*)&orders[i].lineCount, sizeof(int)))
            {
                cout << "Incomplete dispatch order data.\n";
                return;
            }

            if (orders[i].lineCount < 0 ||
                orders[i].lineCount > MAX_ORDER_LINES)
            {
                cout << "Invalid order line count.\n";
                return;
            }

            for (int j = 0; j < orders[i].lineCount; j++)
            {
                if (!file.read((char*)&orders[i].itemIds[j], sizeof(int)) ||
                    !file.read((char*)&orders[i].quantities[j], sizeof(int)) ||
                    !file.read((char*)&orders[i].picked[j], sizeof(int)))
                {
                    cout << "Incomplete order item data.\n";
                    return;
                }
            }
        }

        receiptCount = newReceiptCount;
        orderCount = newOrderCount;

        // Recalculate reserved stock.
        for (int i = 0; i < MAX_ITEMS; i++)
            reservedStock[i] = 0;

        for (int i = 0; i < orderCount; i++)
        {
            if (orders[i].status != "Dispatched" &&
                orders[i].status != "Cancelled")
            {
                for (int j = 0; j < orders[i].lineCount; j++)
                {
                    int index = searchItem(orders[i].itemIds[j]);

                    if (index != -1)
                        reservedStock[index] += orders[i].quantities[j];
                }
            }
        }

        cout << "Receipts and dispatch orders restored successfully.\n";
    }
}


void saveLogToBinary(ofstream& binaryFile, const string& fileName)
{
    ifstream input(fileName);
    string line;
    int count = 0;

    while (getline(input, line))
        count++;

    binaryFile.write((char*)&count, sizeof(count));

    input.close();
    input.open(fileName);

    while (getline(input, line))
        writeBinaryString(binaryFile, line);
}

bool restoreLogFromBinary(ifstream& binaryFile, const string& fileName)
{
    int count;

    if (!binaryFile.read((char*)&count, sizeof(count)) ||
        count < 0 || count > 100000)
        return false;

    ofstream output(fileName);

    if (!output)
        return false;

    string line;

    for (int i = 0; i < count; i++)
    {
        if (!readBinaryString(binaryFile, line))
            return false;

        output << line << "\n";
    }

    return output.good();
}

void manageStockMovementBinary()
{
    cout << "\n====== STOCK MOVEMENT BINARY STORAGE ======\n";
    cout << "1. Save Stock Movement History\n";
    cout << "2. Restore Stock Movement History\n";

    int choice = readNumber("Enter choice: ", 1);

    if (choice == 1)
    {
        ofstream binaryFile("warehouse_movements.dat", ios::binary);

        if (!binaryFile)
        {
            cout << "Unable to create binary file.\n";
            return;
        }

        saveLogToBinary(binaryFile, "stock_transfers.txt");
        saveLogToBinary(binaryFile, "stock_adjustments.txt");

        if (binaryFile.good())
            cout << "Stock movement history saved successfully!\n";
        else
            cout << "Error saving stock movement history.\n";
    }
    else if (choice == 2)
    {
        ifstream binaryFile("warehouse_movements.dat", ios::binary);

        if (!binaryFile)
        {
            cout << "Binary movement file not found.\n";
            return;
        }

        if (!restoreLogFromBinary(binaryFile, "stock_transfers.txt"))
        {
            cout << "Unable to restore stock transfers.\n";
            return;
        }

        if (!restoreLogFromBinary(binaryFile, "stock_adjustments.txt"))
        {
            cout << "Unable to restore stock adjustments.\n";
            return;
        }

        cout << "Stock movement history restored successfully!\n";
    }
}


template <class T>
T findLargestValue(T values[], int size)
{
    if (size <= 0)
        return T();

    T largest = values[0];

    for (int i = 1; i < size; i++)
    {
        if (values[i] > largest)
            largest = values[i];
    }

    return largest;
}

template <class T>
T calculateTotal(T values[], int size)
{
    T total = T();

    for (int i = 0; i < size; i++)
        total += values[i];

    return total;
}

void displayTemplateInventoryAnalysis()
{
    if (itemCount == 0)
    {
        cout << "No inventory items available.\n";
        return;
    }

    int stockValues[MAX_ITEMS];

    for (int i = 0; i < itemCount; i++)
        stockValues[i] = stock[i];

    int totalStock = calculateTotal(stockValues, itemCount);
    int highestStock = findLargestValue(stockValues, itemCount);

    cout << "\n====== TEMPLATE INVENTORY ANALYSIS ======\n";
    cout << "Number of item types : " << itemCount << "\n";
    cout << "Total stock quantity : " << totalStock << "\n";
    cout << "Highest item stock   : " << highestStock << "\n";

    cout << "\nIndividual stock quantities:\n";

    for (int i = 0; i < itemCount; i++)
    {
        cout << "Item ID: " << items[i].getId()
             << " | Stock: " << stock[i] << "\n";
    }
}


void performSTLInventoryAnalysis()
{
    if (itemCount == 0)
    {
        cout << "No inventory items available.\n";
        return;
    }

    vector<int> stockList;

    for (int i = 0; i < itemCount; i++)
        stockList.push_back(stock[i]);

    sort(stockList.begin(), stockList.end());

    int totalStock = 0;

    for (int i = 0; i < stockList.size(); i++)
        totalStock += stockList[i];

    int highestStock =
        *max_element(stockList.begin(), stockList.end());

    int zeroStockCount =
        count(stockList.begin(), stockList.end(), 0);

    cout << "\n====== STL INVENTORY ANALYSIS ======\n";
    cout << "Total item types : " << itemCount << "\n";
    cout << "Total stock      : " << totalStock << "\n";
    cout << "Highest stock    : " << highestStock << "\n";
    cout << "Zero-stock items : " << zeroStockCount << "\n";

    cout << "\nSorted stock quantities:\n";

    for (int i = 0; i < stockList.size(); i++)
        cout << stockList[i] << " ";

    cout << "\n";

    cout << "\nSearching for zero stock using STL find:\n";

    if (find(stockList.begin(), stockList.end(), 0)
        != stockList.end())
        cout << "Items with zero stock are present.\n";
    else
        cout << "No zero-stock items found.\n";
}


void performSTLContainerAnalysis()
{
    list<int> lowStockItems;
    set<string> storageTypes;
    map<string, int> locationUsage;

    // Store low-stock item IDs using list.
    for (int i = 0; i < itemCount; i++)
    {
        int available = stock[i] - reservedStock[i];

        if (available < 0)
            available = 0;

        if (available <= items[i].getReorderLevel())
            lowStockItems.push_back(items[i].getId());

        storageTypes.insert(items[i].getStorage());
    }

    // Store location usage using map.
    for (int i = 0; i < locationCount; i++)
    {
        locationUsage[locations[i].locationId] =
            locations[i].usedCapacity;
    }

    cout << "\n====== STL CONTAINER ANALYSIS ======\n";

    cout << "\nLow-stock item IDs (list):\n";

    if (lowStockItems.empty())
        cout << "No low-stock items.\n";
    else
    {
        for (int id : lowStockItems)
            cout << id << " ";
        cout << "\n";
    }

    cout << "\nUnique storage types (set):\n";

    if (storageTypes.empty())
        cout << "No storage types available.\n";
    else
    {
        for (const string& storage : storageTypes)
            cout << storage << "\n";
    }

    cout << "\nLocation usage (map):\n";

    if (locationUsage.empty())
        cout << "No locations registered.\n";
    else
    {
        for (const auto& entry : locationUsage)
        {
            cout << "Location: " << entry.first
                 << " | Used Capacity: " << entry.second
                 << "\n";
        }
    }
}


void performWarehouseQueueAnalysis()
{
    queue<string> pendingOrders;
    stack<string> recentDispatchedOrders;

    // Add pending orders to the FIFO queue.
    for (int i = 0; i < orderCount; i++)
    {
        if (orders[i].status != "Dispatched" &&
            orders[i].status != "Cancelled")
        {
            pendingOrders.push(orders[i].orderId);
        }

        if (orders[i].status == "Dispatched")
        {
            recentDispatchedOrders.push(orders[i].orderId);
        }
    }

    cout << "\n====== WAREHOUSE PROCESSING ======\n";

    cout << "\nPending Dispatch Queue (FIFO):\n";

    if (pendingOrders.empty())
        cout << "No pending orders.\n";
    else
    {
        queue<string> tempQueue = pendingOrders;

        while (!tempQueue.empty())
        {
            cout << "Order ID: " << tempQueue.front() << "\n";
            tempQueue.pop();
        }
    }

    cout << "\nRecent Dispatched Orders (LIFO):\n";

    if (recentDispatchedOrders.empty())
        cout << "No dispatched orders available.\n";
    else
    {
        stack<string> tempStack = recentDispatchedOrders;

        while (!tempStack.empty())
        {
            cout << "Order ID: " << tempStack.top() << "\n";
            tempStack.pop();
        }
    }

    cout << "\nPending orders: " << pendingOrders.size() << "\n";
    cout << "Dispatched orders: "
         << recentDispatchedOrders.size() << "\n";
}


void performExceptionHandlingDemo()
{
    cout << "\n====== EXCEPTION HANDLING ======\n";

    try
    {
        if (itemCount == 0)
            throw runtime_error("No inventory items are registered.");

        int id = readNumber("Enter item ID: ", 1);

        int index = searchItem(id);

        if (index == -1)
            throw runtime_error("Item ID does not exist.");

        int availableStock = stock[index] - reservedStock[index];

        if (availableStock < 0)
            availableStock = 0;

        int quantity = readNumber("Enter required quantity: ", 1);

        if (quantity > availableStock)
            throw out_of_range("Requested quantity exceeds available stock.");

        cout << "\nStock validation successful!\n";
        cout << "Item: " << items[index].getDescription() << "\n";
        cout << "Available stock: " << availableStock << "\n";
        cout << "Requested quantity: " << quantity << "\n";
        cout << "Request can be fulfilled.\n";
    }
    catch (const out_of_range& e)
    {
        cout << "\nStock Error: " << e.what() << "\n";
    }
    catch (const exception& e)
    {
        cout << "\nValidation Error: " << e.what() << "\n";
    }
    catch (...)
    {
        cout << "\nUnknown error occurred.\n";
    }
}


// Base class for warehouse records
class WarehouseRecord
{
public:
    virtual void displayRecord() = 0;

    virtual ~WarehouseRecord()
    {
    }
};

// Derived class for inventory item details
class ItemRecordView : public WarehouseRecord
{
private:
    Item* item;

public:
    ItemRecordView(Item* i)
    {
        item = i;
    }

    void displayRecord() override
    {
        cout << "\n--- INVENTORY ITEM ---\n";
        cout << "Item ID: " << item->getId() << "\n";
        cout << "Description: " << item->getDescription() << "\n";
        cout << "Unit: " << item->getUnit() << "\n";
        cout << "Stock: " << stock[searchItem(item->getId())] << "\n";
    }
};

// Derived class for dispatch order details
class DispatchRecordView : public WarehouseRecord
{
private:
    DispatchOrder* order;

public:
    DispatchRecordView(DispatchOrder* o)
    {
        order = o;
    }

    void displayRecord() override
    {
        cout << "\n--- DISPATCH ORDER ---\n";
        cout << "Order ID: " << order->orderId << "\n";
        cout << "Destination: " << order->destination << "\n";
        cout << "Status: " << order->status << "\n";
        cout << "Number of item lines: " << order->lineCount << "\n";
    }
};

// Demonstrates inheritance and runtime polymorphism
void performWarehousePolymorphism()
{
    cout << "\n===== WAREHOUSE RUNTIME POLYMORPHISM =====\n";

    if (itemCount == 0 && orderCount == 0)
    {
        cout << "No inventory items or dispatch orders available.\n";
        return;
    }

    WarehouseRecord* record;

    cout << "\nINVENTORY RECORDS\n";

    for (int i = 0; i < itemCount; i++)
    {
        ItemRecordView itemView(&items[i]);

        record = &itemView;
        record->displayRecord();
    }

    cout << "\nDISPATCH RECORDS\n";

    for (int i = 0; i < orderCount; i++)
    {
        DispatchRecordView orderView(&orders[i]);

        record = &orderView;
        record->displayRecord();
    }

    cout << "\nRuntime polymorphism demonstration completed.\n";
}


void performItemOperatorOverloading()
{
    cout << "\n===== ITEM OPERATOR OVERLOADING =====\n";

    if (itemCount < 2)
    {
        cout << "At least two items are required.\n";
        return;
    }

    int firstId = readNumber("Enter first item ID: ", 1);
    int secondId = readNumber("Enter second item ID: ", 1);

    int firstIndex = searchItem(firstId);
    int secondIndex = searchItem(secondId);

    if (firstIndex == -1 || secondIndex == -1)
    {
        cout << "One or both item IDs were not found.\n";
        return;
    }

    cout << "\nFIRST ITEM DETAILS\n";
    cout << items[firstIndex];

    cout << "\nSECOND ITEM DETAILS\n";
    cout << items[secondIndex];

    if (items[firstIndex] == items[secondIndex])
        cout << "\nBoth IDs belong to the same item.\n";
    else
        cout << "\nThese are two different items.\n";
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
    cout << "15. Create Dispatch Order\n";
    cout << "16. Generate Picking List\n";
    cout << "17. Pick and Pack Order\n";
    cout << "18. Dispatch Order\n";
    cout << "19. Cancel Dispatch Order\n";
    cout << "20. Display Dispatch Orders\n";
    cout << "21. Inventory Status Report\n";
    cout << "22. Transfer Stock Between Locations\n";
    cout << "23. View Stock Transfer History\n";
    cout << "24. Location Utilization Report\n";
    cout << "25. Low Stock Alert Report\n";
    cout << "26. Pending Picking Report\n";
    cout << "27. Dispatch Status Report\n";
    cout << "28. Damaged Stock Report\n";
    cout << "29. Stock Movement Summary Report\n";
    cout << "30. Stock Ledger Report\n";
    cout << "31. Available-to-Promise (ATP) Report\n";
    cout << "32. Pending Put-Away Report\n";
    cout << "33. Data Backup and Restore\n";
    cout << "34. Binary File Persistence\n";
    cout << "35. Transaction Binary Persistence\n";
    cout << "36. Stock Movement Binary Persistence\n";
    cout << "37. Template Inventory Analysis\n";
    cout << "38. STL Inventory Analysis\n";
    cout << "39. STL Container Operations\n";
    cout << "40. Warehouse Processing Queue\n";
    cout << "41. Exception Handling and Validation\n";
    cout << "42. Inheritance and Runtime Polymorphism\n";
    cout << "43. Item Operator Overloading\n";
    cout << "0. Save and exit\n";
    cout << "==========================================\n";
}


void loadDayOneData()
{
    string line, field;

    // Load items
    ifstream itemFile("items_day1.txt");

    if (itemFile)
    {
        getline(itemFile, line);
        itemCount = stoi(line);

        if (itemCount > MAX_ITEMS)
            itemCount = MAX_ITEMS;

        for (int i = 0; i < itemCount; i++)
        {
            if (!getline(itemFile, line))
                break;

            stringstream ss(line);
            string data[7];

            for (int j = 0; j < 7; j++)
                getline(ss, data[j], '|');

            items[i] = Item(stoi(data[0]), data[1],
                            data[2], data[3],
                            stoi(data[4]), data[5]);

            stock[i] = stoi(data[6]);
        }
    }

    // Load storage locations
    ifstream locationFile("locations_day1.txt");

    if (locationFile)
    {
        getline(locationFile, line);
        locationCount = stoi(line);

        if (locationCount > MAX_LOCATIONS)
            locationCount = MAX_LOCATIONS;

        for (int i = 0; i < locationCount; i++)
        {
            if (!getline(locationFile, line))
                break;

            stringstream ss(line);
            string data[6];

            for (int j = 0; j < 6; j++)
                getline(ss, data[j], '|');

            locations[i].locationId = data[0];
            locations[i].zone = data[1];
            locations[i].rack = data[2];
            locations[i].bin = data[3];
            locations[i].capacity = stoi(data[4]);
            locations[i].usedCapacity = stoi(data[5]);
        }
    }

    // Load suppliers
    ifstream supplierFile("suppliers_day1.txt");

    if (supplierFile)
    {
        getline(supplierFile, line);
        supplierCount = stoi(line);

        if (supplierCount > MAX_SUPPLIERS)
            supplierCount = MAX_SUPPLIERS;

        for (int i = 0; i < supplierCount; i++)
        {
            if (!getline(supplierFile, line))
                break;

            stringstream ss(line);
            string data[3];

            for (int j = 0; j < 3; j++)
                getline(ss, data[j], '|');

            suppliers[i].supplierId = stoi(data[0]);
            suppliers[i].name = data[1];
            suppliers[i].contact = data[2];
        }
    }

    // Load item-wise stock at each location
    ifstream stockFile("location_stock.txt");

    if (stockFile)
    {
        int savedItems = 0;
        int savedLocations = 0;

        stockFile >> savedItems >> savedLocations;

        for (int i = 0; i < savedItems && i < itemCount; i++)
        {
            for (int j = 0;
                 j < savedLocations && j < locationCount; j++)
            {
                stockFile >> stockAtLocation[i][j];
            }
        }
    }

    cout << "Saved Day 1 records loaded successfully!\n";
}


void loadDayTwoData()
{
    ifstream receiptFile("goods_receipts_day2.txt");

    if (!receiptFile)
    {
        cout << "No previous goods receipt records found.\n";
        return;
    }

    string line;
    getline(receiptFile, line);

    if (line.empty())
        return;

    receiptCount = stoi(line);

    if (receiptCount > MAX_RECEIPTS)
        receiptCount = MAX_RECEIPTS;

    for (int i = 0; i < receiptCount; i++)
    {
        if (!getline(receiptFile, line))
        {
            receiptCount = i;
            break;
        }

        stringstream ss(line);
        string data[7];

        for (int j = 0; j < 7; j++)
        {
            getline(ss, data[j], '|');
        }

        receipts[i].receiptId = data[0];
        receipts[i].supplierId = stoi(data[1]);
        receipts[i].itemId = stoi(data[2]);
        receipts[i].receivedQuantity = stoi(data[3]);
        receipts[i].acceptedQuantity = stoi(data[4]);
        receipts[i].rejectedQuantity = stoi(data[5]);
        receipts[i].putAwayQuantity = stoi(data[6]);
    }

    cout << "Goods receipt records loaded successfully!\n";
}


void saveDayThreeData()
{
    ofstream orderFile("dispatch_orders.txt");

    if (!orderFile)
    {
        cout << "Unable to save dispatch orders.\n";
        return;
    }

    orderFile << orderCount << "\n";

    for (int i = 0; i < orderCount; i++)
    {
        orderFile << orders[i].orderId << "|"
                  << orders[i].destination << "|"
                  << orders[i].lineCount << "|"
                  << orders[i].status << "\n";

        for (int j = 0; j < orders[i].lineCount; j++)
        {
            orderFile << orders[i].itemIds[j] << "|"
                      << orders[i].quantities[j] << "|"
                      << orders[i].picked[j] << "\n";
        }
    }

    cout << "Dispatch orders saved successfully!\n";
}

void loadDayThreeData()
{
    ifstream orderFile("dispatch_orders.txt");

    if (!orderFile)
    {
        cout << "No previous dispatch orders found.\n";
        return;
    }

    string line;
    getline(orderFile, line);

    if (line.empty())
        return;

    orderCount = stoi(line);

    if (orderCount > MAX_ORDERS)
        orderCount = MAX_ORDERS;

    for (int i = 0; i < MAX_ITEMS; i++)
        reservedStock[i] = 0;

    for (int i = 0; i < orderCount; i++)
    {
        if (!getline(orderFile, line))
        {
            orderCount = i;
            break;
        }

        stringstream ss(line);
        string data[4];

        for (int j = 0; j < 4; j++)
            getline(ss, data[j], '|');

        orders[i].orderId = data[0];
        orders[i].destination = data[1];
        orders[i].lineCount = stoi(data[2]);
        orders[i].status = data[3];

        if (orders[i].lineCount > MAX_ORDER_LINES)
            orders[i].lineCount = MAX_ORDER_LINES;

        for (int j = 0; j < orders[i].lineCount; j++)
        {
            if (!getline(orderFile, line))
            {
                orders[i].lineCount = j;
                break;
            }

            stringstream itemStream(line);
            string itemData[3];

            for (int k = 0; k < 3; k++)
                getline(itemStream, itemData[k], '|');

            orders[i].itemIds[j] = stoi(itemData[0]);
            orders[i].quantities[j] = stoi(itemData[1]);
            orders[i].picked[j] = stoi(itemData[2]);
        }

        if (orders[i].status != "Dispatched" &&
            orders[i].status != "Cancelled")
        {
            for (int j = 0; j < orders[i].lineCount; j++)
            {
                int itemIndex = searchItem(orders[i].itemIds[j]);

                if (itemIndex != -1)
                    reservedStock[itemIndex] +=
                        orders[i].quantities[j];
            }
        }
    }

    cout << "Dispatch orders loaded successfully!\n";
}


void displayStockLedgerReport()
{
    if (itemCount == 0)
    {
        cout << "\nNo inventory items available.\n";
        return;
    }

    cout << "\n================ STOCK LEDGER REPORT ================\n";

    for (int i = 0; i < itemCount; i++)
    {
        cout << "\nItem ID     : " << items[i].getId();
        cout << "\nDescription : " << items[i].getDescription();
        cout << "\nCurrent Stock: " << stock[i] << "\n";

        cout << "\n" << left
             << setw(20) << "Transaction"
             << setw(18) << "Reference"
             << "Quantity\n";

        cout << "--------------------------------------------------\n";

        bool found = false;

        // Goods received and put away
        for (int j = 0; j < receiptCount; j++)
        {
            if (receipts[j].itemId == items[i].getId() &&
                receipts[j].putAwayQuantity > 0)
            {
                cout << left
                     << setw(20) << "Goods Received"
                     << setw(18) << receipts[j].receiptId
                     << "+" << receipts[j].putAwayQuantity << "\n";

                found = true;
            }
        }

        // Dispatched quantities
        for (int j = 0; j < orderCount; j++)
        {
            if (orders[j].status == "Dispatched")
            {
                for (int k = 0; k < orders[j].lineCount; k++)
                {
                    if (orders[j].itemIds[k] == items[i].getId())
                    {
                        cout << left
                             << setw(20) << "Goods Dispatched"
                             << setw(18) << orders[j].orderId
                             << "-" << orders[j].quantities[k] << "\n";

                        found = true;
                    }
                }
            }
        }

        // Stock adjustments
        ifstream adjustmentFile("stock_adjustments.txt");
        string line;

        while (getline(adjustmentFile, line))
        {
            stringstream ss(line);
            string id, location, choice, quantity, reason;

            getline(ss, id, '|');
            getline(ss, location, '|');
            getline(ss, choice, '|');
            getline(ss, quantity, '|');
            getline(ss, reason);

            if (atoi(id.c_str()) == items[i].getId())
            {
                cout << left
                     << setw(20)
                     << (choice == "1" ? "Stock Increased" : "Stock Decreased")
                     << setw(18) << reason
                     << (choice == "1" ? "+" : "-")
                     << quantity << "\n";

                found = true;
            }
        }

        adjustmentFile.close();

        // Stock transfers
        ifstream transferFile("stock_transfers.txt");

        while (getline(transferFile, line))
        {
            stringstream ss(line);
            string id, source, destination, quantity;

            getline(ss, id, '|');
            getline(ss, source, '|');
            getline(ss, destination, '|');
            getline(ss, quantity, '|');

            if (atoi(id.c_str()) == items[i].getId())
            {
                cout << left
                     << setw(20) << "Stock Transfer"
                     << setw(18) << (source + " to " + destination)
                     << quantity << " (no total stock change)\n";

                found = true;
            }
        }

        transferFile.close();

        if (!found)
            cout << "No transaction history available.\n";

        cout << "--------------------------------------------------\n";
    }

    cout << "\nStock ledger report generated successfully!\n";
}


void displayATPReport()
{
    if (itemCount == 0)
    {
        cout << "\nNo inventory items available.\n";
        return;
    }

    cout << "\n========== AVAILABLE-TO-PROMISE REPORT ==========\n";

    cout << left
         << setw(12) << "Item ID"
         << setw(20) << "Description"
         << setw(14) << "Total Stock"
         << setw(14) << "Reserved"
         << setw(14) << "ATP"
         << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < itemCount; i++)
    {
        int available = stock[i] - reservedStock[i];

        if (available < 0)
            available = 0;

        cout << left
             << setw(12) << items[i].getId()
             << setw(20) << items[i].getDescription()
             << setw(14) << stock[i]
             << setw(14) << reservedStock[i]
             << setw(14) << available;

        if (available > 0)
            cout << "Available for new orders\n";
        else
            cout << "Out of stock\n";
    }

    cout << "--------------------------------------------------------------------------\n";
    cout << "ATP = Total Stock - Reserved Stock\n";
    cout << "========== END OF ATP REPORT ==========\n";
}


void displayPendingPutAwayReport()
{
    if (receiptCount == 0)
    {
        cout << "\nNo goods receipt records available.\n";
        return;
    }

    bool found = false;

    cout << "\n========== PENDING PUT-AWAY REPORT ==========\n";

    cout << left
         << setw(15) << "Receipt ID"
         << setw(12) << "Item ID"
         << setw(15) << "Accepted"
         << setw(15) << "Put Away"
         << "Pending\n";

    cout << "----------------------------------------------------------------\n";

    for (int i = 0; i < receiptCount; i++)
    {
        int pending = receipts[i].acceptedQuantity -
                      receipts[i].putAwayQuantity;

        if (pending > 0)
        {
            cout << left
                 << setw(15) << receipts[i].receiptId
                 << setw(12) << receipts[i].itemId
                 << setw(15) << receipts[i].acceptedQuantity
                 << setw(15) << receipts[i].putAwayQuantity
                 << pending << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "All accepted goods have been put away.\n";

    cout << "----------------------------------------------------------------\n";
    cout << "========== END OF PENDING PUT-AWAY REPORT ==========\n";
}


void writeBinaryString(ofstream& file, const string& value)
{
    int length = (int)value.length();
    file.write((char*)&length, sizeof(length));
    file.write(value.c_str(), length);
}

bool readBinaryString(ifstream& file, string& value)
{
    int length;

    if (!file.read((char*)&length, sizeof(length)))
        return false;

    if (length < 0 || length > 10000)
        return false;

    value.resize(length);

    if (length > 0 &&
        !file.read(&value[0], length))
        return false;

    return true;
}

void manageBinaryPersistence()
{
    int choice;

    cout << "\n========== BINARY FILE PERSISTENCE ==========\n";
    cout << "1. Save Master Records to Binary File\n";
    cout << "2. Load Master Records from Binary File\n";

    choice = readNumber("Enter choice: ", 1);

    if (choice == 1)
    {
        saveDayOneData();

        ofstream file("warehouse_master.dat", ios::binary);

        if (!file)
        {
            cout << "Unable to create binary file.\n";
            return;
        }

        file.write((char*)&itemCount, sizeof(itemCount));

        for (int i = 0; i < itemCount; i++)
        {
            int id = items[i].getId();
            int reorder = items[i].getReorderLevel();

            file.write((char*)&id, sizeof(id));
            writeBinaryString(file, items[i].getDescription());
            writeBinaryString(file, items[i].getUnit());
            writeBinaryString(file, items[i].getBatch());
            file.write((char*)&reorder, sizeof(reorder));
            writeBinaryString(file, items[i].getStorage());

            file.write((char*)&stock[i], sizeof(stock[i]));
        }

        file.write((char*)&locationCount, sizeof(locationCount));

        for (int i = 0; i < locationCount; i++)
        {
            writeBinaryString(file, locations[i].locationId);
            writeBinaryString(file, locations[i].zone);
            writeBinaryString(file, locations[i].rack);
            writeBinaryString(file, locations[i].bin);

            file.write((char*)&locations[i].capacity,
                       sizeof(int));

            file.write((char*)&locations[i].usedCapacity,
                       sizeof(int));
        }

        file.write((char*)&supplierCount, sizeof(supplierCount));

        for (int i = 0; i < supplierCount; i++)
        {
            file.write((char*)&suppliers[i].supplierId,
                       sizeof(int));

            writeBinaryString(file, suppliers[i].name);
            writeBinaryString(file, suppliers[i].contact);
        }

        for (int i = 0; i < itemCount; i++)
        {
            for (int j = 0; j < locationCount; j++)
            {
                file.write((char*)&stockAtLocation[i][j],
                           sizeof(int));
            }
        }

        if (file.good())
            cout << "Master records saved in binary format successfully.\n";
        else
            cout << "Error while writing binary records.\n";
    }
    else if (choice == 2)
    {
        ifstream file("warehouse_master.dat", ios::binary);

        if (!file)
        {
            cout << "Binary backup file not found.\n";
            return;
        }

        int newItemCount, newLocationCount, newSupplierCount;

        if (!file.read((char*)&newItemCount, sizeof(int)) ||
            newItemCount < 0 || newItemCount > MAX_ITEMS)
        {
            cout << "Invalid binary item data.\n";
            return;
        }

        for (int i = 0; i < newItemCount; i++)
        {
            int id, reorder, quantity;
            string description, unit, batch, storage;

            if (!file.read((char*)&id, sizeof(int)) ||
                !readBinaryString(file, description) ||
                !readBinaryString(file, unit) ||
                !readBinaryString(file, batch) ||
                !file.read((char*)&reorder, sizeof(int)) ||
                !readBinaryString(file, storage) ||
                !file.read((char*)&quantity, sizeof(int)))
            {
                cout << "Incomplete binary item data.\n";
                return;
            }

            items[i] = Item(id, description, unit,
                            batch, reorder, storage);

            stock[i] = quantity;
        }

        if (!file.read((char*)&newLocationCount, sizeof(int)) ||
            newLocationCount < 0 ||
            newLocationCount > MAX_LOCATIONS)
        {
            cout << "Invalid location data.\n";
            return;
        }

        for (int i = 0; i < newLocationCount; i++)
        {
            if (!readBinaryString(file, locations[i].locationId) ||
                !readBinaryString(file, locations[i].zone) ||
                !readBinaryString(file, locations[i].rack) ||
                !readBinaryString(file, locations[i].bin) ||
                !file.read((char*)&locations[i].capacity, sizeof(int)) ||
                !file.read((char*)&locations[i].usedCapacity, sizeof(int)))
            {
                cout << "Incomplete location data.\n";
                return;
            }
        }

        if (!file.read((char*)&newSupplierCount, sizeof(int)) ||
            newSupplierCount < 0 ||
            newSupplierCount > MAX_SUPPLIERS)
        {
            cout << "Invalid supplier data.\n";
            return;
        }

        for (int i = 0; i < newSupplierCount; i++)
        {
            if (!file.read((char*)&suppliers[i].supplierId, sizeof(int)) ||
                !readBinaryString(file, suppliers[i].name) ||
                !readBinaryString(file, suppliers[i].contact))
            {
                cout << "Incomplete supplier data.\n";
                return;
            }
        }

        for (int i = 0; i < newItemCount; i++)
        {
            for (int j = 0; j < newLocationCount; j++)
            {
                if (!file.read((char*)&stockAtLocation[i][j],
                               sizeof(int)))
                {
                    cout << "Incomplete location stock data.\n";
                    return;
                }
            }
        }

        itemCount = newItemCount;
        locationCount = newLocationCount;
        supplierCount = newSupplierCount;

        cout << "Master records restored from binary file.\n";
    }
}


// Main function.
int main()
{
    loadDayOneData();
    loadDayTwoData();
    loadDayThreeData();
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
                saveDayThreeData();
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
            
            case 15:
                createDispatchOrder();
                saveDayThreeData();
                break;

            case 16:
                createPickingList();
                saveDayThreeData();
                break;

            case 17:
                packOrder();
                saveDayThreeData();
                break;

            case 18:
                dispatchOrder();
                saveDayThreeData();
                break;

            case 19:
                cancelOrder();
                saveDayThreeData();
                break;

            case 20:
                displayDispatchOrders();
                break;
            
            case 21:
                displayInventoryReport();
                break;

            case 22:
                transferStock();
                break;

            case 23:
                displayStockTransferHistory();
                break;

            case 24:
                displayLocationUtilizationReport();
                break;

            case 25:
                displayLowStockReport();
                break;

            case 26:
                displayPendingPickingReport();
                break;

            case 27:
                displayDispatchStatusReport();
                break;

            case 28:
                displayDamagedStockReport();
                break;

            case 29:
                displayStockMovementSummary();
                break;

            case 30:
                displayStockLedgerReport();
                break;

            case 31:
                displayATPReport();
                break;

            case 32:
                displayPendingPutAwayReport();
                break;

            case 33:
                manageDataBackup();
                break;
            
            case 34:
                manageBinaryPersistence();
                break;

            case 35:
                manageTransactionBinaryFiles();
                break;

            case 36:
                manageStockMovementBinary();
                break;

            case 37:
                displayTemplateInventoryAnalysis();
                break;

            case 38:
                performSTLInventoryAnalysis();
                break;

            case 39:
                performSTLContainerAnalysis();
                break;

            case 40:
                performWarehouseQueueAnalysis();
                break;

            case 41:
                performExceptionHandlingDemo();
                break;

            case 42:
                performWarehousePolymorphism();
                break;

            case 42:
                performWarehousePolymorphism();
                break;

            case 43:
                performItemOperatorOverloading();
                break;

            case 0:
                saveDayOneData();
                saveDayTwoData();
                saveDayThreeData();
                cout << "Program closed. Thank you!\n";
                break;

            default:
                cout << "Invalid menu option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}

