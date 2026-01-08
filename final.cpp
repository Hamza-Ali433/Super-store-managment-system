// ===============================================================================================================

//                                       SUPERMARKET MANAGEMENT SYSTEM

// ===============================================================================================================


#include <iostream>
#include <fstream>   
#include <string>
#include <iomanip>
#include <sstream>   /* Required for string stream parsing*/

using namespace std;
   
// Declaring Constant values
const int MAX_PRODUCTS = 100;
const int MAX_CART_SIZE = 50;
const string INVENTORY_FILE = "inventory.txt"; // The data file

// Data Structures for easy handling of multiple variables for managing products
struct Product {
    int id;
    string name;
    double price;
    int stock;
};

// For easy handling of cart items 
struct CartItem { 
    int productID;
    int quantity;
};

// Global Variables
Product inventory[MAX_PRODUCTS];
int productCount = 0;

// Function Prototypes 
void initializeInventory();    // Makes an inventory in the file
void saveInventoryToFile();    // Saves the edited inventory to the file
void loadInventoryFromFile();  // Loads the recently saved inventory from file
void showMainMenu();           // Displays the main menu 
void adminPanel();             // The admin end of the program
void userPanel();              // The user end of the program
void displayInventory();       // Prints the inventory when dedicated key is input
int findProductIndex(int id);  // To find the desired product index

// Admin Functions
void addNewProduct();          // Adds a new product with a unique id
void restockProduct();         // For restocking the inventory

// User Functions
void displayCart(const CartItem cart[], int cartSize);   // Displays cart
void checkout(CartItem cart[], int &cartSize);           //Checkout

// Main Execution
int main() {
    loadInventoryFromFile(); // Loads data at startup
    
    int choice;
    do {
        showMainMenu();
        cout << "Enter your choice: ";
        if (!(cin >> choice)) { 
            cin.clear();
            cin.ignore(1000, '\n'); 
            choice = 0;
        }

        switch (choice) {
            case 1:
                adminPanel();
                saveInventoryToFile(); // Save after admin changes
                break;
            case 2:
                userPanel();
                saveInventoryToFile(); // Save after user checkout (stock changes)
                break;
            case 3:
                saveInventoryToFile(); // Final save before exiting
                cout << "Inventory saved. Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 3);

    return 0;
}

// ----------------------------------------------------------------
//                         FILE HANDLING
// ----------------------------------------------------------------

/**
 * Saves the current inventory array contents to the INVENTORY_FILE.
 * Format: ID,Name,Price,Stock (1 product per line.)
 */
void saveInventoryToFile() {
    ofstream outFile(INVENTORY_FILE);
    if (outFile.is_open()) {
        for (int i = 0; i < productCount; i++) {
            outFile << inventory[i].id << ","
                    << inventory[i].name << ","
                    << inventory[i].price << ","
                    << inventory[i].stock << "\n";
        }
        outFile.close();
        cout << "Inventory successfully saved to file.\n";
    } else {
        cout<< "ERROR: Unable to open file for saving.\n";
    }
}

/**
 * Loads inventory data from the INVENTORY_FILE at startup.
 * If the file doesn't exist or is empty, it calls initializeInventory().
 */
void loadInventoryFromFile() {
    ifstream inFile(INVENTORY_FILE);   // Read from the file
    productCount = 0;
    
    if (!inFile.is_open()) {
        cout << "Inventory file not found or failed to open. Initializing default inventory...\n";
        initializeInventory();
        saveInventoryToFile(); // Save the newly created default data
        return;
    }

    string line;
    while (getline(inFile, line) && productCount < MAX_PRODUCTS) {
        stringstream ss(line);
        string segment;
        
        // Use getline with ',' delimiter to parse CSV data
        if (getline(ss, segment, ',')) {
            inventory[productCount].id = stoi(segment);
        } else continue;
        
        if (getline(ss, inventory[productCount].name, ',')) {
            // Name is read
        } else continue;
        
        if (getline(ss, segment, ',')) {
            inventory[productCount].price = stod(segment);
        } else continue;
        
        if (getline(ss, segment, '\n')) { // Read rest of the line (stock)
            inventory[productCount].stock = stoi(segment);
        } else continue;
        
        productCount++;
    }
    inFile.close();
    cout << "Loaded " << productCount << " products from file.\n";

    if (productCount == 0) {
        cout << "File was empty. Initializing default inventory...\n";
        initializeInventory();
    }
}


// ----------------------------------------------------------------
//                      CORE & SETUP FUNCTIONS
// ----------------------------------------------------------------

// Initial dummy data only used if the file doesn't exist or is empty
void initializeInventory() {
    inventory[0] = {1, "Apple", 0.50, 100};
    inventory[1] = {2, "Bread", 2.50, 50};
    inventory[2] = {3, "Milk", 3.20, 40};
    productCount = 3;
}

void showMainMenu() {
    cout << "\n====================================\n";
    cout << "      GROCERY STORE SYSTEM\n";
    cout << "====================================\n";
    cout << "1. Administrator Login\n";
    cout << "2. Customer / User Mode\n";
    cout << "3. Exit (Save & Exit)\n";
    cout << "====================================\n";
}

int findProductIndex(int id) {
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            return i;
        }
    }
    return -1; // Not found
}

