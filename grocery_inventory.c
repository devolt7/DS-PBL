/*
 * =====================================================================
 * GROCERY STORE INVENTORY MANAGEMENT SYSTEM
 * =====================================================================
 * This program implements a real-time inventory management system using:
 * - HashMap (for fast product lookup by ID)
 * - Linked List (for collision handling in HashMap & sales history)
 * - File Handling (persistent storage)
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_TABLE_SIZE 100
#define MAX_NAME_LENGTH 50
#define INVENTORY_FILE "inventory.txt"
#define SALES_FILE "sales.txt"

// =====================================================================
// STRUCTURE DEFINITIONS
// =====================================================================

/* Product structure with chaining for HashMap collision handling */
typedef struct Product {
    int id;
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
    struct Product *next;  // For linked list (chaining)
} Product;

/* Sales history node */
typedef struct Sale {
    int productId;
    char productName[MAX_NAME_LENGTH];
    int quantitySold;
    float totalAmount;
    struct Sale *next;
} Sale;

/* Global variables */
Product *hashTable[HASH_TABLE_SIZE];  // HashMap for products
Sale *salesHead = NULL;                // Head of sales history linked list

// =====================================================================
// HASH FUNCTION
// =====================================================================

/*
 * Simple hash function using modulo operation
 * Returns: Index in hash table (0 to HASH_TABLE_SIZE-1)
 */
int hashFunction(int id) {
    return id % HASH_TABLE_SIZE;
}

// =====================================================================
// PRODUCT MANAGEMENT FUNCTIONS
// =====================================================================

/*
 * Initialize hash table with NULL values
 */
void initializeHashTable() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
}

/*
 * Add a new product to the inventory
 * Uses HashMap with chaining for collision resolution
 */
void addProduct() {
    Product *newProduct = (Product *)malloc(sizeof(Product));
    
    if (newProduct == NULL) {
        printf("\n❌ Memory allocation failed!\n");
        return;
    }
    
    printf("\n--- Add New Product ---\n");
    printf("Enter Product ID: ");
    scanf("%d", &newProduct->id);
    
    // Check if product ID already exists
    int index = hashFunction(newProduct->id);
    Product *temp = hashTable[index];
    while (temp != NULL) {
        if (temp->id == newProduct->id) {
            printf("\n❌ Product with ID %d already exists!\n", newProduct->id);
            free(newProduct);
            return;
        }
        temp = temp->next;
    }
    
    printf("Enter Product Name: ");
    scanf(" %[^\n]", newProduct->name);
    printf("Enter Quantity: ");
    scanf("%d", &newProduct->quantity);
    printf("Enter Price: ");
    scanf("%f", &newProduct->price);
    
    // Insert at the beginning of the chain (collision handling)
    newProduct->next = hashTable[index];
    hashTable[index] = newProduct;
    
    printf("\n✅ Product added successfully!\n");
}

/*
 * Search for a product by ID
 * Returns: Pointer to product if found, NULL otherwise
 */
Product* searchProductById(int id) {
    int index = hashFunction(id);
    Product *temp = hashTable[index];
    
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    
    return NULL;
}

/*
 * Search and display product details
 */
void searchProduct() {
    int id;
    printf("\n--- Search Product ---\n");
    printf("Enter Product ID: ");
    scanf("%d", &id);
    
    Product *product = searchProductById(id);
    
    if (product != NULL) {
        printf("\n✅ Product Found:\n");
        printf("┌─────────────────────────────────────────────┐\n");
        printf("│ ID       : %-30d │\n", product->id);
        printf("│ Name     : %-30s │\n", product->name);
        printf("│ Quantity : %-30d │\n", product->quantity);
        printf("│ Price    : $%-29.2f │\n", product->price);
        printf("└─────────────────────────────────────────────┘\n");
    } else {
        printf("\n❌ Product not found!\n");
    }
}

/*
 * Update product quantity or price
 */
void updateProduct() {
    int id, choice;
    printf("\n--- Update Product ---\n");
    printf("Enter Product ID: ");
    scanf("%d", &id);
    
    Product *product = searchProductById(id);
    
    if (product == NULL) {
        printf("\n❌ Product not found!\n");
        return;
    }
    
    printf("\nCurrent Details:\n");
    printf("Name: %s | Quantity: %d | Price: $%.2f\n", 
           product->name, product->quantity, product->price);
    
    printf("\nWhat would you like to update?\n");
    printf("1. Quantity\n");
    printf("2. Price\n");
    printf("3. Both\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            printf("Enter new Quantity: ");
            scanf("%d", &product->quantity);
            break;
        case 2:
            printf("Enter new Price: ");
            scanf("%f", &product->price);
            break;
        case 3:
            printf("Enter new Quantity: ");
            scanf("%d", &product->quantity);
            printf("Enter new Price: ");
            scanf("%f", &product->price);
            break;
        default:
            printf("❌ Invalid choice!\n");
            return;
    }
    
    printf("\n✅ Product updated successfully!\n");
}

