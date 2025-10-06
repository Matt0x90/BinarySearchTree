//============================================================================
// Name        : BinarySearchTree.cpp
// Author      : Matt
// Version     : 1.0
// Copyright   : Copyright � 2023 SNHU COCE
// Description : Lab 5-2 Binary Search Tree
//============================================================================

#include <iostream>
#include <ctime> // replace time.h with ctime
#include <fstream>
#include <iomanip>
#include <limits>
#include <algorithm> // std::remove
#include <cstdlib> // atof

#include "CSVparser.hpp"

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================

// forward declarations
double strToDouble(string str, char ch);

// define a structure to hold bid information
struct Bid {
    string bidId; // unique identifier
    string title;
    string fund;
    double amount;
    Bid() {
        amount = 0.0;
    }
};

// Internal structure for tree node
// left and right child node
struct Node {
    Bid bid;
    Node *left;
    Node *right;

    // default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // initialize with a bid
    Node(Bid aBid) :
            Node() {
        bid = aBid;
    }
};

//============================================================================
// Binary Search Tree class definition
//============================================================================

/**
 * Define a class containing data members and methods to
 * implement a binary search tree
 */
class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Bid bid);
    void inOrder(Node* node);
    void postOrder(Node* node);
    void preOrder(Node* node);
    Node* removeNode(Node* node, string bidId);
    // additional methods to display size and help save the file changes.
    size_t sizeHelper(Node* node);
    void saveHelper(Node* node, ofstream& file);
	// helper method for destructor
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void PostOrder();
    void PreOrder();
    void Insert(Bid bid);
    void Remove(const string& bidId);
    Bid Search(const string& bidId);
    // extra, Size() to display size and SaveCSV to save the file.
    size_t Size();
    void SaveCSV(const string& path);
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    // initialize root node as empty
	root = nullptr;
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
    //FixMe (2)
    // recurse from root deleting every node

    /*while (root != nullptr) {
        root = removeNode(root, root->bid.bidId);
	}*/
	// alternative method to destroy the tree, faster: O(n) vs O(n * h)
	destroyTree(root);
}

/**
 * Helper method to recursively destroy the tree
 * Post-order traversal ensures children are deleted before parent
 * @param node Current node to delete
 */
void BinarySearchTree::destroyTree(Node* node) {
	// if the node isn't empty, recursively destroy left and right subtrees
    if (node != nullptr) {
        // delete left child/subtree
        destroyTree(node->left);
		// delete right child/subtree
        destroyTree(node->right);
        // delete current node
        delete node;
    }
}

/**
 * Traverse the tree in order
 * Public method that calls the private recursive helper.
 */
void BinarySearchTree::InOrder() {
    // call inOrder fuction and pass root
    inOrder(root);
}

/**
 * Traverse the tree in post-order
 * Public method that calls the private recursive helper.
 */
void BinarySearchTree::PostOrder() {
    // postOrder root
	postOrder(root);
}

/**
 * Traverse the tree in pre-order
 * Public method that calls the private recursive helper.
 */
void BinarySearchTree::PreOrder() {
    // preOrder root
	preOrder(root);
}



/**
 * Insert a bid
 * @param bid The bid to be inserted
 */
void BinarySearchTree::Insert(Bid bid) {
    // if root equal to null ptr
    if (root == nullptr) {
        // root is equal to new node bid
        root = new Node(bid);
    }
    else {
        // else add Node root and bid
        addNode(root, bid);
    }
}

/**
 * Remove a bid
 * @param bidId The bid id to remove.
 */
void BinarySearchTree::Remove(const string& bidId) {
    // remove node root bidID
    root = removeNode(root, bidId);
}

/**
 * Search for a bid by id
 * Iterative descent from root.
 * @param bidId The bid id to search for.
 * @return The bid if found, otherwise an empty bid structure.
 */
