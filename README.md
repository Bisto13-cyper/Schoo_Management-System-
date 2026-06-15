# 🏫 School Management System (BST-Based)

A robust, optimized console application built in **C++** that manages student records using **Binary Search Trees (BST)**. This system ensures efficient data management and bulletproof persistent storage.

---

## 🚀 Key Features

* **Advanced BST Architecture:** Efficiently stores, searches, and organizes student data dynamically in memory.
* **Global Subject Updates:** Uses a clever recursive tree traversal paired with `std::vector` to update subject names across the entire school database in one go.
* **Bulletproof File Handling:** Features input validation that prevents crashes  even if data files are corrupted or missing keys.
* **Corrupted File Detection:** Detects incomplete file saving instantly via specialized `T0` marker checkers.
* **Secure Admin Controls:** An interactive management menu allowing administrators to change the school name or update login credentials securely, utilizing safe input buffer cleaning 

---
​The system automatically tracks data via students.txt using a custom sequential pipe-delimited format:
School Name|Password|Current Rank|Subject1|Subject2|Subject3|Subject4|Subject5|is studentmenu opened|
Student_ID|Student_Name|Sub1_Name,Sub1_Grade|Sub2_Name,Sub2_Grade|...|T0

---

## 🛠️ How to Compile and Run

To compile and run this system on your local machine, make sure you have a GCC compiler installed, then execute the following commands in your terminal:

```bash
# 1. Compile all .cpp files
g++ *.cpp -o SchoolSystem

# 2. Run the application
./SchoolSystem