/*
 * Delete a product from inventory
 */
void deleteProduct() {
    int id;
    printf("\n--- Delete Product ---\n");
    printf("Enter Product ID: ");
    scanf("%d", &id);
    
    int index = hashFunction(id);
    Product *temp = hashTable[index];
    Product *prev = NULL;
    
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    
    if (temp == NULL) {
        printf("\n❌ Product not found!\n");
        return;
    }
    
    if (prev == NULL) {
        hashTable[index] = temp->next;
    } else {
        prev->next = temp->next;
    }
    
    printf("\n✅ Product '%s' (ID: %d) deleted successfully!\n", temp->name, temp->id);
    free(temp);
}

/*
 * Display all products in inventory
 */
void displayInventory() {
    int count = 0;
    
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    GROCERY STORE INVENTORY                           ║\n");
    printf("╠════════╦══════════════════════╦══════════╦═══════════╦═══════════════╣\n");
    printf("║   ID   ║       Name           ║ Quantity ║   Price   ║     Value     ║\n");
    printf("╠════════╬══════════════════════╬══════════╬═══════════╬═══════════════╣\n");
    
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Product *temp = hashTable[i];
        while (temp != NULL) {
            printf("║ %-6d ║ %-20s ║ %-8d ║ $%-8.2f ║ $%-12.2f ║\n",
                   temp->id, temp->name, temp->quantity, 
                   temp->price, temp->quantity * temp->price);
            count++;
            temp = temp->next;
        }
    }
    
    printf("╚════════╩══════════════════════╩══════════╩═══════════╩═══════════════╝\n");
    printf("Total Products: %d\n", count);
}

// =====================================================================
// SALES MANAGEMENT FUNCTIONS (LINKED LIST)
// =====================================================================

/*
 * Record a sale and update inventory
 * Adds sale to linked list for history tracking
 */
void recordSale() {
    int id, quantitySold;
    
    printf("\n--- Record Sale ---\n");
    printf("Enter Product ID: ");
    scanf("%d", &id);
    
    Product *product = searchProductById(id);
    
    if (product == NULL) {
        printf("\n❌ Product not found!\n");
        return;
    }
    
    printf("Product: %s (Available: %d)\n", product->name, product->quantity);
    printf("Enter quantity to sell: ");
    scanf("%d", &quantitySold);
    
    if (quantitySold <= 0) {
        printf("\n❌ Invalid quantity!\n");
        return;
    }
    
    if (quantitySold > product->quantity) {
        printf("\n❌ Insufficient stock! Available: %d\n", product->quantity);
        return;
    }
    
    // Create new sale node
    Sale *newSale = (Sale *)malloc(sizeof(Sale));
    if (newSale == NULL) {
        printf("\n❌ Memory allocation failed!\n");
        return;
    }
    
    newSale->productId = id;
    strcpy(newSale->productName, product->name);
    newSale->quantitySold = quantitySold;
    newSale->totalAmount = quantitySold * product->price;
    
    // Insert at beginning of sales list
    newSale->next = salesHead;
    salesHead = newSale;
    
    // Update inventory
    product->quantity -= quantitySold;
    
    printf("\n✅ Sale recorded successfully!\n");
    printf("   Total Amount: $%.2f\n", newSale->totalAmount);
    printf("   Remaining Stock: %d\n", product->quantity);
}

/*
 * Display all sales history
 */
void showSalesHistory() {
    if (salesHead == NULL) {
        printf("\n📋 No sales recorded yet.\n");
        return;
    }
    
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                         SALES HISTORY                                ║\n");
    printf("╠════════╦══════════════════════╦══════════════╦═══════════════════════╣\n");
    printf("║   ID   ║    Product Name      ║ Qty Sold     ║    Total Amount       ║\n");
    printf("╠════════╬══════════════════════╬══════════════╬═══════════════════════╣\n");
    
    Sale *temp = salesHead;
    float totalRevenue = 0;
    int count = 0;
    
    while (temp != NULL) {
        printf("║ %-6d ║ %-20s ║ %-12d ║ $%-20.2f ║\n",
               temp->productId, temp->productName, 
               temp->quantitySold, temp->totalAmount);
        totalRevenue += temp->totalAmount;
        count++;
        temp = temp->next;
    }
    
    printf("╚════════╩══════════════════════╩══════════════╩═══════════════════════╝\n");
    printf("Total Sales: %d | Total Revenue: $%.2f\n", count, totalRevenue);
}

// =====================================================================
// FILE HANDLING FUNCTIONS
// =====================================================================

/*
 * Save inventory to file
 */
