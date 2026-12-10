#include <iostream>
#include <algorithm>
#include <fstream>
#include <string>
#include<ctime>
#include<stdlib.h>

using namespace std;

void genId(int volume){
    int* ids = new int[volume];
    for (int i = 0; i < volume; i++) {
        ids[i] = rand()%(100-2+1)+2;
    }



    ofstream out("citizens_ID.csv");
    out << "citizen_id\n";
    for (int i = 0; i < volume; i++) {
        out << ids[i] << '\n';
    }
    out.close();
    delete[] ids;
}

class Node{
public:
    int data;
    Node* left;
    Node* right;
    Node(int newData){
        data = newData;
        left = nullptr;
        right = nullptr;
    }
};

class Tree{
public:
    Node* root;
    Tree(){
        root = nullptr;
    }
    Node* insert(Node* node, int data){
        if(node == nullptr){
            return new Node(data);
        }
        else if(data < node->data){
            node->left = insert(node->left, data);
        }
        else if(data > node->data){
            node->right = insert(node->right, data);
        }
        return node;
    }
    
    void inorder(Node* node){
        if(node != nullptr){
            inorder(node->left);
            cout << node->data << "->";
            inorder(node->right);
        }
    }
    
    
};

int main() {
    genId(100);

    ifstream file("citizens_ID.csv");
    if (!file) {
        cout << "Cannot open file!" << endl;
        return 1;
    }

    string header;
    getline(file, header);        

    Tree tree;
    int id, count = 0;
    while (file >> id) {
        tree.root = tree.insert(tree.root, id);
        count++;
    }
    file.close();
    cout << count << " IDs inserted into BST." << endl;

    tree.inorder(tree.root);
    
       

    return 0;
}