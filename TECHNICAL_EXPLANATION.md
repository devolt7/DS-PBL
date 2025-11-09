# 📚 Technical Documentation & Explanation

## Overview
This document provides an in-depth explanation of how the Grocery Store Inventory Management System works, focusing on the data structures and algorithms used.

---

## 🧩 Core Components

### 1. Data Structures

#### A. HashMap (Product Storage)
```c
Product *hashTable[HASH_TABLE_SIZE];  // Array of 100 pointers
```

**Purpose:** Store and retrieve products efficiently by ID

**Structure:**
```
hashTable is an array of 100 pointers
Each pointer can point to:
  - NULL (empty slot)
  - A linked list of products (collision chain)

Visual representation:
Index 0:  NULL
Index 1:  [P101] → [P201] → [P301] → NULL
Index 2:  [P102] → NULL
Index 3:  NULL
...
Index 99: [P99] → NULL
```

**Hash Function Logic:**
```c
int hashFunction(int id) {
    return id % HASH_TABLE_SIZE;
}
```

**Example:**
- Product ID 101: 101 % 100 = **1** (stored at index 1)
- Product ID 201: 201 % 100 = **1** (collision! chained at index 1)
- Product ID 325: 325 % 100 = **25** (stored at index 25)

#### B. Linked List (Sales History)
```c
Sale *salesHead = NULL;  // Points to most recent sale
```

**Purpose:** Maintain chronological sales history

**Structure:**
```
salesHead → [Sale 3] → [Sale 2] → [Sale 1] → NULL
            (newest)                (oldest)

Each Sale node contains:
  - productId: int
  - productName: char[50]
  - quantitySold: int
  - totalAmount: float
  - next: pointer to next Sale
```

---

## 🔄 Algorithm Walkthrough

### Adding a Product

**Step-by-step process:**

```
1. User enters: ID=101, Name="Rice", Qty=50, Price=45.50

2. Calculate hash index:
   index = 101 % 100 = 1

3. Check for duplicate ID:
   traverse chain at hashTable[1]
   if ID exists → reject
   if ID not found → proceed

4. Create new product node:
   allocate memory: malloc(sizeof(Product))

5. Insert at beginning of chain:
   newProduct->next = hashTable[1]
   hashTable[1] = newProduct

Result:
   hashTable[1] → [Rice 101] → [previous products] → NULL
```

**Time Complexity:** O(1) average, O(n) worst case (if all products hash to same index)

---

### Searching a Product

**Step-by-step process:**

```
1. User enters: ID=101

2. Calculate hash index:
   index = 101 % 100 = 1

3. Traverse chain at hashTable[1]:
   current = hashTable[1]
   while (current != NULL):
       if current->id == 101:
           return current  ← Found!
       current = current->next
   return NULL  ← Not found

4. Display product details
```

**Time Complexity:** O(1) average, O(n) worst case

**Why so fast?**
- Direct array access: hashTable[1] is O(1)
- Chain traversal: typically short (good distribution)
- No need to search entire inventory

---

### Recording a Sale

**Step-by-step process:**

```
1. User enters: Product ID=101, Quantity=5

2. Search for product (using search algorithm above)
   If not found → exit
   If found → continue

3. Validate quantity:
   if (quantitySold > product->quantity):
       reject sale (insufficient stock)
   else:
       proceed

4. Create new sale node:
   newSale = malloc(sizeof(Sale))
   newSale->productId = 101
   newSale->productName = "Rice"
   newSale->quantitySold = 5
   newSale->totalAmount = 5 × 45.50 = 227.50

5. Insert at head of sales list:
   newSale->next = salesHead
   salesHead = newSale

6. Update product quantity:
   product->quantity -= 5  (50 → 45)

Result:
   Sales List: [Sale: Rice, 5, $227.50] → [previous sales] → NULL
   Product updated: Rice quantity = 45
```

**Time Complexity:** O(1) for insertion, O(1) average for product lookup

---

### Deleting a Product

**Step-by-step process:**

