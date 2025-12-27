#ifndef TASK2_H
#define TASK2_H

#include <iostream>
#include <string>

struct Node {
    int data;
    Node* left;
    Node* right;
    Node* parent;
    Node(int val, Node * ancestor){
        data = val;
        left = nullptr;
        right = nullptr;
        parent = ancestor;
    }
};

class BST {
public:
    BST();
    ~BST();

    void insert(int x);
    void erase(int x);
    void path_sum_distance(int target);

    void build_from_preorder(const int* a, int n);
    void build_from_postorder(const int* a, int n);
    /* Add public members if required*/

private:
    Node* root_;
    void clear(Node* p);
    void delete_and_update_parent(Node * node);
    void erase_rec(Node* &node, int x, bool &success);
    /* Add private members if required*/
};

#endif