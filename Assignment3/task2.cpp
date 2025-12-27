#include <iostream>
#include <string>
#include "task2.h" 

#define MAX_PATH_LEN 200

struct PathResult {
    int distance;
    std::string path_str;
};

/* This is given function. DO NOT MODIFY THIS FUNCTION */
BST::BST() : root_(nullptr) {}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
BST::~BST() {
    clear(root_);
    root_ = nullptr;
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
void BST::clear(Node* p) {
    if (!p) return;
    clear(p->left);
    clear(p->right);
    delete p;
}

int max(int a, int b) { return (a > b) ? a : b; }

// FIX 1: Corrected get_height base case for accurate height calculation (0 for leaf)
int get_height(Node * node) {
    if (node == nullptr) return -1; // Use -1 for a null node
    return 1 + max(get_height(node->left), get_height(node->right));
}


void insert_rec(Node* node, int x) {
    if (x > node->data) {
        if (node->right == nullptr) {
            node->right = new Node(x, node);
        } else {
            insert_rec(node->right, x);
        }
    } else if (x < node->data) {
        if (node->left == nullptr) {
            node->left = new Node(x, node);
        } else {
            insert_rec(node->left, x);
        }
    } else {
        std::cout << "ERROR: INSERT " << x << std::endl;
    }
}



void BST::erase_rec(Node *& node, int x, bool &success) {
    if (node == nullptr) {
        success = false;
        return;
    }

    if (x < node->data) {
        erase_rec(node->left, x, success);
    } else if (x > node->data) {
        erase_rec(node->right, x, success);
    } else {
        success = true;

        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            node = nullptr;
        } else if (node->left == nullptr) {
            Node* temp = node;
            node = node->right;
            if (node) node->parent = temp->parent; 
            delete temp;
        } else if (node->right == nullptr) {
            Node* temp = node;
            node = node->left;
            if (node) node->parent = temp->parent;
            delete temp;
        } else {
            Node* temp = node->right;
            while (temp->left != nullptr) {
                temp = temp->left;
            }
            node->data = temp->data;
            erase_rec(node->right, temp->data, success);
        }
    }
}

void BST::insert(int x) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    if (root_ == nullptr)
        root_ = new Node(x, nullptr);
    else
        insert_rec(root_, x);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void BST::erase(int x) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    bool success = false;
    erase_rec(root_, x, success); 
    if (!success)
        std::cout << "ERROR: DELETE " << x << std::endl;
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////

}

Node * build_from_pre_rec(Node* ancestor, const int * a, int start_index, int end_index) {
    if (start_index > end_index) return nullptr;

    int node_value = a[start_index];
    Node * node = new Node(node_value, ancestor);

    if (start_index == end_index) return node;

    int transition = start_index + 1;
    for (; transition <= end_index && a[transition] < node_value; transition++) {} 

    node->left = build_from_pre_rec(node, a, start_index+1, transition-1);
    node->right = build_from_pre_rec(node, a, transition, end_index);
    return node;
}

Node * build_from_post_rec(Node* ancestor, const int * a, int start_index, int end_index) {
    if (start_index > end_index) return nullptr;

    int node_value = a[end_index];
    Node * node = new Node(node_value, ancestor);

    if (start_index == end_index) return node;

    int transition = end_index - 1;
    for (; transition >= start_index && a[transition] > node_value; transition--) {} 

    node->left = build_from_post_rec(node, a, start_index, transition);
    node->right = build_from_post_rec(node, a, transition+1, end_index-1);
    return node;
}

void BST::build_from_preorder(const int* a, int n) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    root_ = build_from_pre_rec(nullptr, a, 0, n-1);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void BST::build_from_postorder(const int* a, int n) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
    root_ = build_from_post_rec(nullptr, a, 0, n-1);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}


void find_paths_dfs(
    Node* node, 
    int target, 
    int current_sum, 
    int current_distance, 
    PathResult results[], 
    int& results_index, 
    int current_path[], 
    int path_len) 
{
    if (node == nullptr) {
        return;
    }

    current_sum += node->data;
    
    if (path_len < MAX_PATH_LEN) {
        current_path[path_len] = node->data;
        path_len++;
    } else {
        return;
    }

    if (node->left == nullptr && node->right == nullptr) {
        if (current_sum == target) {
            if (results_index < MAX_PATH_LEN) { 
                results[results_index].distance = current_distance;
                results[results_index].path_str = "Path: " + std::to_string(current_path[0]);
                for (int i = 1; i < path_len; ++i) {
                    results[results_index].path_str += " " + std::to_string(current_path[i]);
                }
                results_index++;
            }
        }
    } else {
        find_paths_dfs(node->left, target, current_sum, current_distance + 1, results, results_index, current_path, path_len);
        find_paths_dfs(node->right, target, current_sum, current_distance + 1, results, results_index, current_path, path_len);
    }
}

void BST::path_sum_distance(int target) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////

    PathResult results[MAX_PATH_LEN];
    int results_index = 0;

    int current_path[MAX_PATH_LEN];
    int path_len = 0; 

    find_paths_dfs(root_, target, 0, 0, results, results_index, current_path, path_len); 

    if (results_index == 0) {
        std::cout << "ERROR: PATH " << target << std::endl;
    } else {
        // Output results
        for (int i = 0; i < results_index; i++) {
            std::cout << "Distance: " << results[i].distance << std::endl;
            std::cout << results[i].path_str << std::endl; 
        }
    }
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int main() {
    int N;
    if (!(std::cin >> N)) return 0;

    std::string first_command;
    int arr_len;
    if (!(std::cin >> first_command >> arr_len)) return 0;

    int* arr = nullptr;
    if (arr_len > 0) {
        arr = new int[arr_len];
        for (int i = 0; i < arr_len; ++i) std::cin >> arr[i];
    }

    BST bst;

    if (first_command == "POS") {
        bst.build_from_postorder(arr, arr_len);
    }
    else if (first_command == "PRE") {
        bst.build_from_preorder(arr, arr_len);
    }
    else {
        if (arr) delete[] arr;
        return 0;
    }
    if (arr) { delete[] arr; arr = nullptr; }

    for (int i = 1; i < N; ++i) {
        std::string cmd;
        if (!(std::cin >> cmd)) break;

        if (cmd == "INSERT") {
            int x; std::cin >> x;
            bst.insert(x);
        }
        else if (cmd == "DELETE") {
            int x; std::cin >> x;
            bst.erase(x);
        }
        else if (cmd == "PATH") {
            int target; std::cin >> target;
            bst.path_sum_distance(target);
        }
    }

    return 0;
}