void displayInventory() {
    cout << "\n--- CURRENT INVENTORY ---\n";
    cout << left << setw(10) << "ID" 
         << setw(20) << "Name" 
         << setw(10) << "Price" 
         << setw(10) << "Stock" << endl;
    cout << "--------------------------------------------------\n";
    
    for (int i = 0; i < productCount; i++) {
        cout << left << setw(10) << inventory[i].id 
             << setw(20) << inventory[i].name 
             << "$" << fixed << setprecision(2) << setw(9) << inventory[i].price 
             << setw(10) << inventory[i].stock << endl;
    }
    cout << "--------------------------------------------------\n";
}

// ----------------------------------------------------------------
//                         ADMIN SECTION 
// ----------------------------------------------------------------

void adminPanel() {
    string password;
    cout << "Enter Admin Password: ";
    cin >> password;

    if (password != "admin123") {
        cout << "Access Denied!\n";
        return;
    }

    int choice;
    do {
        cout << "\n[ADMIN MENU]\n";
        cout << "1. View Inventory\n";
        cout << "2. Add New Product\n";
        cout << "3. Restock Existing Product\n";
        cout << "4. Logout\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: displayInventory(); break;
            case 2: addNewProduct(); break;
            case 3: restockProduct(); break;
            case 4: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);
}

void addNewProduct() {
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory full! Cannot add more items.\n";
        return;
    }
    
    Product p;
    cout << "Enter Product ID: ";
    if (!(cin >> p.id)) { cin.clear(); cin.ignore(1000, '\n'); return; }
    
    if (findProductIndex(p.id) != -1) {
        cout << "Error: Product ID already exists.\n";
        return;
    }

    cout << "Enter Name (use underscore for spaces, e.g., Green_Apple): ";
    cin >> p.name;
    cout << "Enter Price: ";
    if (!(cin >> p.price)) { cin.clear(); cin.ignore(1000, '\n'); return; }
    cout << "Enter Initial Stock: ";
    if (!(cin >> p.stock)) { cin.clear(); cin.ignore(1000, '\n'); return; }

    inventory[productCount] = p;
    productCount++;
    cout << "Product added successfully!\n";
}

void restockProduct() {
    displayInventory();
    int id, qty;
    cout << "Enter Product ID to restock: ";
    if (!(cin >> id)) { cin.clear(); cin.ignore(1000, '\n'); return; }
    
    int index = findProductIndex(id);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter quantity to add: ";
    if (!(cin >> qty)) { cin.clear(); cin.ignore(1000, '\n'); return; }

    if (qty > 0) {
        inventory[index].stock += qty;
        cout << "Stock updated! New stock of " << inventory[index].name << ": " << inventory[index].stock << endl;
    } else {
        cout << "Invalid quantity.\n";
    }
}

// ----------------------------------------------------------------
//                         USER SECTION 
// ----------------------------------------------------------------

