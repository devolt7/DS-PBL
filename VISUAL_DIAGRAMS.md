# 📊 Visual Data Structure Diagrams

## HashMap Structure (Hash Table with Chaining)

### Overview
```
┌─────────────────────────────────────────────────────────────┐
│                    HASH TABLE (Array of 100)                │
│                                                             │
│  Index  │  Pointer to Linked List                          │
├─────────┼───────────────────────────────────────────────────┤
│   0     │  NULL                                             │
│   1     │  ──→ [Product 201] ──→ [Product 101] ──→ NULL    │
│   2     │  ──→ [Product 102] ──→ NULL                       │
│   3     │  ──→ [Product 3] ──→ [Product 103] ──→ NULL      │
│   4     │  NULL                                             │
│  ...    │  ...                                              │
│  25     │  ──→ [Product 325] ──→ NULL                       │
│  ...    │  ...                                              │
│  99     │  ──→ [Product 99] ──→ NULL                        │
└─────────┴───────────────────────────────────────────────────┘
```

### Product Node Structure
```
┌─────────────────────────────────────────┐
│          Product Node                   │
├─────────────────────────────────────────┤
│  id:       101                          │
│  name:     "Rice 5kg"                   │
│  quantity: 50                           │
│  price:    45.50                        │
│  next:     ──────→ [Next Product]       │
└─────────────────────────────────────────┘
```

### Hash Collision Example (Chaining)
```
Product IDs: 1, 101, 201, 301 (all hash to index 1)

Hash Function: id % 100

     1 % 100 = 1  ─┐
   101 % 100 = 1  ─┼─→ All hash to index 1 (COLLISION!)
   201 % 100 = 1  ─┤
   301 % 100 = 1  ─┘

Solution: Chain them in a linked list

hashTable[1] ──→ [301] ──→ [201] ──→ [101] ──→ [1] ──→ NULL
                 (newest)                        (oldest)
```

---

## Linked List Structure (Sales History)

### Sales List Overview
```
┌──────────────────────────────────────────────────────────────────┐
│                     SALES HISTORY (Linked List)                  │
├──────────────────────────────────────────────────────────────────┤
│                                                                  │
│  salesHead ──→ [Sale 3] ──→ [Sale 2] ──→ [Sale 1] ──→ NULL      │
│                (newest)                     (oldest)             │
│                                                                  │
└──────────────────────────────────────────────────────────────────┘
```

### Sale Node Structure
```
┌─────────────────────────────────────────┐
│            Sale Node                    │
├─────────────────────────────────────────┤
│  productId:     101                     │
│  productName:   "Rice 5kg"              │
│  quantitySold:  5                       │
│  totalAmount:   227.50                  │
│  next:          ──────→ [Next Sale]     │
└─────────────────────────────────────────┘
```

### Complete Sales Chain Example
```
salesHead
   │
   ▼
┌─────────────────┐      ┌─────────────────┐      ┌─────────────────┐
│ Sale #3         │      │ Sale #2         │      │ Sale #1         │
│─────────────────│      │─────────────────│      │─────────────────│
│ ID:    102      │      │ ID:    101      │      │ ID:    103      │
│ Name:  Sugar    │──────→│ Name:  Rice     │──────→│ Name:  Wheat    │
│ Qty:   10       │      │ Qty:   5        │      │ Qty:   8        │
│ Total: $400.00  │      │ Total: $227.50  │      │ Total: $442.00  │
│ next:  ────────→│      │ next:  ────────→│      │ next:  NULL     │
└─────────────────┘      └─────────────────┘      └─────────────────┘
   (Most Recent)           (Middle)                  (Oldest)
```

---

## Complete System Visualization

### Memory Layout
```
┌────────────────────────────────────────────────────────────────────┐
│                        PROGRAM MEMORY                              │
├────────────────────────────────────────────────────────────────────┤
│                                                                    │
│  ┌──────────────────────────────────────────────────────────┐     │
│  │  HASH TABLE (Static Array - 100 pointers)               │     │
│  │  Size: 800 bytes (100 × 8 bytes)                        │     │
│  ├──────────────────────────────────────────────────────────┤     │
│  │  [0] → NULL                                              │     │
│  │  [1] → Product Chain ─┐                                 │     │
│  │  [2] → Product Chain  │                                 │     │
│  │  ...                  │                                 │     │
│  └──────────────────────┼──────────────────────────────────┘     │
│                         │                                         │
│                         ▼                                         │
│  ┌────────────────────────────────────────────────────────┐      │
│  │  PRODUCT NODES (Heap - Dynamic Allocation)             │      │
│  │  Size per node: ~72 bytes                              │      │
│  ├────────────────────────────────────────────────────────┤      │
│  │  [Product 201] → [Product 101] → NULL                  │      │
│  │       72B             72B                              │      │
│  └────────────────────────────────────────────────────────┘      │
│                                                                    │
│  ┌────────────────────────────────────────────────────────┐      │
│  │  SALES LINKED LIST (Heap - Dynamic)                    │      │
│  │  Size per node: ~68 bytes                              │      │
│  ├────────────────────────────────────────────────────────┤      │
│  │  salesHead → [Sale 3] → [Sale 2] → [Sale 1] → NULL    │      │
│  │                 68B        68B        68B              │      │
│  └────────────────────────────────────────────────────────┘      │
│                                                                    │
└────────────────────────────────────────────────────────────────────┘

Total Memory Usage:
  - Hash Table:      800 bytes (fixed)
  - 1000 Products:   72,000 bytes (dynamic)
  - 5000 Sales:      340,000 bytes (dynamic)
  - Total:           ~412 KB
```

