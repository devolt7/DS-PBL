# 🚀 Quick Start Guide

## Getting Started in 3 Steps

### Step 1: Compile the Program
```bash
cd "/home/mrdevolt/Desktop/DS PBL"
gcc -o grocery_inventory grocery_inventory.c -std=c99 -Wall
```

**Or use Makefile:**
```bash
make
```

### Step 2: Run the Program
```bash
./grocery_inventory
```

### Step 3: Try These Commands

#### First Time Setup - Add Some Products
```
Choice: 1 (Add Product)
ID: 101, Name: Rice 5kg, Quantity: 50, Price: 45.50

Choice: 1 (Add Product)
ID: 102, Name: Sugar 1kg, Quantity: 30, Price: 40.00

Choice: 1 (Add Product)
ID: 103, Name: Wheat 10kg, Quantity: 75, Price: 55.25
```

#### View Your Inventory
```
Choice: 5 (Display Inventory)
```

#### Make a Sale
```
Choice: 6 (Record Sale)
Product ID: 101
Quantity: 5
```

#### Check Sales History
```
Choice: 7 (Show Sales History)
```

#### Save and Exit
```
Choice: 8 (Save & Exit)
```

---

## 🎬 Sample Session

```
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
Enter your choice: 1

--- Add New Product ---
Enter Product ID: 101
Enter Product Name: Rice 5kg
Enter Quantity: 50
Enter Price: 45.50

✅ Product added successfully!

Enter your choice: 5

╔══════════════════════════════════════════════════════════════════════╗
║                    GROCERY STORE INVENTORY                           ║
╠════════╦══════════════════════╦══════════╦═══════════╦═══════════════╣
║   ID   ║       Name           ║ Quantity ║   Price   ║     Value     ║
╠════════╬══════════════════════╬══════════╬═══════════╬═══════════════╣
║ 101    ║ Rice 5kg             ║ 50       ║ $45.50    ║ $2275.00      ║
╚════════╩══════════════════════╩══════════╩═══════════╩═══════════════╝
Total Products: 1

Enter your choice: 6

--- Record Sale ---
Enter Product ID: 101
Product: Rice 5kg (Available: 50)
Enter quantity to sell: 5

✅ Sale recorded successfully!
   Total Amount: $227.50
   Remaining Stock: 45

Enter your choice: 8

💾 Inventory saved to file successfully!
👋 Thank you for using the system. Goodbye!
```

---

## 🧪 Testing the Data Structures

### Test HashMap (Hash Collision)
Add products with IDs that hash to same index:
- Product 1 (index: 1)
- Product 101 (index: 1) ← collision!
- Product 201 (index: 1) ← collision!

All three will be stored in a linked list at index 1.

### Test Linked List (Sales History)
1. Record multiple sales
2. View sales history (newest first)
3. Verify chronological order

### Test File Persistence
1. Add products and record sales
2. Exit (option 8)
3. Run program again
4. Verify all data is restored

---

## 🐛 Troubleshooting

### Issue: "Command not found"
**Solution:** Make sure you're in the correct directory
```bash
cd "/home/mrdevolt/Desktop/DS PBL"
ls -la
```

### Issue: Compilation errors
**Solution:** Ensure GCC is installed
```bash
gcc --version
```

### Issue: Files not saving
**Solution:** Check write permissions
```bash
ls -la
chmod 644 inventory.txt sales.txt
```

---

## 📊 Understanding the Output

### Hash Distribution Example
```
Hash Function: id % 100

Product ID → Hash Index
101 → 1
102 → 2
103 → 3
201 → 1 (collision with 101)
```

### Memory Layout
```
Hash Table (Array of 100 pointers)
[0] → NULL
[1] → [201] → [101] → NULL
[2] → [102] → NULL
[3] → [103] → NULL
...
[99] → NULL

Sales List
salesHead → [Sale3] → [Sale2] → [Sale1] → NULL
```

---

## 🎓 Learning Points

### HashMap Advantages Demonstrated
- **Fast Search**: O(1) average time
- **Collision Handling**: Chaining with linked lists
- **Space Efficiency**: Only 100 array slots for unlimited products

### Linked List Advantages Demonstrated
- **Dynamic Growth**: No size limit for sales
- **Easy Insertion**: O(1) at head
- **Sequential Access**: Perfect for history

### File Handling Features
- **CSV Format**: Human-readable
- **Automatic Load**: On startup
- **Automatic Save**: On exit

---

## 🚦 Next Steps

1. ✅ Compile and run the program
2. ✅ Add at least 5 products
3. ✅ Record at least 3 sales
4. ✅ Test search, update, and delete
5. ✅ Exit and restart to verify persistence
6. ✅ Review the code to understand implementation

---

## 🔗 Related Files

- `grocery_inventory.c` - Main source code
- `README.md` - Comprehensive documentation
- `Makefile` - Build automation
- `inventory.txt` - Product data (auto-generated)
- `sales.txt` - Sales data (auto-generated)

---

**Happy Coding! 🎉**
