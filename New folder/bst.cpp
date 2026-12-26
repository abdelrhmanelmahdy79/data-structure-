#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <limits>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

bool search(Node* root, int value) {
    if (root == nullptr)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return search(root->left, value);

    return search(root->right, value);
}

Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == nullptr)
        return nullptr;

    if (value < root->data) {
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    }
    else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int countNodes(Node* root) {
    if (root == nullptr)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

int getHeight(Node* root) {
    if (root == nullptr)
        return 0;

    return 1 + max(getHeight(root->left), getHeight(root->right));
}

void drawTree(Node* root, int row, int& column, vector<string>& lines) {
    if (root == nullptr)
        return;

    drawTree(root->left, row + 1, column, lines);

    string value = to_string(root->data);
    lines[row].replace(column, value.length(), value);
    column += 6;

    drawTree(root->right, row + 1, column, lines);
}

void display(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty!\n";
        return;
    }

    int column = 0;
    vector<string> lines(getHeight(root), string(countNodes(root) * 6 + 6, ' '));

    drawTree(root, 0, column, lines);

    cout << "\nTree Structure:\n\n";

    for (int i = 0; i < (int)lines.size(); i++)
        cout << lines[i] << "\n\n";
}

void freeTree(Node* root) {
    if (root == nullptr)
        return;

    freeTree(root->left);
    freeTree(root->right);

    delete root;
}

int main() {
    Node* root = nullptr;
    int choice, value;

    do {
        cout << "\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert Node\n";
        cout << "2. Search Node\n";
        cout << "3. Delete Node\n";
        cout << "4. Inorder Traversal\n";
        cout << "5. Preorder Traversal\n";
        cout << "6. Postorder Traversal\n";
        cout << "7. Display Tree\n";
        cout << "8. Insert Multiple Nodes\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter value: ";
                cin >> value;

                if (search(root, value)) {
                    cout << "Value already exists!\n";
                }
                else {
                    root = insert(root, value);
                    cout << "Node inserted successfully!\n";
                }
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> value;

                if (search(root, value))
                    cout << "Value found!\n";
                else
                    cout << "Value not found!\n";

                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> value;

                if (search(root, value)) {
                    root = deleteNode(root, value);
                    cout << "Node deleted successfully!\n";
                }
                else {
                    cout << "Value not found!\n";
                }
                break;

            case 4:
                cout << "Inorder: ";
                inorder(root);
                cout << endl;
                break;

            case 5:
                cout << "Preorder: ";
                preorder(root);
                cout << endl;
                break;

            case 6:
                cout << "Postorder: ";
                postorder(root);
                cout << endl;
                break;

            case 7:
                display(root);
                break;

            case 8: {
                string line;

                cout << "Enter values separated by commas or spaces:\n";

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, line);

                for (char& ch : line) {
                    if (ch == ',')
                        ch = ' ';
                }

                stringstream ss(line);
                int inserted = 0;

                while (ss >> value) {
                    if (!search(root, value)) {
                        root = insert(root, value);
                        inserted++;
                    }
                    else {
                        cout << value << " already exists, skipped.\n";
                    }
                }

                cout << inserted << " node(s) inserted successfully!\n";
                break;
            }

            case 0:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    freeTree(root);

    return 0;
}
