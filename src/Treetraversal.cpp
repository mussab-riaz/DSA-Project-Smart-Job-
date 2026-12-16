#include <iostream>
#include <string>
using namespace std;
struct CandidateNode {
    int candidateId;
    string candidateName;
    CandidateNode* left;
    CandidateNode* right;  
    CandidateNode(int id, string name) {
        candidateId = id;
        candidateName = name;
        left = nullptr;
        right = nullptr;
    }
};
class CandidateBST {
private:
    CandidateNode* root;
    CandidateNode* insert(CandidateNode* node, int id, string name) {
        if (node == nullptr) {
            return new CandidateNode(id, name);
        }

        if (id < node->candidateId) {
            node->left = insert(node->left, id, name);
        } else if (id > node->candidateId) {
            node->right = insert(node->right, id, name);
        }
        return node;
    }
    void preorderTraversal(CandidateNode* node) const {
        if (node == nullptr) return;
        cout << node->candidateId << " - " << node->candidateName << '\n';
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
    void inorderTraversal(CandidateNode* node) const {
        if (node == nullptr) return;
        inorderTraversal(node->left);
        cout << node->candidateId << " - " << node->candidateName << '\n';
        inorderTraversal(node->right);
    }
    void postorderTraversal(CandidateNode* node) const {
        if (node == nullptr) return;
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        cout << node->candidateId << " - " << node->candidateName << '\n';
    }
    void deleteTree(CandidateNode* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
public:
    CandidateBST() : root(nullptr) {}
    void insertCandidateBST(int id, string name) {
        root = insert(root, id, name);
    }
    void preorderTraversal() const {
        cout << "Preorder (Root -> Left -> Right):\n";
        preorderTraversal(root);
    }
    void inorderTraversal() const {
        cout << "Inorder (Left -> Root -> Right):\n";
        inorderTraversal(root);
    }
    void postorderTraversal() const {
        cout << "Postorder (Left -> Right -> Root):\n";
        postorderTraversal(root);
    }    
    ~CandidateBST() {
        deleteTree(root);
    }
};