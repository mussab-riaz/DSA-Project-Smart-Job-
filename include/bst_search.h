#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>

struct TreeNode {
    int data;
    std::string name;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val, std::string n) : data(val), name(n), left(nullptr), right(nullptr) {}
};

class BinaryTree {
private:
    TreeNode* root;
    TreeNode* search(TreeNode* node, int targetId); 

public:
    BinaryTree();
    TreeNode* search(int targetId);                
    void setRoot(TreeNode* r) { root = r; }        
};

#endif