---

## Algorithm Visualizations

### Add Product Algorithm Flow
```
┌─────────────────────────────────────────────────────────────┐
│  START: Add Product ID=101, Name="Rice", Qty=50, Price=45.5│
└─────────────────────────────────────────────────────────────┘
                           │
                           ▼
          ┌────────────────────────────────┐
          │  Calculate hash: 101 % 100 = 1│
          └────────────────────────────────┘
                           │
                           ▼
          ┌────────────────────────────────┐
          │  Check for duplicate at [1]   │
          │  Traverse existing chain      │
          └────────────────────────────────┘
                           │
              ┌────────────┴────────────┐
              │                         │
          Duplicate?                No duplicate?
              │                         │
              ▼                         ▼
     ┌───────────────┐        ┌──────────────────┐
     │ Reject: "ID   │        │ Allocate memory  │
     │ already exists"│        │ Create new node  │
     └───────────────┘        └──────────────────┘
                                       │
                                       ▼
                            ┌─────────────────────┐
                            │ newProduct->next =  │
                            │ hashTable[1]        │
                            └─────────────────────┘
                                       │
                                       ▼
                            ┌─────────────────────┐
                            │ hashTable[1] =      │
                            │ newProduct          │
                            └─────────────────────┘
                                       │
                                       ▼
                            ┌─────────────────────┐
                            │ SUCCESS: Product    │
                            │ added to chain!     │
                            └─────────────────────┘
```

### Search Product Algorithm Flow
```
┌───────────────────────────────────┐
│  START: Search for Product ID=101│
└───────────────────────────────────┘
              │
              ▼
    ┌──────────────────────┐
    │ Calculate hash index │
    │ index = 101 % 100 = 1│
    └──────────────────────┘
              │
              ▼
    ┌──────────────────────┐
    │ current = hashTable[1]│
    └──────────────────────┘
              │
              ▼
    ┌──────────────────────┐
    │ While current != NULL │
    └──────────────────────┘
              │
     ┌────────┴────────┐
     │                 │
current->id == 101?  current->id != 101?
     │                 │
     ▼                 ▼
┌─────────┐    ┌──────────────────┐
│ FOUND!  │    │ current = current│
│ Return  │    │      ->next      │
│ product │    └──────────────────┘
└─────────┘            │
                       └──→ Loop back
```

### Record Sale Algorithm Flow
```
┌──────────────────────────────────────────┐
│  START: Record sale for ID=101, Qty=5   │
└──────────────────────────────────────────┘
                    │
                    ▼
     ┌──────────────────────────────┐
     │  Search for product (ID=101) │
     └──────────────────────────────┘
                    │
         ┌──────────┴──────────┐
         │                     │
    Found?                 Not found?
         │                     │
         ▼                     ▼
┌─────────────────┐   ┌──────────────┐
│ Check quantity  │   │ ERROR: Not   │
└─────────────────┘   │ found!       │
         │            └──────────────┘
         ▼
┌─────────────────────┐
│ Qty available >= 5? │
└─────────────────────┘
         │
    ┌────┴────┐
   Yes       No
    │         │
    ▼         ▼
┌────────┐  ┌─────────────┐
│Continue│  │ERROR: Low   │
└────────┘  │stock!       │
    │       └─────────────┘
    ▼
┌──────────────────────┐
│ Create new Sale node │
│ Calculate total      │
└──────────────────────┘
    │
    ▼
┌──────────────────────┐
│ newSale->next =      │
│ salesHead            │
└──────────────────────┘
    │
    ▼
┌──────────────────────┐
│ salesHead = newSale  │
└──────────────────────┘
    │
    ▼
┌──────────────────────┐
│ product->quantity -= 5│
└──────────────────────┘
    │
    ▼
┌──────────────────────┐
│ SUCCESS: Sale        │
│ recorded!            │
└──────────────────────┘
```

---

## File Handling Visualization

### Save to File Process
```
┌──────────────────────────────────────────────────┐
│          MEMORY → FILE (Serialization)           │
└──────────────────────────────────────────────────┘

HASH TABLE (Memory)                 inventory.txt (Disk)
───────────────────                 ──────────────────────
[0] → NULL
[1] → [201] → [101] → NULL   ──→   201,Sugar,30,40.00
                                    101,Rice,50,45.50
[2] → [102] → NULL           ──→   102,Wheat,75,55.25
[3] → [3] → NULL             ──→   3,Milk,20,35.00
...

SALES LIST (Memory)                 sales.txt (Disk)
───────────────────                 ──────────────────
salesHead → [S3] → [S2] → [S1]  ──→ 102,Sugar,10,400.00
                                    101,Rice,5,227.50
                                    103,Wheat,8,442.00

File Format: CSV (Comma-Separated Values)
Each line: id,name,quantity,price
```

