import random
import subprocess

class Node:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None
        self.count = 1
        self.height = 0

class AVL:
    def __init__(self):
        self.root = None

    def empty(self):
        return (self.root is None)
    # ---- Helpers ----
    def h(self, node):
        return node.height if node else -1

    def bf(self, node):
        return self.h(node.left) - self.h(node.right) if node else 0

    # ---- Rotations ----
    def leftRotate(self, node):
        y = node.right
        T2 = y.left

        y.left = node
        node.right = T2

        node.height = 1 + max(self.h(node.left), self.h(node.right))
        y.height = 1 + max(self.h(y.left), self.h(y.right))
        return y

    def rightRotate(self, node):
        x = node.left
        T2 = x.right

        x.right = node
        node.left = T2

        node.height = 1 + max(self.h(node.left), self.h(node.right))
        x.height = 1 + max(self.h(x.left), self.h(x.right))
        return x

    # ---- Insert ----
    def insert(self, val):
        def _insert(node, val):
            if node is None:
                return Node(val)

            if val < node.val:
                node.left = _insert(node.left, val)
            elif val > node.val:
                node.right = _insert(node.right, val)
            else:
                node.count += 1
                return node  # No rebalancing needed if just increasing count

            node.height = 1 + max(self.h(node.left), self.h(node.right))
            bf_node = self.bf(node)

            # LL
            if bf_node > 1 and val < node.left.val:
                return self.rightRotate(node)
            # RR
            if bf_node < -1 and val > node.right.val:
                return self.leftRotate(node)
            # LR
            if bf_node > 1 and val > node.left.val:
                node.left = self.leftRotate(node.left)
                return self.rightRotate(node)
            # RL
            if bf_node < -1 and val < node.right.val:
                node.right = self.rightRotate(node.right)
                return self.leftRotate(node)

            return node

        self.root = _insert(self.root, val)

    # ---- Delete ----
    def delete(self, key):
        def _delete(node, key):
            if not node:
                return None

            if key < node.val:
                node.left = _delete(node.left, key)
            elif key > node.val:
                node.right = _delete(node.right, key)
            else:
                # Handle duplicates
                if node.count > 1:
                    node.count -= 1
                    return node

                # Node with 0 or 1 child
                if not node.left:
                    return node.right
                elif not node.right:
                    return node.left

                # Node with 2 children: get inorder successor
                succ = node.right
                while succ.left:
                    succ = succ.left
                node.val = succ.val
                node.count = succ.count
                succ.count = 1
                node.right = _delete(node.right, succ.val)

            # Update height and balance
            node.height = 1 + max(self.h(node.left), self.h(node.right))
            bf_node = self.bf(node)

            # LL
            if bf_node > 1 and self.bf(node.left) >=0 :
                return self.rightRotate(node)
            # LR
            if bf_node > 1 and self.bf(node.left) < 0:
                node.left = self.leftRotate(node.left)
                return self.rightRotate(node)
            # RR
            if bf_node < -1 and self.bf(node.right) <= 0:
                return self.leftRotate(node)
            # RL
            if bf_node < -1 and self.bf(node.right) > 0:
                node.right = self.rightRotate(node.right)
                return self.leftRotate(node)

            return node

        self.root = _delete(self.root, key)

    # ---- Traversals ----
    def inorder(self):
        def _in(node):
            if not node: return []
            return _in(node.left) + [node.val] * node.count + _in(node.right)
        return _in(self.root)

    def preorder(self):
        def _pre(node):
            if not node: return []
            return [node.val] * node.count + _pre(node.left) + _pre(node.right)
        return _pre(self.root)

    def postorder(self):
        def _post(node):
            if not node: return []
            return _post(node.left) + _post(node.right) + [node.val] * node.count
        return _post(self.root)

    # ---- Pretty print ----
    def print_tree(self, node=None, indent=0):
        if node is None:
            node = self.root
        if not node:
            return
        self.print_tree(node.right, indent + 4)
        print(" " * indent + f"{node.val}({node.count})")
        self.print_tree(node.left, indent + 4)


