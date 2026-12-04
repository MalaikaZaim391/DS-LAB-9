# DS-LAB-9
# Lab Manual 09: Binary Search Trees (BST) & AVL Trees

This repository contains C++ implementations for Binary Search Tree (BST) and AVL Tree operations, covering insertion, searching, deletion, rotations, and tree rebalancing.

---

## Part 1: Binary Search Trees (BST)

### Q1. Student Roll Number Management (Insertion)
A university stores student roll numbers in a Binary Search Tree to maintain them efficiently.
- Write a C++ program to insert the following roll numbers into a BST in the given order: `50, 30, 70, 20, 40, 60, 80`.
- After constructing the BST, insert a new roll number entered by the user and display the updated tree using **Inorder Traversal**.

### Q2. Library Book Search (Recursive Search)
A library stores unique book IDs in a BST.
- Write a complete C++ program to construct a BST using the values: `45, 25, 65, 15, 35, 55, 75`.
- Implement a recursive `search()` function that accepts a book ID from the user and displays whether the book exists in the library.
- Test the program with both an existing and a non-existing ID.

### Q3. Online Store Inventory (Deleting a Leaf Node)
An online store maintains product IDs in a BST.
- Construct a BST by inserting: `50, 30, 70, 20, 40, 60, 80`.
- Write a C++ function to delete a product ID entered by the user (for this task, the selected product will always be a **leaf node**).
- Display the BST using **Inorder Traversal** before and after deletion.

### Q4. Hospital Patient Records (Deleting a Node with One Child)
A hospital maintains patient record IDs in a BST.
- Insert the values: `50, 30, 70, 20, 40, 60`.
- Implement a C++ function to delete a node that has **exactly one child** (the user will enter a value satisfying this condition).
- Display the **Inorder Traversal** before and after deletion, ensuring that the remaining child is correctly connected to the deleted node's parent.

### Q5. Company Employee Directory (Deleting a Node with Two Children)
A company stores employee IDs in a BST.
- Insert the values: `50, 30, 70, 20, 40, 60, 80`.
- Implement a deletion function that deletes a node with **two children**, using the **inorder successor** to replace the deleted node.
- Accept the employee ID from the user and display the **Inorder Traversal** before and after deletion.

---

## Part 2: AVL Trees

### Q6. Hospital Emergency ID System
A hospital maintains patient records using an AVL Tree. Each patient is assigned a unique Emergency ID. The system must maintain patient records in sorted order while ensuring efficient searching.

**Requirements:**
1. Insert the following patient IDs in the given order:
   `45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5`
2. After every insertion:
   - Display the balance factor of each affected node.
   - Identify whether the tree requires **LL**, **RR**, **LR**, or **RL** rotation.
   - Perform the required rotation.
3. Delete patient IDs `75, 65, 55` sequentially.
4. After each deletion, check whether rebalancing is required.
5. Display the final AVL Tree using **inorder** and **level-order** traversal.

> **Challenge:** Maintain the AVL property after every deletion, not just insertion.

### Q7. Hospital Emergency ID System (Duplicate)
A hospital maintains patient records using an AVL Tree. Each patient is assigned a unique Emergency ID. The system must maintain patient records in sorted order while ensuring efficient searching.

**Requirements:**
1. Insert the following patient IDs in the given order:
   `45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5`
2. After every insertion:
   - Display the balance factor of each affected node.
   - Identify whether the tree requires **LL**, **RR**, **LR**, or **RL** rotation.
   - Perform the required rotation.
3. Delete patient IDs `75, 65, 55` sequentially.
4. After each deletion, check whether rebalancing is required.
5. Display the final AVL Tree using **inorder** and **level-order** traversal.

> **Challenge:** Maintain the AVL property after every deletion, not just insertion.

### Q8. Online Shopping Platform Inventory
An online shopping platform maintains product IDs in an AVL Tree. Product IDs must remain sorted, and the inventory system should support dynamic insertion and deletion.

**Initial Insertion:**
`50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45`

**Requirements:**
1. Insert `5, 15, 22, 27`.
2. Delete `80`.
3. Insert `90, 100`.
4. Delete `70` and `60`.
5. After every operation, display:
   - Root node
   - Height of the tree
   - Balance factor of every node
   - Number of rotations performed

> **Challenge:** Extend your AVL implementation to maintain a global counter for rotations. Count a double rotation as two individual rotations.

### Q9. Network Router IP Address Management
A network router stores numerical IP address identifiers in an AVL Tree. Due to frequent additions and removals, the router must prevent the tree from becoming skewed.

**Requirements:**
1. Insert the following values:
   `40, 20, 60, 10, 30, 50, 70, 25, 35`
2. Implement the function: `Node* search(Node* root, int key);`
3. Search for `25`, `55`, and `70`.
4. Delete the root node.
5. Insert `15, 5, 65, 75, 80`.
6. Delete all leaf nodes whose values are greater than `60`.
7. Rebalance the tree after each deletion.
8. Display the final tree and its height.

> **Challenge:** Implement a function that returns all leaf nodes in ascending order without modifying the original AVL Tree.

### Q10. Converting an Unbalanced BST to an AVL Tree
A software company has an existing BST that has become unbalanced after multiple insertions. You are required to convert it into an AVL Tree.

**Initial BST Insertion Order:**
`100, 90, 80, 70, 60, 50, 40, 30, 20, 10`

**Requirements:**
1. Construct the normal BST using the given insertion order.
2. Display its height.
3. Implement a function to calculate the balance factor of every node.
4. Convert the existing BST into a balanced AVL Tree.
5. You are **NOT** allowed to simply copy all values into an array, sort them, and construct a new balanced tree.
6. Perform rotations while preserving the existing BST nodes and their values.
7. Display the final AVL Tree.
8. Verify that:
   - Inorder traversal remains sorted.
   - Every node has a balance factor of `-1`, `0`, or `+1`.
   - All original nodes are preserved.

> **Challenge:** Implement the conversion using rotations on the existing tree rather than rebuilding it.
