import random
import subprocess
import math


class Node:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None

class BST:
    def __init__(self):
        self.root = None

    def insert(self, val):
        if self.root is None:
            self.root = Node(val)
            return True
        curr = self.root
        while True:
            if val < curr.val:
                if curr.left: curr = curr.left
                else:
                    curr.left = Node(val)
                    return True
            elif val > curr.val:
                if curr.right: curr = curr.right
                else:
                    curr.right = Node(val)
                    return True
            else :
                return False

    def generate_random(self, n, value_range=(0,100)):
        values = random.sample(range(*value_range), n)
        for v in values: self.insert(v)
        return values

    # ---- Safe recursive traversals using inner helpers ----
    def inorder(self):
        def _inorder(node):
            if node is None:
                return []
            return _inorder(node.left) + [node.val] + _inorder(node.right)
        return _inorder(self.root)

    def preorder(self):
        def _preorder(node):
            if node is None:
                return []
            return [node.val] + _preorder(node.left) + _preorder(node.right)
        return _preorder(self.root)

    def postorder(self):
        def _postorder(node):
            if node is None:
                return []
            return _postorder(node.left) + _postorder(node.right) + [node.val]
        return _postorder(self.root)

    def print_traversals(self):
        print("Inorder   :", self.inorder())
        print("Preorder  :", self.preorder())
        print("Postorder :", self.postorder())

    def random_traversal_sum(self):
        """Randomly traverses the tree from root to leaf and returns the sum of visited node values."""
        if not self.root:
            return 0

        node = self.root
        total = 0

        while node:
            total += node.val
            # Stop if leaf node
            if not node.left and not node.right:
                break
            # Randomly choose next direction among existing children
            if node.left and node.right:
                node = random.choice([node.left, node.right])
            elif node.left:
                node = node.left
            else:
                node = node.right

        return total

    # ---- find all root->leaf paths that sum to target ----
    def find_paths_with_sum(self, target):
        paths = []
        def dfs(node, path, s):
            if node is None:
                return
            path.append(node.val)
            s += node.val
            if node.left is None and node.right is None:
                if s == target:
                    paths.append(list(path))
            else:
                dfs(node.left, path, s)
                dfs(node.right, path, s)
            path.pop()
        dfs(self.root, [], 0)
        return paths

    # ---- pretty print tree ----
    def print_tree(self, node=None, indent=0):
        if node is None:
            node = self.root
        if not node:
            return
        self.print_tree(node.right, indent+4)
        print(" " * indent + str(node.val))
        self.print_tree(node.left, indent+4)
    
    def build_from_preorder(self, preorder):
        """Rebuilds the BST from a preorder traversal list."""
        index = [0]  # mutable index reference

        def build(min_val, max_val):
            if index[0] >= len(preorder):
                return None

            key = preorder[index[0]]
            # skip values outside this subtree's range
            if not (min_val < key < max_val):
                return None

            node = Node(key)
            index[0] += 1

            node.left = build(min_val, key)
            node.right = build(key, max_val)
            return node

        self.root = build(-math.inf, math.inf)

    def delete(self, key):
        """Deletes a node with value 'key' from the BST.
        Returns True if deleted, False if not found.
        """
        deleted = False

        def _delete(node, key):
            nonlocal deleted
            if not node:
                return None

            if key < node.val:
                node.left = _delete(node.left, key)
            elif key > node.val:
                node.right = _delete(node.right, key)
            else:
                deleted = True  # found the node
                # Case 1: no child
                if not node.left and not node.right:
                    return None
                # Case 2: one child
                if not node.left:
                    return node.right
                if not node.right:
                    return node.left
                # Case 3: two children
                succ = node.right
                while succ.left:
                    succ = succ.left
                node.val = succ.val
                node.right = _delete(node.right, succ.val)

            return node

        self.root = _delete(self.root, key)
        return deleted


if __name__ == "__main__":
    
    n = 100
    nb_tests = 100
    for i in range(nb_tests):
        bst = BST()
        vals = bst.generate_random(n, (1,2*n))
        nb_ops = random.randint(5, 10)
        input = f"{nb_ops + 1}\n"
        output = ""
        preorder_trav = random.randint(0,1)
        if preorder_trav :
            preorder = bst.preorder()
            input += "PRE " + f"{n} " + " ".join(map(str, preorder)) + "\n"
        else :
            postorder = bst.postorder()
            input += "POS " + f"{n} " + " ".join(map(str, postorder)) + "\n"
        
        for i in range(nb_ops) :
            choice = random.randint(1,3)
            if choice == 1:
                input_val = random.randint(1, 5*n)
                input+= f"INSERT {input_val}\n"
                inserted = bst.insert(input_val)
                if not inserted:
                    output+= f"ERROR: INSERT {input_val}\n"
            if choice == 2:
                delete_val = random.randint(1, 5*n)
                input+= f"DELETE {delete_val}\n"
                deleted = bst.delete(delete_val)
                if not deleted :
                    output+= f"ERROR: DELETE {delete_val}\n"
            if choice == 3:
                pick_existing = random.randint(0,1)
                if pick_existing:
                    sum_val = bst.random_traversal_sum()
                else :
                    sum_val = random.randint(n, 8*n)
                input += f"PATH {sum_val}\n"
                paths = bst.find_paths_with_sum(sum_val)
                if paths :
                    for path in paths:
                        output += f"Distance: {len(path)-1}\n" + "Path: " + " ".join(map(str, path)) + " \n"
                else :
                    output += f"ERROR: PATH {sum_val}\n"
        

        subprocess.run([f"./task2.exe > output2.txt"], input = input, text = True, shell = True, check = True)
        with open("./output2.txt", "r") as file : 
            cpp_output = file.read()

        if (cpp_output.strip() != output.strip()) :
            with open("./input2.txt", "w") as file:
                file.write(input)
            with open("./output2.txt", "w") as file :
                file.write("Python output : \n")
                file.write(output)
                file.write("Cpp output : \n")
                file.write(cpp_output)
            raise ValueError(f"Found mismatch at test case {i}. Wrote test case and outputs to input2.txt and output2.txt")
    
    print(f"Ran {nb_tests} tests without finding a mismatch.")

    
    
