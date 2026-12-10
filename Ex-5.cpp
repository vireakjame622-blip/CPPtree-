#include <iostream>
#include <algorithm>
#include <fstream>
#include <random>
#include <vector>
using namespace std;

void genId(int volume)
{
    vector<int> ids;
    ids.reserve(volume);
    for (int i = 1; i <= volume; i++)
    {
        ids.push_back(i);
    }

    mt19937 rng(random_device{}());
    shuffle(ids.begin(), ids.end(), rng);

    ofstream out("id.csv");
    for (int id : ids)
    {
        out << id << '\n';
    }
    out.close();
}

class Node
{
public:
    int data;
    Node *left;
    Node *right;
    Node(int data)
    {
        this->data = data;
        left = nullptr;
        right = nullptr;
    }
};

class BST
{
private:
    Node *root;

    void preOrderHelper(Node *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        cout << curr->data << '\n';
        preOrderHelper(curr->left);
        preOrderHelper(curr->right);
    }

    void inOrderHelper(Node *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        inOrderHelper(curr->left);
        cout << curr->data << '\n';
        inOrderHelper(curr->right);
    }

    void postOrderHelper(Node *curr)
    {
        if (curr == nullptr)
        {
            return;
        }
        postOrderHelper(curr->left);
        postOrderHelper(curr->right);
        cout << curr->data << '\n';
    }

public:
    BST()
    {
        root = nullptr;
    }

    void insert(int data)
    {
        Node *temp = new Node(data);
        if (root == nullptr)
        {
            root = temp;
            return;
        }

        Node *curr = root;
        while (true)
        {
            if (data < curr->data)
            {
                if (curr->left == nullptr)
                {
                    curr->left = temp;
                    return;
                }
                curr = curr->left;
            }
            else if (data > curr->data)
            {
                if (curr->right == nullptr)
                {
                    curr->right = temp;
                    return;
                }
                curr = curr->right;
            }
            else
            {
                delete temp;
                return;
            }
        }
    }

    void preOrderDisplay()
    {
        preOrderHelper(root);
    }

    void inOrderDisplay()
    {
        inOrderHelper(root);
    }

    void postOrderDisplay()
    {
        postOrderHelper(root);
    }

    bool search(int target)
    {
        Node *curr = root;
        while (curr != nullptr)
        {
            if (target == curr->data)
            {
                return true;
            }
            else if (target < curr->data)
            {
                curr = curr->left;
            }
            else
            {
                curr = curr->right;
            }
        }
        return false;
    }
};

int main()
{
    genId(10);

    BST tree;

    ifstream readFile("id.csv");
    if (!readFile.is_open())
    {
        cout << "Failed to open id.csv\n";
        return 1;
    }

    int id;
    while (readFile >> id)
    {
        tree.insert(id);
    }
    readFile.close();

    cout << "Pre-order (DLR):\n";
    tree.preOrderDisplay();

    cout << "\nIn-order (LDR):\n";
    tree.inOrderDisplay();

    cout << "\nPost-order (LRD):\n";
    tree.postOrderDisplay();

    int target;
    cout << "\nEnter citizen ID to search: ";
    cin >> target;

    if (tree.search(target))
    {
        cout << target << " exists in the BST.\n";
    }
    else
    {
        cout << target << " does not exist in the BST.\n";
    }

    return 0;
}