def print_AVL(tree, output=""):
    if tree.root is None:
        output += "EMPTY\n"
        return output

    # --- Internal stack frame ---
    class Frame:
        def __init__(self, node, depth):
            self.node = node
            self.depth = depth

    MAX_NODES = 10  # arbitrary safety cap
    stack = []
    nodes = []
    depths = []
    labels = []
    column_of = []
    lines = []

    count = 0
    max_depth = 0
    max_len = 0

    # --- In-order traversal simulation (iterative) ---
    cur = tree.root
    depth = 0
    while cur:
        stack.append(Frame(cur, depth))
        cur = cur.left
        depth += 1

    while stack:
        frame = stack.pop()
        node = frame.node
        dep = frame.depth

        nodes.append(node)
        depths.append(dep)
        if dep > max_depth:
            max_depth = dep

        # label = "key(bf,count)"
        bf_value = (tree.h(node.left) - tree.h(node.right)) if node else 0
        label = f"{node.val}({bf_value},{node.count})"
        labels.append(label)
        max_len = max(max_len, len(label))

        right = node.right
        next_depth = dep + 1
        while right:
            stack.append(Frame(right, next_depth))
            right = right.left
            next_depth += 1

        count += 1

    if max_len < 3:
        max_len = 3
    CELL = max_len
    GAP = 2
    COLS = count * (CELL + GAP) - GAP
    ROWS = max_depth * 2 + 1

    column_of = [i * (CELL + GAP) + (CELL // 2) for i in range(count)]
    lines = [" " * COLS for _ in range(ROWS)]
    lines = [list(line) for line in lines]  # mutable chars

    # --- Place labels ---
    for i in range(count):
        row = depths[i] * 2
        col = column_of[i]
        label = labels[i]
        start = col - len(label) // 2
        if start < 0:
            start = 0
        if start + len(label) > COLS:
            continue
        for j, ch in enumerate(label):
            lines[row][start + j] = ch

    def find_index(target):
        if not target:
            return -1
        for i, n in enumerate(nodes):
            if n == target:
                return i
        return -1

    # --- Add connectors ('/' and '\') ---
    for i in range(count):
        connector_row = depths[i] * 2 + 1
        if connector_row >= ROWS:
            continue
        parent_col = column_of[i]

        left_idx = find_index(nodes[i].left)
        if left_idx != -1:
            mid = (parent_col + column_of[left_idx]) // 2
            if 0 <= mid < COLS:
                lines[connector_row][mid] = '/'

        right_idx = find_index(nodes[i].right)
        if right_idx != -1:
            mid = (parent_col + column_of[right_idx]) // 2
            if 0 <= mid < COLS:
                lines[connector_row][mid] = '\\'

    # --- Convert to output string ---
    for r in range(ROWS):
        line = "".join(lines[r])
        last = COLS - 1
        while last >= 0 and line[last] == ' ':
            last -= 1
        if last < 0:
            output += "\n"
        else:
            output += line[:last + 1] + "\n"

    return output


def main():
    nb_tests = 1
    for i in range(nb_tests):
        avl_tree = AVL()
        input = ""
        output = ""
        vals = []
        nb_ops = 50
        input += f"{nb_ops + 1}\n"
        for j in range(nb_ops) :
            choice = random.random()
            if choice < 0.75:
                op = "INSERT"
                if random.random() > 0.75 and vals: 
                    key = random.choice(vals)
                else :
                    key = random.randint(0, 1000)
                avl_tree.insert(key)
                output+=f"Operation: INSERT {key}\n"
                output += print_AVL(avl_tree)
                output+= "--------------------\n"
            else :
                op = "DELETE"
                key = random.randint(0, 1000)
                avl_tree.delete(key)
                output+=f"Operation: DELETE {key}\n"
                output += print_AVL(avl_tree)
                output+= "--------------------\n"
            input += f"{op} {key}\n"
        
        cpp_output = subprocess.run(["./task3.exe"], input = input, text = True, capture_output= True)
        
        if (cpp_output.stdout.strip() != output.strip()):
            with open("input3.txt", "w") as file: 
                file.write(input)
            with open("output3_python.txt", "w") as file:
                file.write(output)
            with open("output3_cpp.txt", "w") as file:
                file.write(cpp_output.stdout)
            
            raise ValueError(f"Found mismatch at test {i + 1}. See inputs and outputs in files")

    print(f"Ran {nb_tests} without mismatch")

if __name__ == "__main__" :
    main()