### Load from File Process
```
┌──────────────────────────────────────────────────┐
│          FILE → MEMORY (Deserialization)         │
└──────────────────────────────────────────────────┘

inventory.txt (Disk)               HASH TABLE (Memory)
────────────────────               ───────────────────
101,Rice,50,45.50      ──→         [1] → [101] → NULL
102,Sugar,30,40.00     ──→         [2] → [102] → NULL
103,Wheat,75,55.25     ──→         [3] → [103] → NULL

Process:
1. fscanf() reads: 101,Rice,50,45.50
2. Create Product node with data
3. Calculate hash: 101 % 100 = 1
4. Insert into hashTable[1]
5. Repeat for all lines
```

---

## Time Complexity Visualization

### O(1) - Constant Time (Average Case)
```
Add/Search/Delete in HashMap

Time →
  │
  │     ●●●●●●●●●●●●●●●●●●●●
  │     (Always same time)
  │
  └──────────────────────────────→ Input Size (n)

Examples:
  - 10 products: 0.001s
  - 100 products: 0.001s
  - 1000 products: 0.001s
  - 10000 products: 0.001s
```

### O(n) - Linear Time
```
Display All Products / Save to File

Time →
  │              ●
  │            ●
  │          ●
  │        ●
  │      ●
  │    ●
  │  ●
  └────────────────────────→ Input Size (n)

Examples:
  - 10 products: 0.001s
  - 100 products: 0.010s
  - 1000 products: 0.100s
  - 10000 products: 1.000s
```

---

## Memory Allocation Diagram

### Before Adding Product
```
HEAP (Free Memory)
┌─────────────────────────────────────────┐
│                                         │
│         (Available for malloc)          │
│                                         │
└─────────────────────────────────────────┘
```

### After Adding 3 Products
```
HEAP (Allocated Memory)
┌──────────┬──────────┬──────────┬─────────────────┐
│Product   │Product   │Product   │                 │
│  101     │  102     │  103     │  (Free)         │
│  72 bytes│  72 bytes│  72 bytes│                 │
└──────────┴──────────┴──────────┴─────────────────┘
   ↑          ↑          ↑
   │          │          │
hashTable[1]  [2]       [3]
```

### After cleanup() - Memory Freed
```
HEAP (Free Memory)
┌─────────────────────────────────────────┐
│                                         │
│         (All memory freed!)             │
│                                         │
└─────────────────────────────────────────┘
```

---

## Collision Handling - Detailed Example

### Scenario: Adding 5 products (IDs: 1, 101, 201, 2, 102)

```
Step 1: Add Product 1
──────────────────────
hashTable[1] = NULL

hash(1) = 1 % 100 = 1

hashTable[1] → [Product 1] → NULL


Step 2: Add Product 101 (Collision!)
─────────────────────────────────────
hash(101) = 101 % 100 = 1  (same as Product 1!)

Insert at head of chain:
hashTable[1] → [Product 101] → [Product 1] → NULL


Step 3: Add Product 201 (Another Collision!)
─────────────────────────────────────────────
hash(201) = 201 % 100 = 1  (collision again!)

hashTable[1] → [P201] → [P101] → [P1] → NULL


Step 4: Add Product 2 (No collision)
─────────────────────────────────────
hash(2) = 2 % 100 = 2

hashTable[2] → [Product 2] → NULL


Step 5: Add Product 102 (Collision with Product 2)
───────────────────────────────────────────────────
hash(102) = 102 % 100 = 2

hashTable[2] → [Product 102] → [Product 2] → NULL


Final Hash Table State:
───────────────────────
[0] → NULL
[1] → [P201] → [P101] → [P1] → NULL  (3 collisions!)
[2] → [P102] → [P2] → NULL            (1 collision)
[3] → NULL
...
```

---

## Search Performance Comparison

### Array Linear Search (Without HashMap)
```
products[1000]  (unsorted array)

Search for Product ID 750:
┌───┬───┬───┬─────┬───┬─────┬───┐
│ 1 │ 2 │ 3 │ ... │749│ 750 │...│
└───┴───┴───┴─────┴───┴─────┴───┘
  ↓   ↓   ↓          ↓   ↓
  ✗   ✗   ✗    ...   ✗   ✓  (Found at position 750!)

Comparisons: 750 (worst case: n)
Time: O(n)
```

### HashMap Search (Our Implementation)
```
hashTable[100]

Search for Product ID 750:
hash(750) = 750 % 100 = 50

hashTable[50] → [Product 750] → NULL
                    ↓
                    ✓  (Found immediately!)

Comparisons: 1 (average case: 1)
Time: O(1)

Speed improvement: 750x faster!
```

---

**These diagrams illustrate the internal workings of the system.**
**Study them alongside the code for complete understanding!**

---

*ASCII Art Diagrams - Best viewed in monospace font*