```
1. User enters: ID=101

2. Calculate hash index:
   index = 101 % 100 = 1

3. Traverse chain with two pointers:
   prev = NULL
   current = hashTable[1]
   
   while (current != NULL && current->id != 101):
       prev = current
       current = current->next

4. If found, unlink from chain:
   
   Case A: First node in chain
   hashTable[1] = current->next
   
   Case B: Middle or end of chain
   prev->next = current->next

5. Free memory:
   free(current)

Visual Example:
Before: hashTable[1] → [A] → [B:101] → [C] → NULL
                       prev   current

After:  hashTable[1] → [A] → [C] → NULL
                              (B freed)
```

**Time Complexity:** O(1) average, O(n) worst case

---

## 💾 File Handling Logic

### Saving Inventory to File

**Algorithm:**
```
1. Open file "inventory.txt" in write mode

2. For each index (0 to 99) in hashTable:
     current = hashTable[index]
     
     while (current != NULL):
         fprintf(file, "%d,%s,%d,%.2f\n",
                 id, name, quantity, price)
         current = current->next

3. Close file

Result: CSV format file
101,Rice,50,45.50
102,Sugar,30,40.00
103,Wheat,75,55.25
```

**Why CSV format?**
- Human-readable
- Easy to parse
- Can be edited manually if needed
- Compatible with Excel/Sheets

---

### Loading Inventory from File

**Algorithm:**
```
1. Open file "inventory.txt" in read mode
   (if file doesn't exist, start with empty inventory)

2. While not end of file:
     Read one line: fscanf(file, "%d,%[^,],%d,%f\n", ...)
     
     Create new product node with read data
     
     Calculate hash index: id % 100
     
     Insert at beginning of chain:
       newProduct->next = hashTable[index]
       hashTable[index] = newProduct

3. Close file

Result: Hash table populated with all saved products
```

**Special scanf format:** `%[^,]`
- `%[...]` = scan set (like regex)
- `^,` = match everything except comma
- Allows product names with spaces

---

## 🧮 Complexity Analysis

### Time Complexity Summary

| Operation | Average Case | Worst Case | Explanation |
|-----------|-------------|------------|-------------|
| Add Product | O(1) | O(n) | Direct array access + chain insertion |
| Search by ID | O(1) | O(n) | Hash calculation + short chain traversal |
| Delete Product | O(1) | O(n) | Search + pointer manipulation |
| Update Product | O(1) | O(n) | Search + direct update |
| Record Sale | O(1) | O(n) | Product lookup + head insertion |
| Display All | O(n) | O(n) | Must visit all products |
| Show Sales | O(m) | O(m) | Must visit all sales |

Where:
- n = total products
- m = total sales

**Worst case occurs when:**
- All products hash to same index (poor distribution)
- Very bad hash function
- All IDs are multiples of 100 (e.g., 100, 200, 300...)

**Average case assumptions:**
- Good distribution across hash table
- Short chains (1-3 products per index)
- Realistic product ID distribution

---

### Space Complexity

**Memory Usage:**
```
Hash Table:
  100 pointers × 8 bytes = 800 bytes (fixed)

Products:
  Each product = sizeof(Product) ≈ 72 bytes
  n products = 72n bytes

Sales History:
  Each sale = sizeof(Sale) ≈ 68 bytes
  m sales = 68m bytes

Total: 800 + 72n + 68m bytes
```

**Example:**
- 1000 products: ~72 KB
- 10000 sales: ~680 KB
- Total: ~753 KB (very efficient!)

---

## 🎯 Design Decisions

### Why HashMap over Array?

**Array approach:**
```c
Product products[1000];  // Fixed size
int productCount = 0;
```

**Problems:**
- Search requires O(n) time
- Fixed size (what if >1000 products?)
- Wastes memory if few products

**HashMap approach:**
```c
Product *hashTable[100];  // Flexible chains
```

**Benefits:**
- O(1) search time
- No size limit (chains grow dynamically)
- Memory efficient (only used slots allocated)

---

### Why Linked List for Sales?

**Array approach:**
```c
Sale sales[10000];  // Fixed size
int saleCount = 0;
```

**Problems:**
- Fixed size
- Wastes memory
- Shifting elements if insertion in middle

**Linked List approach:**
```c
Sale *salesHead = NULL;  // Dynamic list
```

