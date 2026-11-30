
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Laptop
{
    string modelName;
    int saleCost;
    int buyingCost;

    int nodeHeight;

    Laptop *leftChild;
    Laptop *rightChild;
};


// Return height of a node
int nodeHeight(Laptop *ptr)
{
    if(ptr == NULL)
        return 0;

    return ptr->nodeHeight;
}


// Calculate balance factor
int balanceFactor(Laptop *ptr)
{
    if(ptr == NULL)
        return 0;

    return nodeHeight(ptr->leftChild) -
           nodeHeight(ptr->rightChild);
}


// Allocate a new laptop record
Laptop* makeLaptop(string name, int sale, int purchase)
{
    Laptop *newLaptop = new Laptop;

    newLaptop->modelName = name;
    newLaptop->saleCost = sale;
    newLaptop->buyingCost = purchase;

    newLaptop->nodeHeight = 1;

    newLaptop->leftChild = NULL;
    newLaptop->rightChild = NULL;

    return newLaptop;
}


// Compare records using selling price and model name
int compareRecords(int priceA, string nameA,
                   int priceB, string nameB)
{
    if(priceA < priceB)
        return -1;

    if(priceA > priceB)
        return 1;

    if(nameA < nameB)
        return -1;

    if(nameA > nameB)
        return 1;

    return 0;
}


// Perform right rotation
Laptop* rotateRight(Laptop *parent)
{
    Laptop *child = parent->leftChild;
    Laptop *middle = child->rightChild;

    child->rightChild = parent;
    parent->leftChild = middle;

    int leftH = nodeHeight(parent->leftChild);
    int rightH = nodeHeight(parent->rightChild);

    parent->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    leftH = nodeHeight(child->leftChild);
    rightH = nodeHeight(child->rightChild);

    child->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    return child;
}


// Perform left rotation
Laptop* rotateLeft(Laptop *parent)
{
    Laptop *child = parent->rightChild;
    Laptop *middle = child->leftChild;

    child->leftChild = parent;
    parent->rightChild = middle;

    int leftH = nodeHeight(parent->leftChild);
    int rightH = nodeHeight(parent->rightChild);

    parent->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    leftH = nodeHeight(child->leftChild);
    rightH = nodeHeight(child->rightChild);

    child->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    return child;
}


// Locate the smallest record in a subtree
Laptop* smallestRecord(Laptop *ptr)
{
    Laptop *current = ptr;

    while(current->leftChild != NULL)
        current = current->leftChild;

    return current;
}


// Insert a laptop into the AVL tree
Laptop* addLaptop(Laptop *root, string name,
                  int sale, int purchase)
{
    if(purchase > sale)
    {
        cout << "[INVALID] Purchase cost exceeds selling cost.\n";
        return root;
    }

    if(root == NULL)
    {
        cout << "[ADDED] " << name << " successfully registered.\n";
        return makeLaptop(name, sale, purchase);
    }

    int comparison = compareRecords(
        sale, name,
        root->saleCost, root->modelName
    );

    if(comparison < 0)
    {
        root->leftChild = addLaptop(
            root->leftChild, name, sale, purchase
        );
    }
    else if(comparison > 0)
    {
        root->rightChild = addLaptop(
            root->rightChild, name, sale, purchase
        );
    }
    else
    {
        cout << "[DUPLICATE] This laptop record already exists.\n";
        return root;
    }

    int leftH = nodeHeight(root->leftChild);
    int rightH = nodeHeight(root->rightChild);

    root->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    int balance = balanceFactor(root);

    // Left Left imbalance
    if(balance > 1 &&
       compareRecords(sale, name,
                      root->leftChild->saleCost,
                      root->leftChild->modelName) < 0)
    {
        cout << "[AVL] Left-Left adjustment.\n";
        return rotateRight(root);
    }

    // Right Right imbalance
    if(balance < -1 &&
       compareRecords(sale, name,
                      root->rightChild->saleCost,
                      root->rightChild->modelName) > 0)
    {
        cout << "[AVL] Right-Right adjustment.\n";
        return rotateLeft(root);
    }

    // Left Right imbalance
    if(balance > 1 &&
       compareRecords(sale, name,
                      root->leftChild->saleCost,
                      root->leftChild->modelName) > 0)
    {
        cout << "[AVL] Left-Right adjustment.\n";

        root->leftChild = rotateLeft(root->leftChild);

        return rotateRight(root);
    }

    // Right Left imbalance
    if(balance < -1 &&
       compareRecords(sale, name,
                      root->rightChild->saleCost,
                      root->rightChild->modelName) < 0)
    {
        cout << "[AVL] Right-Left adjustment.\n";

        root->rightChild = rotateRight(root->rightChild);

        return rotateLeft(root);
    }

    return root;
}


