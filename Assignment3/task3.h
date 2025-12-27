#pragma once
// ==================== AVL Header ====================
static constexpr int MAX_NODES = 200000;

struct Node {
    Node(int k): key(k), count(1), left(nullptr), right(nullptr) {}
    int key;
    int count;
    int height;
    Node* left;
    Node* right;
    Node* parent;
    /* Add public members if required*/
};

class AVL {
public:
    AVL():_root(nullptr) {};
    ~AVL(){ clear(); };
    Node* root() const { return _root; }
    
    bool empty(); // is tree empty?
    void insert_key(int key); // insert key into the AVL tree
    void delete_key(int key); // delete key from the AVL tree
    /* Add public members if required*/
    Node* balance(Node* root);
    void left_rotation(Node* &node);
    void right_rotation(Node* &node);

private:
    Node* _root;

    static int h(Node* x);  // height of node x
    static int bf(Node* x); // balance factor of node x

    Node* _insert_key(Node* cur, int key); // insert key into subtree rooted at cur
    Node* _delete_key(Node* cur, int key); // delete key from subtree rooted at cur

    static void free_tree(Node* cur); // free memory of subtree rooted at cur
    void clear() {
      free_tree(_root);
      _root = nullptr;
    }

    /* Add private members if required*/

};

/////////////////////////////////////////////////////////
//////////  You can implement any other codes   /////////
//////////  Except for including STL libraries  ///////// 

///////////      End of Implementation      /////////////
/////////////////////////////////////////////////////////