**Benefits:**
- Unlimited sales
- O(1) insertion at head
- Memory allocated only when needed
- Easy to display chronologically

---

## 🔍 Hash Collision Handling

### What is a Collision?

When two different IDs produce the same hash index:
```
hash(101) = 101 % 100 = 1
hash(201) = 201 % 100 = 1  ← Collision!
```

### Chaining (Our Method)

**Store both products in a linked list:**
```
hashTable[1] → [201] → [101] → NULL
```

**Search process:**
```
1. Calculate index: 1
2. Traverse chain: check 201 (no), check 101 (yes!)
3. Return product 101
```

**Other collision methods (not used here):**
- Open Addressing (linear probing)
- Quadratic Probing
- Double Hashing

**Why Chaining?**
- Simplest to implement
- No limit on products per index
- Performance degrades gracefully

---

## 🛡️ Error Handling

### Memory Allocation Failures
```c
Product *p = malloc(sizeof(Product));
if (p == NULL) {
    printf("Memory allocation failed!\n");
    return;
}
```

### File Operation Failures
```c
FILE *file = fopen("inventory.txt", "r");
if (file == NULL) {
    printf("File not found. Starting fresh.\n");
    return;
}
```

### Invalid Input Handling
```c
if (scanf("%d", &choice) != 1) {
    printf("Invalid input!\n");
    while (getchar() != '\n');  // Clear buffer
    continue;
}
```

### Insufficient Stock
```c
if (quantitySold > product->quantity) {
    printf("Insufficient stock!\n");
    return;
}
```

---

## 📈 Performance Optimization

### Hash Function Quality

**Good distribution:**
```
Products: 101, 102, 103, 104, 105
Hashes:   1,   2,   3,   4,   5    ← All different indices!
```

**Poor distribution:**
```
Products: 100, 200, 300, 400, 500
Hashes:   0,   0,   0,   0,   0    ← All collisions!
```

**Our hash function works well for:**
- Sequential IDs (1, 2, 3, ...)
- Random IDs (7291, 3849, 5612, ...)

**Potential improvement:**
```c
int hashFunction(int id) {
    return (id * 31) % HASH_TABLE_SIZE;  // Better distribution
}
```

---

## 🧪 Example Execution Trace

### Scenario: Add Product ID 101

**Memory state before:**
```
hashTable[1] = NULL
```

**Execution:**
```c
1. newProduct = malloc(...)        // Allocate memory
2. index = 101 % 100 = 1           // Calculate hash
3. newProduct->next = hashTable[1] // Link to chain (NULL)
4. hashTable[1] = newProduct       // Update head
```

**Memory state after:**
```
hashTable[1] → [Product 101] → NULL

Product 101:
  id = 101
  name = "Rice"
  quantity = 50
  price = 45.50
  next = NULL
```

### Scenario: Add Product ID 201 (Collision)

**Memory state before:**
```
hashTable[1] → [Product 101] → NULL
```

**Execution:**
```c
1. newProduct = malloc(...)        // Allocate memory
2. index = 201 % 100 = 1           // Same hash!
3. newProduct->next = hashTable[1] // Link to 101
4. hashTable[1] = newProduct       // New head
```

**Memory state after:**
```
hashTable[1] → [Product 201] → [Product 101] → NULL

Chain at index 1:
  Head: Product 201 (newest)
  Next: Product 101
  End: NULL
```

---

## 🎓 Key Takeaways

1. **HashMap = Fast Access**: O(1) average time for add/search/delete
2. **Chaining = Collision Resolution**: Multiple products at same index
3. **Linked List = Dynamic Growth**: No size limit for sales
4. **File Handling = Persistence**: Data survives program restarts
5. **Modular Design = Maintainability**: Separate functions for each feature

---

## 🔗 References

**Hash Table Concepts:**
- Hash function design
- Collision resolution strategies
- Load factor and performance

**Linked List Operations:**
- Insertion (head, middle, tail)
- Deletion with pointer manipulation
- Traversal and search

**C Programming:**
- Dynamic memory allocation (malloc/free)
- File I/O (fopen/fprintf/fscanf)
- Struct definitions and pointers
- Safe input handling

---

**End of Technical Documentation**
