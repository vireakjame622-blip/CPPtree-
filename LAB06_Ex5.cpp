#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <algorithm>

using namespace std;

class Node{
    public:
    Node* left;
    Node* right;
    int data;
    Node(int value){
        left = NULL;
        right = NULL;
        data = value;
    }
};

class tree{
    public:
    Node* root;
    tree(){
        root = NULL;
    }
    void insert(int value){
        Node* newNode = new Node(value);
        if(root == NULL){
            root = newNode;
        }else{
            Node* current = root;
            while(true){
                if(value < current->data){
                    if(current->left == NULL){
                        current->left = newNode;
                        break;
                    }else{
                        current = current->left;
                    }
                }
                if(value > current->data){
                    if(current->right == NULL){
                        current->right = newNode;
                        break;
                    }else{
                        current = current->right;
                    }
                }
            }
        }
    }
    void preorder(Node* root){
         if(root!=NULL){ 
            cout<<root->data <<" "; 
            preorder(root->left); 
            preorder(root->right); 
        }
    }
    void displayPreorder(){
        cout<<"Preorder Traversal: ";
        preorder(root);
        cout<<endl;
    }
    void inorder(Node* root){
        if(root!=NULL){ 
            inorder(root->left); 
            cout<<root->data <<" "; 
            inorder(root->right); 
        }
    }
    void displayInorder(){
        cout<<"Inorder Traversal: ";
        inorder(root);
        cout<<endl;
    }
    void postorder(Node* root){
        if(root != NULL){
            postorder(root->left);
            postorder(root->right);
            cout<<root->data<<" ";
        }
    }
    void displayPostorder(){
        cout<<"Postorder Traversal: ";
        postorder(root);
        cout<<endl;
    }
    void search(Node* root, int value){
        if(root == NULL){
            cout<<"The data "<<value<<" is not found in the tree"<<endl;
        }else if(root->data == value){
            cout<<"The data "<<value<<" is found in the tree"<<endl;
        }else if(value < root->data){
            search(root->left, value);
        }else{
            search(root->right, value);
        }
    }

         
};

int main(){
    int num[100];
    for(int i = 1; i <= 100; i++){
        num[i-1] = i;
    }
    shuffle(num, num+100, default_random_engine());

    ofstream outfile("Lab05_Ex5.csv", ios::out);

    if(!outfile){
    cout << "Cannot open output file!";
    return 1;
    }

    for(int i = 1; i <= 100; i++){
        outfile << num[i-1] << endl;
    }
    cout<<"successfully generate 100 random number"<<endl;
    outfile.close();

    ifstream infile("Lab05_Ex5.csv", ios::in);
    tree myTree;
    int value;
    string line;
    while(getline(infile, line)){
        value = stoi(line);
        myTree.insert(value);
    }
    infile.close();

    myTree.displayPreorder();
    myTree.displayInorder();
    myTree.displayPostorder();
    myTree.search(myTree.root, 50);
    myTree.search(myTree.root, 101);
}
