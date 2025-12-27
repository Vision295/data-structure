#include "ds.h"
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// g++ -std=c++11 -o task1 task1.cpp

int findIndex(int* arr, int elem, int start, int end) {
    for (int i = start; i <= end; i++) {
        if (elem == arr[i]) 
            return i;
    }
    return -1;
}


Node* nodeFromInPre(int* inorder, int* preorder, int startIn, int endIn, int& indexPre) {

    if (endIn < startIn) return nullptr;
    Node * root = new Node(preorder[indexPre++]);
    if (endIn == startIn) return root;

    int inIndex = findIndex(inorder, root->value, startIn, endIn+1);
    root->left =  nodeFromInPre(inorder, preorder, startIn, inIndex-1, indexPre);
    root->right = nodeFromInPre(inorder, preorder, inIndex+1, endIn, indexPre);

    return root;
}

Node* nodeFromInPost(int* inorder, int* postorder, int startIn, int endIn, int& sizePost) {

    if (startIn > endIn) return nullptr;
    Node* root = new Node(postorder[sizePost--]);
    if (startIn == endIn) return root; 

    int inIndex = findIndex(inorder, root->value, startIn, endIn);

    root->right = nodeFromInPost(inorder, postorder, inIndex + 1, endIn, sizePost);
    root->left  = nodeFromInPost(inorder, postorder, startIn, inIndex - 1, sizePost);

    return root;
}


void BinaryTree::buildFromInPre(int* inorder, int* preorder, int n) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////

    int preIndex = 0;
    this->_root = nodeFromInPre(inorder, preorder, 0, n-1, preIndex);
    
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void BinaryTree::buildFromInPost(int* inorder, int* postorder, int n) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////

    int postIndex = n-1;
    this->_root = nodeFromInPost(inorder, postorder, 0, n-1, postIndex);

    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

int maxInt(int a, int b) {
    return (a>=b) ? a : b;
}

int intPow(int a, int b) {
    int result = 1;
    for (int i = 0; i < b; ++i)
        result *= a;
    return result;
}

int getHeight(Node * node) {
    if (node == nullptr) return 0;
    return 1 + maxInt(getHeight(node->left), getHeight(node->right));
}


Node* setNodeLevel(Node* root) {
    if (!root) return nullptr;
    Queue q;  
    q.enqueue(root);
    root->level = 0;
    while (!q.isEmpty()) {
        Node* node = q.dequeue();
        if (node->left) {
            node->left->level = node->level + 1;
            q.enqueue(node->left);
        }
        if (node->right) {
            node->right->level = node->level + 1;
            q.enqueue(node->right);
        }
    }
    return root;
}


Node * setNodeColumn(Node * node, int &index) {
    if (node == nullptr) return nullptr;
    setNodeColumn(node->left, index);

    node->column = index;
    index++;

    setNodeColumn(node->right, index);
    return node;
}

void initLevels(Node*** levels, int maxHeight) {
    for (int i = 0; i < maxHeight+1; i++) {
        int size = intPow(2, i);
        levels[i] = new Node*[size];
        for (int j = 0; j < size; ++j)
            levels[i][j] = nullptr; // critical: initialize slots
    }
}


void insertTreeInLevels(Node*** levels, Node* node, int maxHeight) {
    int i = 0;
    int stopat = intPow(2, node->level);
    for (; i < stopat && levels[node->level][i] != nullptr; i++) {}
    levels[node->level][i] = node;
    if (node->left != nullptr)
        insertTreeInLevels(levels, node->left, maxHeight);
    if (node->right != nullptr)
        insertTreeInLevels(levels, node->right, maxHeight);
    return;
}

int cmpColumnNodes(Node** nodes, bool computeMax, int maxHeight) {
    int i = 0;
    int maxi = 0;
    int stopat = 0;
    if (nodes[0] != nullptr) {
        maxi = nodes[0]->column;
        stopat = intPow(2, nodes[0]->level);
    }
    for (; nodes[i] != nullptr && i < stopat; i++) {
        if (computeMax) {
            if (nodes[i]->column > maxi)
                maxi = nodes[i]->column;
        } else {
            if (nodes[i]->column < maxi)
                maxi = nodes[i]->column;
        }
    }
    return maxi;
}

void maxWidthNode(Node*** levels, int maxHeight, int &level_out, int &width_out) {
    int* maxWidths = new int[maxHeight];
    for (int i = 0; i < maxHeight; i++) {
        int max = cmpColumnNodes(levels[i], true, maxHeight);
        int min = cmpColumnNodes(levels[i], false, maxHeight);
        maxWidths[i] = max - min;        
    }
    
    for (int i = 0; i < maxHeight; i++) {
        width_out = maxWidths[0];
        level_out = 0;

        for (int i = 1; i < maxHeight; i++) {
            if (maxWidths[i] > width_out) {
                width_out = maxWidths[i];
                level_out = i;
            }
        }
    }
}


void BinaryTree::levelWithMaxWidth(int &level_out, int &width_out) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    int maxHeight = getHeight(this->_root);
    Node*** levels = new Node**[maxHeight];

    int index=0;
    this->_root = setNodeColumn(this->_root, index);
    this->_root = setNodeLevel(this->_root);
    initLevels(levels, maxHeight);
    insertTreeInLevels(levels, this->_root, maxHeight);


    maxWidthNode(levels, maxHeight, level_out, width_out);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
static void parseLineToInts(const string &line, int arr[], int &cnt) {
    cnt = 0;
    int n = (int)line.size();
    int i = 0;
    while (i < n) {
        while (i < n && line[i] == ' ') ++i;
        if (i >= n) break;
        int sign = 1;
        if (line[i] == '-') { sign = -1; ++i; }
        if (i >= n || (line[i] < '0' || line[i] > '9')) {
            // 숫자가 아니면 스킵
            while (i < n && line[i] != ' ') ++i;
            continue;
        }
        int val = 0;
        while (i < n && line[i] >= '0' && line[i] <= '9') {
            val = val * 10 + (line[i] - '0');
            ++i;
        }
        arr[cnt++] = sign * val;
        while (i < n && line[i] == ' ') ++i;
    }
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc < 2) {
        cerr << "Usage: ./task1 <input_file>\n";
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin) {
        cerr << "Failed to open input file.\n";
        return 1;
    }

    ofstream fout("output1.txt");
    if (!fout) {
        cerr << "Failed to create output1.txt\n";
        return 1;
    }

    string kind;
    string lineIn, lineOther;

    // Read inputs
    if (!getline(fin, kind)) return 0;
    if (!getline(fin, lineIn)) return 0;
    if (!getline(fin, lineOther)) return 0;

    int inorder[MAX_SIZE], other[MAX_SIZE];
    int nIn = 0, nOther = 0;
    parseLineToInts(lineIn, inorder, nIn);
    parseLineToInts(lineOther, other, nOther);

    if (nIn != nOther) {
        fout << "0 0";
        return 0;
    }

    // Build tree from traversals
    BinaryTree bt;
    if (kind == "PRE") {
        bt.buildFromInPre(inorder, other, nIn);
    } else { // kind == "POST"
        bt.buildFromInPost(inorder, other, nIn);
    }

    // Calculate level with maximum width
    int level, width;
    bt.levelWithMaxWidth(level, width);
    fout << level << " " << width;

    return 0;
}

// g++ -std=c++11 -o task1 task1.cpp