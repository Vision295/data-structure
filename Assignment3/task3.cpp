#include "task3.h"
#include <string>
#include <iostream>
using namespace std;

bool AVL::empty() {
    // Input: none (operates on the implicit AVL tree state).
    // Output: boolean that is true when the tree has no root node.

    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	return _root == nullptr;
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void AVL::free_tree(Node* cur) {
    // Input: pointer to the current subtree root that should be released.
    // Output: none (cleans up nodes via side-effects and recursion).

    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	if (cur == nullptr) return;
	free_tree(cur->left);
	free_tree(cur->right);
	delete cur;
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

int AVL::h(Node* x) { 
    // Input: pointer to a node whose height is requested (may be null).
    // Output: height value; use -1 when the node pointer is null to match AVL definitions.
    
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	if (x == nullptr) return -1;
	return 1 + max(h(x->left), h(x->right));
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

int AVL::bf(Node* x) {
    // Input: pointer to a node whose balance factor you need to compute.
    // Output: integer difference between left and right subtree heights (0 when node is null).
    
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	if (x == nullptr)
		return 0;
	return h(x->left) - h(x->right);
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void AVL::right_rotation(Node*& a) {
    Node* b = a->left;
	Node* b_r;
	b_r = b->right;

    b->right = a;
    a->left = b_r;

    a->height = 1 + std::max(h(a->left), h(a->right));
    b->height = 1 + std::max(h(b->left), h(b->right));

    a = b; 
}

void AVL::left_rotation(Node*& a) {
    Node* b = a->right;
	Node* b_l;
	b_l = b->left;

    b->left = a;
    a->right = b_l;

    a->height = 1 + std::max(h(a->left), h(a->right));
    b->height = 1 + std::max(h(b->left), h(b->right));

    a = b; 
}

Node* AVL::balance(Node* root) {
	if (root == nullptr) return nullptr;
	// 4 cases : RR, LR, RL, LL
	if (bf(root) > 1 && bf(root->left) > 0) {
		// LL
		right_rotation(root);
	} else if (bf(root) > 1 && bf(root->left) < 0) {
		// LR = LL + RR
		left_rotation(root->left);
		right_rotation(root);
	} else if (bf(root) < -1 && bf(root->right) > 0) {
		// RL = RR + LL
		right_rotation(root->right);
		left_rotation(root);
	} else if (bf(root) < -1 && bf(root->right) < 0) {
		// RR
		left_rotation(root);
	}
	return root;
}

void AVL::insert_key(int key) {
	_root = _insert_key(_root, key);
}


Node* AVL::_insert_key(Node* cur, int key) {
    // Input: current subtree root and key to insert.
    // Output: pointer to the subtree root after inserting the key and restoring balance.
    
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	if (cur == nullptr)
		return new Node(key);
	if (cur->key == key)
		cur->count++;
	if(cur->key < key) 
		cur->right = _insert_key(cur->right, key);
	if (cur->key > key) 
		cur->left =  _insert_key(cur->left, key);

	cur->height = 1 + std::max(h(cur->left), h(cur->right));
	return balance(cur);	
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}

void AVL::delete_key(int key) {
	_root = _delete_key(_root, key);
}


void erase(Node *& node) {
    if (node == nullptr) return;
	if (node->left == nullptr && node->right == nullptr) {
		delete node;
		node = nullptr;
	} else if (node->left == nullptr) {
		Node* temp = node;
		node = node->right;
		delete temp;
	} else if (node->right == nullptr) {
		Node* temp = node;
		node = node->left;
		delete temp;
	} else {
		Node* temp = node->right;
		while (temp->left != nullptr) {
			temp = temp->left;
		}
		node->key = temp->key;
		erase(node->right);
	}
}



Node* AVL::_delete_key(Node* cur, int key) {
    // Input: current subtree root and key to remove from the AVL tree.
    // Output: pointer to the subtree root after deletion and rebalancing.
    
    /////////////////////////////////////////////////////////
    //////////  TODO: Implement From Here      //////////////
	if (cur == nullptr)
		return nullptr;
	if (key < cur->key) 
        cur->left = _delete_key(cur->left, key);
    else if (key > cur->key) 
        cur->right = _delete_key(cur->right, key);
	else if (cur->key == key) {
		if (cur->count > 1)
			cur->count--;
		else
			erase(cur);
	}

	if (cur == nullptr) return nullptr;
	cur->height = 1 + std::max(h(cur->left), h(cur->right));
	return balance(cur);	
    ///////////      End of Implementation      /////////////
    /////////////////////////////////////////////////////////
}


/////////////////////////////////////////////////////////
//////////  You can implement any other functions ////////

///////////      End of Implementation      /////////////
/////////////////////////////////////////////////////////

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int node_height(Node* node) { 
  return node ? node->height : -1; 
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
void print_AVL(AVL& tree) {
	if (tree.empty()) {
		std::cout << "EMPTY\n";
		return;
	}

	struct Frame {Node* node; int depth; };
	static Frame stack[MAX_NODES];
	static Node* nodes[MAX_NODES];
	static int depths[MAX_NODES];
	static std::string labels[MAX_NODES];
	static int column_of[MAX_NODES];
	static std::string lines[MAX_NODES];

	int top = 0;
	int count = 0;
	int max_depth = 0;
	int max_len = 0;

	Node* cur = tree.root();
	int depth = 0;
	while (cur) {
		stack[top++] = Frame{cur, depth};
		cur = cur->left;
		++depth;
	}

	while (top > 0) {
		Frame frame = stack[--top];
		Node* node = frame.node;
		int dep = frame.depth;

		nodes[count] = node;
		depths[count] = dep;
		if (dep > max_depth) max_depth = dep;

		std::string label = std::to_string(node->key);
		label.push_back('(');
		label += std::to_string(node_height(node->left) - node_height(node->right));
		label.push_back(',');
		label += std::to_string(node->count);
		label.push_back(')');
		labels[count] = label;
		if (static_cast<int>(label.size()) > max_len) max_len = static_cast<int>(label.size());

		Node* right = node->right;
		int next_depth = dep + 1;
		while (right) {
			stack[top++] = Frame{right, next_depth};
			right = right->left;
			++next_depth;
		}

		++count;
	}

	if (max_len < 3) max_len = 3;
	int CELL = max_len;
	int GAP = 2;
	int COLS = count * (CELL + GAP) - GAP;
	int ROWS = max_depth * 2 + 1;

	for (int i = 0; i < count; ++i) {
		column_of[i] = i * (CELL + GAP) + (CELL / 2);
	}

	for (int r = 0; r < ROWS; ++r) {
		lines[r].assign(COLS, ' ');
	}

	for (int i = 0; i < count; ++i) {
		int row = depths[i] * 2;
		int col = column_of[i];
		std::string& label = labels[i];
		int start = col - static_cast<int>(label.size()) / 2;
		if (start < 0) start = 0;
		if (start + static_cast<int>(label.size()) > COLS) continue;
		for (int j = 0; j < static_cast<int>(label.size()); ++j) {
			lines[row][start + j] = label[j];
		}
	}

	auto find_index = [&](Node* target) -> int {
		if (!target) return -1;
		for (int i = 0; i < count; ++i) if (nodes[i] == target) return i;
		return -1;
	};

	for (int i = 0; i < count; ++i) {
		int connector_row = depths[i] * 2 + 1;
		if (connector_row >= ROWS) continue;
		int parent_col = column_of[i];

		int left_idx = find_index(nodes[i]->left);
		if (left_idx != -1) {
			int mid = (parent_col + column_of[left_idx]) / 2;
			if (mid >= 0 && mid < COLS) lines[connector_row][mid] = '/';
		}

		int right_idx = find_index(nodes[i]->right);
		if (right_idx != -1) {
			int mid = (parent_col + column_of[right_idx]) / 2;
			if (mid >= 0 && mid < COLS) lines[connector_row][mid] = '\\';
		}
	}

	for (int r = 0; r < ROWS; ++r) {
		int last = COLS - 1;
		while (last >= 0 && lines[r][last] == ' ') --last;
		if (last < 0) std::cout << '\n';
		else std::cout << lines[r].substr(0, last + 1) << '\n';
	}
}

/* This is given function. DO NOT MODIFY THIS FUNCTION */
int main() {
	int Q;
	if (!(std::cin >> Q)) return 0;
	AVL tree;
	for (int i = 0; i < Q; ++i) {
		std::string op;
		int x;
		if (!(std::cin >> op >> x)) break;
		std::cout << "Operation: " << op << " " << x << "\n";
		if (op == "INSERT") {
			tree.insert_key(x);
			print_AVL(tree);
		} else if (op == "DELETE") {
			tree.delete_key(x);
			print_AVL(tree);
		}
		std::cout << "--------------------\n";
	}
	return 0;
}