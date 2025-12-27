#include <iostream>
#include <string>
#include "task2.h"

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

int max(int a, int b) { return (a>b)?a:b; }

int get_height(Node * node) {
    if (node == nullptr) return 0;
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

Node * get_left_most_childs_parent(Node * node) {
    if (node->left != nullptr)
        return get_left_most_childs_parent(node->left);
    else 
        return node;
}

void delete_and_update_parent_rec(Node * root, Node * node) {
    if (!root->right && !root->left) return;
    if (root->left) {
        if (root->left == node) {
                delete node;
                root->left = nullptr;
        } else 
            delete_and_update_parent_rec(root->left, node);
    }
    if (root->right) {
        if (root->right == node) {
            delete node;
            root->right = nullptr;
        } else 
            delete_and_update_parent_rec(root->right, node);
    }
}

void BST::delete_and_update_parent(Node * node) {
    if (node == root_) {
        clear(node);
    }
    Node * fake_root = root_;
    delete_and_update_parent_rec(fake_root, node);
}

void BST::erase_rec(Node * node, int x, bool &success) {

    // need to check error
    if (node == nullptr) return;
    if (node->data != x) {
        erase_rec(node->right, x, success);
        erase_rec(node->left, x, success);
        return;
    } else {
        success = true;
    }

    if (node->right == nullptr && node->left == nullptr) {
        delete_and_update_parent(node);
    } else if (node->right != nullptr && node->left == nullptr) {
        Node* temp = node;
        node = node->right;
        delete_and_update_parent(temp);
    } else if (node->left != nullptr && node->right == nullptr) {
        Node* temp = node;
        node = node->left;
        delete_and_update_parent(temp);
    } else {
        Node * right_most = get_left_most_childs_parent(node->right);
        node->data = right_most->data;
        erase_rec(right_most, right_most->data, success);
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

    node->left->parent = node; node->right->parent = node;
    node->left = build_from_post_rec(ancestor, a, start_index, transition);
    node->right = build_from_post_rec(ancestor, a, transition+1, end_index-1);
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

void fill_children_list(Node * node, Node ** children_list, int &index, int size) {
    if (node == nullptr) return;

    // leaf check
    if (node->left == nullptr && node->right == nullptr) {
        std::cout << "index : " << index << ", value : " << node->data << std::endl;
        if (index < size) {
            children_list[index++] = node;
        }
        return;
    }

    if (node->left != nullptr)  fill_children_list(node->left, children_list, index, size);
    if (node->right != nullptr) fill_children_list(node->right, children_list, index, size);
}

std::string find_path(Node * node, int target) {
    std::string result;
    int path_sum = 0;
    int distance = 0;
    while (node->parent != nullptr && path_sum < target) {
        path_sum += node->data;
        result.push_back(' ');
        result += std::to_string(node->data);
        node = node->parent;
        distance++;
    }

    if (path_sum == target)
        return  "Distance: " + std::to_string(distance) + "\nPath:" + result;
    return "";
}

void fill_paths_list(Node ** children_list, std::string * paths, int &index, int size, int target) {
    std::string result;
    for (int i = 0; i < size; i++) {

        if (children_list[i] == nullptr)
            continue;


        std::string result = find_path(children_list[i], target);

        if (!result.empty()) {
            if (index >= size) return;
            paths[index++] = result;
        }
    }
}

void BST::path_sum_distance(int target) {
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////

    // first create a list of leaves
    // then apply a function on each leaves to backtrack for a path
    int max_height = get_height(root_);
    int max_list_size = 1; 
    for (int i = 0; i < max_height; i++)    max_list_size *= 2;

    Node* children_list[max_list_size];
    for (int i = 0; i < max_list_size; i++)    children_list[i] = nullptr;
    int children_list_index = 0;
    fill_children_list(root_, children_list, children_list_index, max_list_size);    
    
    std::string paths[max_list_size];
    int paths_list_index = 0;
    fill_paths_list(children_list, paths, paths_list_index, max_list_size, target);

    if (paths_list_index == 0)
        std::cout << "ERROR: " << target << std::endl;
        return;

    for (int i = 0; i < paths_list_index; i++) {
        std::cout << paths[i] << std::endl;
    }

    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

/* Add public or private members if required*/

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int main() {
    int N;
    BST b;

    const int pre[] = {10, 6, 3, 1, 2, 4, 5, 9, 7, 8, 10};
    b.build_from_preorder(pre, 11);
    b.path_sum_distance(2);

    return 0;
}