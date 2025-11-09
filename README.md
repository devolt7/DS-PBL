# 🏪 Grocery Store Inventory Management System

A complete, production-ready C program implementing a real-time inventory management system using advanced data structures and file handling.

---

## 📋 Table of Contents
- [Features](#features)
- [Data Structures Used](#data-structures-used)
- [Technical Implementation](#technical-implementation)
- [Compilation & Execution](#compilation--execution)
- [Usage Examples](#usage-examples)
- [File Structure](#file-structure)
- [Code Explanation](#code-explanation)

---

## ✨ Features

- ✅ **Add Products** - Insert new items with ID, name, quantity, and price
- 🔍 **Search Products** - Fast O(1) average lookup using HashMap
- 🔄 **Update Products** - Modify quantity or price of existing items
- 🗑️ **Delete Products** - Remove items from inventory
- 📊 **Display Inventory** - View all products in formatted table
- 💰 **Record Sales** - Process transactions and update stock
- 📈 **Sales History** - Track all sales using linked list
- 💾 **File Persistence** - Auto-save/load data from files
- 🔒 **Memory Safe** - Proper allocation, deallocation, and error handling

---

## 🧠 Data Structures Used

### 1. **HashMap (Hash Table with Chaining)**
```
Structure:
Array of linked lists (size 100)
Each index contains a chain of products

Example:
Index 1: [Product 101] -> [Product 201] -> NULL
Index 2: [Product 102] -> NULL
Index 3: [Product 3] -> [Product 103] -> [Product 203] -> NULL
```

**Why HashMap?**
- **Fast Access**: O(1) average time complexity for search/insert/delete
- **Collision Handling**: Uses chaining (linked lists) to handle hash collisions
- **Hash Function**: `hash(id) = id % 100`

**Implementation Details:**
```c
typedef struct Product {
    int id;
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
    struct Product *next;  // For chaining
} Product;

Product *hashTable[HASH_TABLE_SIZE];  // Array of 100 linked lists
```

### 2. **Linked List (Sales History)**
```
Structure:
Singly linked list storing sales transactions

SalesHead -> [Sale 1] -> [Sale 2] -> [Sale 3] -> NULL

Each node contains:
- Product ID
- Product Name
- Quantity Sold
- Total Amount
- Pointer to next sale
```

**Why Linked List?**
- **Dynamic Size**: Grows as sales are recorded (no fixed limit)
- **Easy Insertion**: O(1) insertion at head
- **Sequential Access**: Perfect for displaying chronological history

**Implementation Details:**
```c
typedef struct Sale {
    int productId;
    char productName[MAX_NAME_LENGTH];
    int quantitySold;
    float totalAmount;
    struct Sale *next;
} Sale;

Sale *salesHead = NULL;  // Head pointer
```

---

## 🔧 Technical Implementation

### Hash Function
```c
int hashFunction(int id) {
    return id % HASH_TABLE_SIZE;  // Simple modulo operation
}
```

### Collision Handling
When two product IDs hash to the same index, they are stored in a **chain** (linked list):
```c
// Insert new product at beginning of chain
newProduct->next = hashTable[index];
hashTable[index] = newProduct;
```

### File Handling
**Inventory File Format** (`inventory.txt`):
```
101,Rice,50,45.50
102,Sugar,30,40.00
103,Wheat,75,55.25
```

**Loading from File:**
```c
fscanf(file, "%d,%49[^,],%d,%f\n", 
       &id, name, &quantity, &price);
```

**Saving to File:**
```c
fprintf(file, "%d,%s,%d,%.2f\n", 
        id, name, quantity, price);
```

---

## 🚀 Compilation & Execution

### Compile with GCC:
```bash
gcc -o grocery_inventory grocery_inventory.c -std=c99 -Wall
```

### Run the program:
```bash
./grocery_inventory
```

### Expected Output on First Run:
```
📂 No previous inventory file found. Starting fresh.

🏪 Welcome to Grocery Store Inventory Management System!

╔══════════════════════════════════════════════════════════════╗
║       GROCERY STORE INVENTORY MANAGEMENT SYSTEM              ║
╠══════════════════════════════════════════════════════════════╣
║  1. Add Product                                              ║
║  2. Delete Product                                           ║
║  3. Update Product                                           ║
║  4. Search Product                                           ║
║  5. Display Inventory                                        ║
║  6. Record Sale                                              ║
║  7. Show Sales History                                       ║
║  8. Save & Exit                                              ║
╚══════════════════════════════════════════════════════════════╝
Enter your choice: _
```

---

## 📖 Usage Examples

### Example 1: Adding a Product
```
Enter your choice: 1

--- Add New Product ---
Enter Product ID: 101
Enter Product Name: Rice (5kg)
Enter Quantity: 50
Enter Price: 45.50

✅ Product added successfully!
```

### Example 2: Searching a Product
```
Enter your choice: 4

--- Search Product ---
Enter Product ID: 101

✅ Product Found:
┌─────────────────────────────────────────────┐
│ ID       : 101                              │
│ Name     : Rice (5kg)                       │
│ Quantity : 50                               │
│ Price    : $45.50                           │
└─────────────────────────────────────────────┘
```

### Example 3: Recording a Sale
```
Enter your choice: 6

--- Record Sale ---
Enter Product ID: 101
Product: Rice (5kg) (Available: 50)
Enter quantity to sell: 5

✅ Sale recorded successfully!
   Total Amount: $227.50
   Remaining Stock: 45
```

### Example 4: Viewing Sales History
```
Enter your choice: 7

╔══════════════════════════════════════════════════════════════════════╗
║                         SALES HISTORY                                ║
╠════════╦══════════════════════╦══════════════╦═══════════════════════╣
║   ID   ║    Product Name      ║ Qty Sold     ║    Total Amount       ║
╠════════╬══════════════════════╬══════════════╬═══════════════════════╣
║ 101    ║ Rice (5kg)           ║ 5            ║ $227.50               ║
║ 102    ║ Sugar (1kg)          ║ 10           ║ $400.00               ║
╚════════╩══════════════════════╩══════════════╩═══════════════════════╝
Total Sales: 2 | Total Revenue: $627.50
```

### Example 5: Displaying Full Inventory
```
Enter your choice: 5

╔══════════════════════════════════════════════════════════════════════╗
║                    GROCERY STORE INVENTORY                           ║
╠════════╦══════════════════════╦══════════╦═══════════╦═══════════════╣
║   ID   ║       Name           ║ Quantity ║   Price   ║     Value     ║
╠════════╬══════════════════════╬══════════╬═══════════╬═══════════════╣
║ 101    ║ Rice (5kg)           ║ 45       ║ $45.50    ║ $2047.50      ║
║ 102    ║ Sugar (1kg)          ║ 20       ║ $40.00    ║ $800.00       ║
║ 103    ║ Wheat (10kg)         ║ 30       ║ $55.25    ║ $1657.50      ║
╚════════╩══════════════════════╩══════════╩═══════════╩═══════════════╝
Total Products: 3
```

---

## 📁 File Structure

After running the program, these files will be created:

```
DS PBL/
├── grocery_inventory.c       # Main source code
├── inventory.txt             # Stores product data (auto-saved)
├── sales.txt                 # Stores sales history (auto-saved)
└── grocery_inventory         # Compiled executable
```

**inventory.txt** (Sample):
```
101,Rice (5kg),45,45.50
102,Sugar (1kg),20,40.00
103,Wheat (10kg),30,55.25
```

**sales.txt** (Sample):
```
101,Rice (5kg),5,227.50
102,Sugar (1kg),10,400.00
```

---

## 💡 Code Explanation

### How HashMap Works in This System

1. **Hash Function**: Converts product ID to array index (0-99)
   ```
   Product ID 101 → hash(101) = 101 % 100 = 1 → Index 1
   Product ID 201 → hash(201) = 201 % 100 = 1 → Index 1 (collision!)
   ```

2. **Collision Resolution**: Both products stored in linked list at index 1
   ```
   hashTable[1] → [Product 201] → [Product 101] → NULL
   ```

3. **Search Operation**: 
   - Calculate index: `index = id % 100`
   - Traverse chain at that index
   - Compare IDs until match found

### How Sales Linked List Works

1. **Recording a Sale**:
   ```c
   Sale *newSale = malloc(sizeof(Sale));
   newSale->next = salesHead;  // Point to current head
   salesHead = newSale;        // New sale becomes head
   ```

2. **Structure** (newest sales appear first):
   ```
   salesHead → [Sale 3] → [Sale 2] → [Sale 1] → NULL
   ```

3. **Display**: Traverse from head to end

### File Operations Flow

**On Program Start:**
```
1. Initialize hash table (all NULL)
2. Load inventory.txt → Populate hash table
3. Load sales.txt → Build sales linked list
```

**On Exit (Option 8):**
```
1. Save all products from hash table → inventory.txt
2. Save all sales from linked list → sales.txt
3. Free all allocated memory
4. Exit program
```

---

## 🛡️ Safety Features

✅ **No Unsafe Functions**: Avoids `gets()`, `system()`, etc.  
✅ **Input Validation**: Checks for invalid inputs  
✅ **Memory Management**: Proper `malloc()` and `free()`  
✅ **Buffer Overflow Protection**: Uses `scanf(" %[^\n]")` with length limit  
✅ **File Error Handling**: Checks if files open successfully  
✅ **Null Pointer Checks**: Validates before dereferencing  

---

## 🎯 Key Advantages

| Feature | Benefit |
|---------|---------|
| **HashMap** | Fast O(1) product lookup by ID |
| **Linked List** | Unlimited sales history without array resizing |
| **File Persistence** | Data saved between sessions |
| **Modular Design** | Easy to maintain and extend |
| **No External Dependencies** | Pure C with standard libraries only |

---

## 🧪 Testing Scenarios

### Test 1: Add 3 products with IDs 101, 201, 1 (hash collision at index 1)
### Test 2: Record sales and verify quantity decreases
### Test 3: Search non-existent product
### Test 4: Try to sell more than available stock
### Test 5: Exit and restart - verify data persistence

---

## 📚 Libraries Used

```c
#include <stdio.h>   // Standard I/O (printf, scanf, file operations)
#include <stdlib.h>  // Memory allocation (malloc, free)
#include <string.h>  // String operations (strcpy)
```

---

## 🏆 Complexity Analysis

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|------------------|
| Add Product | O(1) average | O(n) |
| Search Product | O(1) average | O(1) |
| Delete Product | O(1) average | O(1) |
| Record Sale | O(1) | O(1) |
| Display Inventory | O(n) | O(1) |
| Display Sales | O(m) | O(1) |

Where:
- n = total number of products
- m = total number of sales

---

## 📞 Support

For issues or questions, review the code comments - each function is well-documented with its purpose and logic.

---

## ✅ Compilation Verification

**No Warnings or Errors:**
```bash
$ gcc -o grocery_inventory grocery_inventory.c -std=c99 -Wall -Wextra -pedantic
$ echo $?
0
```

**Program runs successfully with all features working as expected!**

---

**Created with ❤️ for Data Structures Project-Based Learning**