void saveInventoryToFile() {
    FILE *file = fopen(INVENTORY_FILE, "w");
    
    if (file == NULL) {
        printf("\n❌ Error opening file for writing!\n");
        return;
    }
    
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Product *temp = hashTable[i];
        while (temp != NULL) {
            fprintf(file, "%d,%s,%d,%.2f\n", 
                    temp->id, temp->name, temp->quantity, temp->price);
            temp = temp->next;
        }
    }
    
    fclose(file);
    printf("\n💾 Inventory saved to file successfully!\n");
}

/*
 * Load inventory from file
 */
void loadInventoryFromFile() {
    FILE *file = fopen(INVENTORY_FILE, "r");
    
    if (file == NULL) {
        printf("\n📂 No previous inventory file found. Starting fresh.\n");
        return;
    }
    
    Product *newProduct;
    int count = 0;
    
    while (!feof(file)) {
        newProduct = (Product *)malloc(sizeof(Product));
        if (newProduct == NULL) {
            printf("\n❌ Memory allocation failed!\n");
            break;
        }
        
        if (fscanf(file, "%d,%49[^,],%d,%f\n", 
                   &newProduct->id, newProduct->name, 
                   &newProduct->quantity, &newProduct->price) == 4) {
            
            int index = hashFunction(newProduct->id);
            newProduct->next = hashTable[index];
            hashTable[index] = newProduct;
            count++;
        } else {
            free(newProduct);
            break;
        }
    }
    
    fclose(file);
    printf("\n✅ Loaded %d products from file.\n", count);
}

/*
 * Save sales history to file
 */
void saveSalesToFile() {
    FILE *file = fopen(SALES_FILE, "w");
    
    if (file == NULL) {
        printf("\n❌ Error opening sales file for writing!\n");
        return;
    }
    
    Sale *temp = salesHead;
    while (temp != NULL) {
        fprintf(file, "%d,%s,%d,%.2f\n",
                temp->productId, temp->productName,
                temp->quantitySold, temp->totalAmount);
        temp = temp->next;
    }
    
    fclose(file);
}

/*
 * Load sales history from file
 */
void loadSalesFromFile() {
    FILE *file = fopen(SALES_FILE, "r");
    
    if (file == NULL) {
        return;  // No previous sales
    }
    
    Sale *newSale;
    
    while (!feof(file)) {
        newSale = (Sale *)malloc(sizeof(Sale));
        if (newSale == NULL) {
            break;
        }
        
        if (fscanf(file, "%d,%49[^,],%d,%f\n",
                   &newSale->productId, newSale->productName,
                   &newSale->quantitySold, &newSale->totalAmount) == 4) {
            
            newSale->next = salesHead;
            salesHead = newSale;
        } else {
            free(newSale);
            break;
        }
    }
    
    fclose(file);
}

// =====================================================================
// CLEANUP FUNCTIONS
// =====================================================================

/*
 * Free all allocated memory before exit
 */
void cleanup() {
    // Free hash table
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Product *temp = hashTable[i];
        while (temp != NULL) {
            Product *toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
    
    // Free sales list
    Sale *saleTemp = salesHead;
    while (saleTemp != NULL) {
        Sale *toDelete = saleTemp;
        saleTemp = saleTemp->next;
        free(toDelete);
    }
}

// =====================================================================
// MENU & MAIN FUNCTION
// =====================================================================

/*
 * Display main menu
 */
void displayMenu() {
    printf("\n╔══════════════════════════════════════════════════════════════╗\n");
    printf("║       GROCERY STORE INVENTORY MANAGEMENT SYSTEM              ║\n");
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  1. Add Product                                              ║\n");
    printf("║  2. Delete Product                                           ║\n");
    printf("║  3. Update Product                                           ║\n");
    printf("║  4. Search Product                                           ║\n");
    printf("║  5. Display Inventory                                        ║\n");
    printf("║  6. Record Sale                                              ║\n");
    printf("║  7. Show Sales History                                       ║\n");
    printf("║  8. Save & Exit                                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    printf("Enter your choice: ");
}

/*
 * Main function - program entry point
 */
int main() {
    int choice;
    
    // Initialize system
    initializeHashTable();
    loadInventoryFromFile();
    loadSalesFromFile();
    
    printf("\n🏪 Welcome to Grocery Store Inventory Management System!\n");
    
    // Main program loop
    while (1) {
        displayMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("\n❌ Invalid input! Please enter a number.\n");
            while (getchar() != '\n');  // Clear input buffer
            continue;
        }
        
        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                deleteProduct();
                break;
            case 3:
                updateProduct();
                break;
            case 4:
                searchProduct();
                break;
            case 5:
                displayInventory();
                break;
            case 6:
                recordSale();
                break;
            case 7:
                showSalesHistory();
                break;
            case 8:
                saveInventoryToFile();
                saveSalesToFile();
                cleanup();
                printf("\n👋 Thank you for using the system. Goodbye!\n\n");
                return 0;
            default:
                printf("\n❌ Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}