Bid BinarySearchTree::Search(const string& bidId) {
    // start at root
    Node* current = root;

    // descend tree until null or match found
    while (current != nullptr)
    {
	    // if match found, return current bid
        if (current->bid.bidId == bidId)
        {
            return current->bid;
        }
        // if the searched bid is smaller than current node then traverse left
        if (bidId < current->bid.bidId)
        {
            current = current->left;
        }
        else
        {
            // else larger so traverse right
            current = current->right;
        }
    }
	// not found, return empty bid
    Bid bid;
    return bid;
}

/**
 * Insert or update a bid (recursive)
 * BST: left < key, right > key. Equal key replaces existing bid.
 * 
 * @param node Current node in tree
 * @param bid Bid to insert.
 */
void BinarySearchTree::addNode(Node* node, Bid bid) {
    // if the node bid id data is larger, then add to the left side of the tree
    if (bid.bidId < node->bid.bidId) {
	    // if no left node
        if (node->left == nullptr) {
	        // this node becomes left
            node->left = new Node(bid);
        } else {
	        // else recurse down the left node
            addNode(node->left, bid);
        }
    }
    // else bid is larger, add to right subtree
	else if (bid.bidId > node->bid.bidId) {
	    // if no right node
        if (node->right == nullptr) {
	        // this node becomes right
            node->right = new Node(bid);
        } else {
	        // else recurse down right node
            addNode(node->right, bid);
        }
    }
    // else bid is equal
    else {
	    // equal key, update existing
        node->bid = bid;
    }
}

/**
 * In-order traversal (recusive)
 * Visits in ascending order: Left, Root, Right
 * Results in sorted order output.
 * 
 * @param node Current node being processed
 */
void BinarySearchTree::inOrder(Node* node) {
	//if node isn't empty
    if (node != nullptr)
    {
	    // InOrder left
        inOrder(node->left);
        // output bidId, title, amount, fund
        cout << node->bid.bidId << ": " << node->bid.title << " | "
            << node->bid.amount << " | " << node->bid.fund << endl;
        // InOrder right
        inOrder(node->right);
    }
}

/**
 * Post-order traversal (recursive)
 * Visits nodes: Left, Right, Root
 * (children before parent) -- could be used for deleting tree
 *
 * @param node Current node being processed
 */
void BinarySearchTree::postOrder(Node* node) {
	//if node is not equal to null ptr
    if (node != nullptr)
    {
	    //postOrder left
        postOrder(node->left);
        //postOrder right
        postOrder(node->right);
        // output bidId, title, amount, fund
        cout << node->bid.bidId << ": " << node->bid.title << " | "
            << node->bid.amount << " | " << node->bid.fund << endl;
    }
}

/**
 * Pre-order traversal (recursive)
 * Visits nodes: Root, Left, Right
 * Could be used for copying tree.
 *
 * @param node Current node being processed
 */
void BinarySearchTree::preOrder(Node* node) {
	//if node is not equal to null ptr
    if (node != nullptr)
    {
        // output bidId, title, amount, fund
        cout << node->bid.bidId << ": " << node->bid.title << " | "
            << node->bid.amount << " | " << node->bid.fund << endl;
        // preOrder left
        preOrder(node->left);
        // preOrder right
        preOrder(node->right);
    }
   
}

/**
 * Remove a bid from some node (recursive)
 * Handles cases: no children, one child, two children
 * 
 * @param node Current node in tree
 * @param bidId The bid id to remove
 * @return The updated node pointer after removal.
 */