// Remove one particular laptop record
Laptop* removeLaptop(Laptop *root, int sale, string name)
{
    if(root == NULL)
        return root;

    int comparison = compareRecords(
        sale, name,
        root->saleCost, root->modelName
    );

    if(comparison < 0)
    {
        root->leftChild = removeLaptop(
            root->leftChild, sale, name
        );
    }
    else if(comparison > 0)
    {
        root->rightChild = removeLaptop(
            root->rightChild, sale, name
        );
    }
    else
    {
        // Node has zero or one child
        if(root->leftChild == NULL ||
           root->rightChild == NULL)
        {
            Laptop *replacement;

            if(root->leftChild != NULL)
                replacement = root->leftChild;
            else
                replacement = root->rightChild;

            delete root;
            return replacement;
        }

        // Node has two children
        Laptop *replacement = smallestRecord(root->rightChild);

        root->modelName = replacement->modelName;
        root->saleCost = replacement->saleCost;
        root->buyingCost = replacement->buyingCost;

        root->rightChild = removeLaptop(
            root->rightChild,
            replacement->saleCost,
            replacement->modelName
        );
    }

    if(root == NULL)
        return root;

    int leftH = nodeHeight(root->leftChild);
    int rightH = nodeHeight(root->rightChild);

    root->nodeHeight =
        (leftH > rightH ? leftH : rightH) + 1;

    int balance = balanceFactor(root);

    // Left Left case
    if(balance > 1 &&
       balanceFactor(root->leftChild) >= 0)
    {
        cout << "[AVL] LL correction after deletion.\n";
        return rotateRight(root);
    }

    // Left Right case
    if(balance > 1 &&
       balanceFactor(root->leftChild) < 0)
    {
        cout << "[AVL] LR correction after deletion.\n";

        root->leftChild = rotateLeft(root->leftChild);

        return rotateRight(root);
    }

    // Right Right case
    if(balance < -1 &&
       balanceFactor(root->rightChild) <= 0)
    {
        cout << "[AVL] RR correction after deletion.\n";
        return rotateLeft(root);
    }

    // Right Left case
    if(balance < -1 &&
       balanceFactor(root->rightChild) > 0)
    {
        cout << "[AVL] RL correction after deletion.\n";

        root->rightChild = rotateRight(root->rightChild);

        return rotateLeft(root);
    }

    return root;
}


// Find a laptop using its selling price
Laptop* searchBySalePrice(Laptop *root, int target)
{
    if(root == NULL)
        return NULL;

    if(root->saleCost == target)
        return root;

    if(target < root->saleCost)
        return searchBySalePrice(root->leftChild, target);

    return searchBySalePrice(root->rightChild, target);
}


// Delete every record having a particular selling price
Laptop* removeByPrice(Laptop *root, int target)
{
    int removedCount = 0;

    while(true)
    {
        Laptop *found = searchBySalePrice(root, target);

        if(found == NULL)
            break;

        string selectedModel = found->modelName;

        root = removeLaptop(root, target, selectedModel);

        removedCount++;
    }

    if(removedCount == 0)
        cout << "[RESULT] No matching selling price was found.\n";
    else
        cout << "[RESULT] " << removedCount
             << " laptop record(s) removed.\n";

    return root;
}


// Display laptops within a specified price range
void findWithinRange(Laptop *root, int minimum, int maximum)
{
    if(root == NULL)
        return;

    if(root->saleCost >= minimum)
        findWithinRange(root->leftChild, minimum, maximum);

    if(root->saleCost >= minimum &&
       root->saleCost <= maximum)
    {
        cout << left
             << setw(22) << root->modelName
             << setw(15) << root->saleCost
             << root->buyingCost << endl;
    }

    if(root->saleCost <= maximum)
        findWithinRange(root->rightChild, minimum, maximum);
}


// Display records in ascending order
void printSorted(Laptop *root)
{
    if(root == NULL)
        return;

    printSorted(root->leftChild);

    cout << left
         << setw(22) << root->modelName
         << setw(15) << root->saleCost
         << setw(15) << root->buyingCost
         << setw(12) << root->nodeHeight
         << balanceFactor(root) << endl;

    printSorted(root->rightChild);
}


// Calculate the number of laptop records
int totalRecords(Laptop *root)
{
    if(root == NULL)
        return 0;

    return 1 + totalRecords(root->leftChild)
             + totalRecords(root->rightChild);
}