void userPanel() {
    CartItem cart[MAX_CART_SIZE];
    int cartSize = 0;
    int choice;

    do {
        cout << "\n[CUSTOMER MENU]\n";
        cout << "1. View Products\n";
        cout << "2. Add to Cart\n";
        cout << "3. View Cart\n";
        cout << "4. Checkout\n";
        cout << "5. Return to Main Menu\n";
        cout << "Choice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); choice = 0; }

        switch(choice) {
            case 1: 
                displayInventory(); 
                break;
            case 2: {
                int id, qty;
                displayInventory();
                cout << "Enter Product ID to buy: ";
                if (!(cin >> id)) { cout << "Invalid input.\n"; break; }
                int index = findProductIndex(id);
                
                if (index == -1) {
                    cout << "Invalid Product ID.\n";
                } else {
                    cout << "Enter Quantity: ";
                    if (!(cin >> qty)) { cout << "Invalid input.\n"; break; }
                    if (qty <= 0) {
                        cout << "Quantity must be positive.\n";
                    } else if (qty > inventory[index].stock) {
                        cout << "Sorry, only " << inventory[index].stock << " left in stock.\n";
                    } else {
                        /* Check if item is already in cart to consolidate */
                        bool foundInCart = false;
                        for(int i = 0; i < cartSize; ++i) {
                            if (cart[i].productID == id) {
                                cart[i].quantity += qty;
                                foundInCart = true;
                                break;
                            }
                        }
                        
                        if (!foundInCart && cartSize < MAX_CART_SIZE) {
                            cart[cartSize].productID = id;
                            cart[cartSize].quantity = qty;
                            cartSize++;
                        } else if (!foundInCart) {
                            cout << "Cart is full, cannot add more unique items.\n";
                            break;
                        }
                        cout << "Added to cart!\n";
                    }
                }
                break;
            }
            case 3: 
                displayCart(cart, cartSize); 
                break;
            case 4: 
                checkout(cart, cartSize); 
                // Force exit after checkout
                if (cartSize == 0) return; 
                break;
            case 5: 
                cout << "Returning to Main Menu...\n"; 
                break;
            default: 
                cout << "Invalid choice.\n";
        }
    } while (choice != 5);
}

void displayCart(const CartItem cart[], int cartSize) {
    if (cartSize == 0) {
        cout << "Your cart is empty.\n";
        return;
    }

    cout << "\n--- YOUR CART ---\n";
    cout << left << setw(20) << "Name" << setw(10) << "Qty" << setw(10) << "Subtotal" << endl;
    
    double grandTotal = 0;

    for (int i = 0; i < cartSize; i++) {
        int idx = findProductIndex(cart[i].productID);
        if (idx != -1) {
            double cost = inventory[idx].price * cart[i].quantity;
            grandTotal += cost;
            cout << left << setw(20) << inventory[idx].name 
                 << setw(10) << cart[i].quantity 
                 << "$" << fixed << setprecision(2) << cost << endl;
        }
    }
    cout << "-----------------------------------\n";
    cout << "Total Estimate: $" << grandTotal << endl;
}

void checkout(CartItem cart[], int &cartSize) {
    if (cartSize == 0) {
        cout << "Cart is empty. Cannot checkout.\n";
        return;
    }

    double total = 0;
    cout << "\n--- CHECKOUT RECEIPT ---\n";
    
    for (int i = 0; i < cartSize; i++) {
        int idx = findProductIndex(cart[i].productID);
        if (idx != -1) {
            // Verify stock one last time (critical for persistence)
            if (inventory[idx].stock >= cart[i].quantity) {
                double cost = inventory[idx].price * cart[i].quantity;
                total += cost;
                
                // PERMANENTLY REDUCE INVENTORY STOCK
                inventory[idx].stock -= cart[i].quantity;
                
                cout << inventory[idx].name << " x " << cart[i].quantity 
                     << " = $" << fixed << setprecision(2) << cost << endl;
            } else {
                cout << inventory[idx].name 
                     << ": Stock reduced by someone else. Removing from bill.\n";
            }
        }
    }
    
    cout << "------------------------\n";
    cout << "GRAND TOTAL: $" << fixed << setprecision(2) << total << endl;
    cout << "Thank you for shopping!\n \a";
    
    
    cartSize = 0; //Clear the cart
}