Node* BinarySearchTree::removeNode(Node* node, string bidId) {
    // if node is empty, return node
    if (node == nullptr)
    {
        return node;
    }
    // if bidId is less than current node's bidId
    // (otherwise recurse down the left subtree)
    if (bidId < node->bid.bidId)
    {
        
        node->left = removeNode(node->left, bidId);
    }
    // if bidId is greater than current node's bidId
    // (otherwise recurse down the right subtree)
    else if (bidId > node->bid.bidId)
    {
        
        node->right = removeNode(node->right, bidId);
    }
    // found the node to remove
    else
    {
	    // case 1: no children/leaf node, can go ahead and delete it.
        if (node->left == nullptr && node->right == nullptr)
        {
            delete node;
            return nullptr;
        }
        // case 2: one child to the left.
        if (node->left != nullptr && node->right == nullptr)
        {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // case 3: one child to the right.
        if (node->left == nullptr && node->right != nullptr)
        {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        // case 4t: two children
    	// find the inorder successor = smallest node in the right subtree
    	Node* temp = node->right;
    	// walk left subtree to reach the minimum (within that right subtree^)
    	while (temp->left != nullptr) {
    		temp = temp->left;
    	}
    	// copy the successor's bid into the current node
    	node->bid = temp->bid;
    	// delete the successor from the right subtree (now a duplicate)
    	node->right = removeNode(node->right, temp->bid.bidId);
    }
    return node;
}

/**
 * Count total nodes in tree
 *
 * @return Number of nodes in the tree
 */
size_t BinarySearchTree::Size() {
    return sizeHelper(root);
}

/**
 * Recursive helper to count nodes
 *
 * @param node Current node
 * @return Count of nodes in subtree
 */
size_t BinarySearchTree::sizeHelper(Node* node) {
    if (node == nullptr) {
        return 0;
    }
    // count this node plus all nodes in left and right subtrees
    return 1 + sizeHelper(node->left) + sizeHelper(node->right);
}

/**
 * Save tree contents to CSV file
 * Saves in sorted order using in-order traversal
 *
 * @param path The file path to save to
 */
void BinarySearchTree::SaveCSV(const string& path) {
    ofstream file(path);
    if (!file) {
        cerr << "Error: could not open file " << path << " for writing.\n";
        return;
    }

    // write CSV header
    file << "Bid Id,Title,Fund,Amount\n";
    file << fixed << setprecision(2);

    // save all nodes using in-order traversal (sorted)
    saveHelper(root, file);

    file.close();
    cout << "Saved " << Size() << " bids to " << path << endl;
}

/**
 * Recursive helper for saving nodes to file
 * Uses in-order traversal for sorted output
 *
 * @param node Current node
 * @param file Output file stream
 */
void BinarySearchTree::saveHelper(Node* node, ofstream& file) {
    if (node != nullptr) {
        // save left subtree
        saveHelper(node->left, file);
        // save current node
        file << node->bid.bidId << "," << node->bid.title << ","
            << node->bid.fund << "," << node->bid.amount << "\n";
        // save right subtree
        saveHelper(node->right, file);
    }
}

//============================================================================
// Static methods used for testing
//============================================================================

/**
 * Display the bid information to the console (std::out)
 *
 * @param bid struct containing the bid info
 */
// could be inline?
static void displayBid(Bid bid) {
    cout << bid.bidId << ": " << bid.title << " | " << bid.amount << " | "
            << bid.fund << endl;
}

/**
 * Load a CSV file containing bids into a container
 *
 * @param csvPath the path to the CSV file to load
 * @return a container holding all the bids read
 */
static void loadBids(string csvPath, BinarySearchTree* bst) {
    cout << "Loading CSV file " << csvPath << endl;

    // initialize the CSV Parser using the given path
    csv::Parser file = csv::Parser(csvPath);

    // read and display header row - optional
    vector<string> header = file.getHeader();
    for (auto const& c : header) {
        cout << c << " | ";
    }
    cout << "" << endl;

    try {
        // loop to read rows of a CSV file
        for (unsigned int i = 0; i < file.rowCount(); i++) {

            // Create a data structure and add to the collection of bids
            Bid bid;
            bid.bidId = file[i][1];
            bid.title = file[i][0];
            bid.fund = file[i][8];
            bid.amount = strToDouble(file[i][4], '$');

            //cout << "Item: " << bid.title << ", Fund: " << bid.fund << ", Amount: " << bid.amount << endl;

            // push this bid to the end
            bst->Insert(bid);
        }
    } catch (csv::Error &e) {
        std::cerr << e.what() << std::endl;
    }
}

/**
 * Simple C function to convert a string to a double
 * after stripping out unwanted char
 *
 * credit: http://stackoverflow.com/a/24875936
 *
 * @param ch The character to strip out
 */
double strToDouble(string str, char ch) {
    str.erase(remove(str.begin(), str.end(), ch), str.end());
    return atof(str.c_str());
}

/**
 * The one and only main() method
 */
int main(int argc, char* argv[]) {

    // process command line arguments
    string csvPath, bidKey, searchId, removeId;
    switch (argc) {
    case 2:
        csvPath = argv[1];
        bidKey = "98223";
        break;
    case 3:
        csvPath = argv[1];
        bidKey = argv[2];
        break;
    default:
        csvPath = "eBid_Monthly_Sales.csv";
        bidKey = "98223";
    }

    // Define a timer variable
    clock_t ticks;

    // Define a binary search tree to hold all bids
    BinarySearchTree* bst;
    bst = new BinarySearchTree();
    Bid bid;

    int choice = 0;
    while (choice != 9) {
        cout << "Menu:" << endl;
        cout << "  1. Load Bids" << endl;
        cout << "  2. Display All Bids" << endl;
        cout << "  3. Find Bid" << endl;
        cout << "  4. Remove Bid" << endl;
        cout << "  5. Save Bids to CSV" << endl;
        cout << "  9. Exit" << endl;
        cout << "Enter choice: ";
        //cin >> choice;

        // input validation
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush newline

        switch (choice) {

        case 1: {
            // extra file handling
            cout << "Enter CSV file path (or press Enter for default): ";
            getline(cin, csvPath);
            if (csvPath.empty()) {
                cout << "File path can't be empty, defaulting to eBid_Monthly_Sales.csv\n";
                csvPath = "eBid_Monthly_Sales.csv";
            }

            // Initialize a timer variable before loading bids
            ticks = clock();

            // Complete the method call to load the bids
            //loadBids(csvPath, bst);
            try {
                loadBids(csvPath, bst);
            }
            catch (const csv::Error& e) {
                cout << "Failed to load " << csvPath
                    << ", defaulting to eBid_Monthly_Sales.csv\n";
                loadBids("eBid_Monthly_Sales.csv", bst);
            }

            //cout << bst->Size() << " bids read" << endl;

            // Calculate elapsed time and display result
            ticks = clock() - ticks; // current clock ticks minus starting clock ticks
            cout << "time: " << ticks << " clock ticks" << endl;
            cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            break;
        }

        case 2: 
            bst->InOrder();
            cout << "Total bids: " << bst->Size() << endl;
            break;

        case 3: {

            cout << "Enter bid ID to search (default " << bidKey << "): ";
            getline(cin, searchId);
            if (!searchId.empty()) bidKey = searchId;

            ticks = clock();

            bid = bst->Search(bidKey);

            ticks = clock() - ticks; // current clock ticks minus starting clock ticks

            if (!bid.bidId.empty()) {
                displayBid(bid);
            }
            else {
                cout << "Bid Id " << bidKey << " not found." << endl;
            }

            cout << "time: " << ticks << " clock ticks" << endl;
            cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;

            break;
        }
        case 4: {
            cout << "Enter bid ID to remove (default " << bidKey << "): ";
            getline(cin, removeId);
            if (!removeId.empty()) bidKey = removeId;

            size_t before = bst->Size();
            bst->Remove(bidKey);
            size_t after = bst->Size();

            cout << ((after < before) ? "Removed " : "Not found: ") << bidKey << endl;
            break;
        }
        case 5: // save functionality
            cout << "Enter save file path (default: bst_saved.csv): ";
            getline(cin, csvPath);
            if (csvPath.empty()) csvPath = "bst_saved.csv";

            ticks = clock();
            bst->SaveCSV(csvPath);
            ticks = clock() - ticks;

            cout << "time: " << ticks << " clock ticks" << endl;
            cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            break;
        case 9: // exit
            break;

        default: //default case for invalid input
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    }

    cout << "Good bye." << endl;
    delete bst; // cleanup
	return 0;
}