// Print the inventory report
void inventoryReport(Laptop *root)
{
    cout << "\n";
    cout << "============================================================\n";
    cout << "                  LAPTOP INVENTORY REPORT                   \n";
    cout << "============================================================\n";

    cout << left
         << setw(22) << "MODEL"
         << setw(15) << "SELLING"
         << setw(15) << "PURCHASE"
         << setw(12) << "HEIGHT"
         << "BALANCE\n";

    cout << "------------------------------------------------------------\n";

    printSorted(root);

    cout << "------------------------------------------------------------\n";

    cout << "Total Laptop Records : " << totalRecords(root) << endl;
    cout << "Tree Height          : " << nodeHeight(root) << endl;

    cout << "============================================================\n";
}


// Release all allocated nodes
void clearInventory(Laptop *root)
{
    if(root == NULL)
        return;

    clearInventory(root->leftChild);
    clearInventory(root->rightChild);

    delete root;
}


// Test the four AVL rotation cases
void testRotations()
{
    cout << "\n========== AVL ROTATION TESTING ==========\n";

    Laptop *root = NULL;

    cout << "\nTesting LL Rotation:\n";

    root = addLaptop(root, "Laptop C", 30, 20);
    root = addLaptop(root, "Laptop B", 20, 10);
    root = addLaptop(root, "Laptop A", 10, 5);

    clearInventory(root);
    root = NULL;

    cout << "\nTesting RR Rotation:\n";

    root = addLaptop(root, "Laptop A", 10, 5);
    root = addLaptop(root, "Laptop B", 20, 10);
    root = addLaptop(root, "Laptop C", 30, 20);

    clearInventory(root);
    root = NULL;

    cout << "\nTesting LR Rotation:\n";

    root = addLaptop(root, "Laptop C", 30, 20);
    root = addLaptop(root, "Laptop A", 10, 5);
    root = addLaptop(root, "Laptop B", 20, 10);

    clearInventory(root);
    root = NULL;

    cout << "\nTesting RL Rotation:\n";

    root = addLaptop(root, "Laptop A", 10, 5);
    root = addLaptop(root, "Laptop C", 30, 20);
    root = addLaptop(root, "Laptop B", 20, 10);

    clearInventory(root);

    cout << "\n==========================================\n";
}


// Program execution begins here
int main()
{
    testRotations();

    Laptop *root = NULL;

    cout << "\n========== LAPTOP REGISTRATION ==========\n";

    root = addLaptop(root, "Dell G15", 250000, 220000);
    root = addLaptop(root, "HP Victus", 250000, 210000);
    root = addLaptop(root, "Lenovo Legion", 300000, 270000);
    root = addLaptop(root, "Acer Nitro", 200000, 175000);
    root = addLaptop(root, "ASUS TUF", 280000, 245000);
    root = addLaptop(root, "MSI Katana", 350000, 310000);
    root = addLaptop(root, "MacBook Air", 400000, 360000);
    root = addLaptop(root, "Dell Inspiron", 180000, 150000);
    root = addLaptop(root, "HP Pavilion", 250000, 225000);
    root = addLaptop(root, "Lenovo IdeaPad", 220000, 195000);
    root = addLaptop(root, "Acer Aspire", 320000, 290000);
    root = addLaptop(root, "ASUS VivoBook", 230000, 205000);

    // Check duplicate record
    cout << "\n========== DUPLICATE VALIDATION ==========\n";

    root = addLaptop(root, "Dell G15", 250000, 215000);

    // Check invalid purchase price
    cout << "\n========== PRICE VALIDATION ==========\n";

    root = addLaptop(root, "HP EliteBook", 200000, 230000);

    // Display complete inventory
    cout << "\n========== CURRENT INVENTORY ==========\n";

    inventoryReport(root);

    // Search records within a price range
    cout << "\n========== PRICE RANGE SEARCH ==========\n";

    int lowerLimit = 350000;
    int upperLimit = 200000;

    if(lowerLimit > upperLimit)
    {
        int temporary = lowerLimit;
        lowerLimit = upperLimit;
        upperLimit = temporary;
    }

    cout << "Minimum Price: " << lowerLimit << endl;
    cout << "Maximum Price: " << upperLimit << endl;

    cout << "\nMatching Laptop Records:\n";

    cout << left
         << setw(22) << "MODEL"
         << setw(15) << "SELLING"
         << "PURCHASE\n";

    cout << "--------------------------------------------------\n";

    findWithinRange(root, lowerLimit, upperLimit);

    // Remove all laptops with selling price 250000
    cout << "\n========== REMOVE RECORDS ==========\n";

    root = removeByPrice(root, 250000);

    // Display updated inventory
    cout << "\n========== UPDATED INVENTORY ==========\n";

    inventoryReport(root);

    // Test deletion for unavailable price
    cout << "\n========== DELETION VALIDATION ==========\n";

    root = removeByPrice(root, 500000);

    // Free allocated memory
    clearInventory(root);
    root = NULL;

    cout << "\nInventory processing completed.\n";

    return 0;
}
