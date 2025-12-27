#!/usr/bin/env python3

from collections import deque
from random import sample, randint, choice, choices, random, shuffle
import subprocess

try:
    from tqdm import tqdm
except ImportError:
    tqdm = lambda x, *a, **k: x

class Node:
    """A node in the binary tree."""
    def __init__(self, value):
        self.value = value
        self.left:Node = None
        self.right:Node = None

class Node2(Node):
    def __init__(self, value):
        super().__init__(value)
        self.children = []
        self.zero_index = None
        self.one_index = None
    
    def GetRandomNodeInSubtree(self)->"Node2":
        """not quite equally distributed, weighted against leafs"""
        out = [self]
        for c in self.children:
            out.append(c.GetRandomNodeInSubtree())
        return choice(out)
        
class BinaryTree:
    """Binary tree with multiple traversal methods."""
    def __init__(self, root_value):
        self.root = Node2(root_value)
        self.size = 0

    # ---------- Traversals ----------

    def inorder(self, node=None) -> list:
        """Left -> Root -> Right"""
        if node is None:
            node = self.root
        result = []
        def traverse(current):
            if current:
                traverse(current.left)
                result.append(current.value)
                traverse(current.right)
        traverse(node)
        return result

    def preorder(self, node=None):
        """Root -> Left -> Right"""
        if node is None:
            node = self.root
        result = []
        def traverse(current):
            if current:
                result.append(current.value)
                traverse(current.left)
                traverse(current.right)
        traverse(node)
        return result

    def postorder(self, node=None):
        """Left -> Right -> Root"""
        if node is None:
            node = self.root
        result = []
        def traverse(current):
            if current:
                traverse(current.left)
                traverse(current.right)
                result.append(current.value)
        traverse(node)
        return result

    def level_order(self):
        """Level by level (Breadth-first)"""
        result = [[]]
        LB = "LINEBREAK"
        if not self.root:
            return result
        queue = deque([self.root])
        queue.append(LB)
        while queue:
            current = queue.popleft()
            if type(current) == str:
                if len(queue) == 0:
                    return result
                result.append([])
                queue.append(LB)
                continue
            result[-1].append(current.value)
            if current.left:
                queue.append(current.left)
            if current.right:
                queue.append(current.right)
    
    def add_node(self, n, non_binary_tree = False):
        self.size += 1
        node = self.root
        if non_binary_tree:
            depth = 0
            while True:
                if len(node.children) < 7:
                    if randint(0, len(node.children)) == len(node.children):
                        node.children.append(Node2(n))
                        return
                i = randint(0, len(node.children) - 1)
                node = node.children[i]
        else:
            while True:
                if randint(0,1):
                    if node.left is None:
                        node.left = Node(n)
                        return
                    node = node.left
                else:
                    if node.right is None:
                        node.right = Node(n)
                        return
                    node = node.right

    def print_tree(self):
        """Prints a visual tree view of the binary tree."""
        if not self.root:
            print("<empty tree>")
            return

        def get_height(node):
            if not node:
                return 0
            return 1 + max(get_height(node.left), get_height(node.right))

        def fill_levels(node, level, pos, levels, width):
            if not node:
                return
            levels[level][pos] = str(node.value)
            gap = width // (2 ** (level + 2))
            if node.left:
                fill_levels(node.left, level + 1, pos - gap, levels, width)
            if node.right:
                fill_levels(node.right, level + 1, pos + gap, levels, width)

        height = get_height(self.root)
        width = 2 ** height * 2
        levels = [[" " for _ in range(width)] for _ in range(height)]

        fill_levels(self.root, 0, width // 2, levels, width)
        out = ""
        # Print each level
        for lvl in levels:
            out+=("".join(lvl).rstrip())+"\n"
        return out
    
    def getDFSSequence(self):   
        assert isinstance(self.root, Node2)   
        def traverse(node:Node2, sequence_index = 0)->str:
            if node is None:
                return ""
            out = "0"
            sequence_index+=1
            node.zero_index = sequence_index
            for c in node.children:
                out += traverse(c,sequence_index+len(out)-1)
            out +="1"
            sequence_index+=len(out)
            node.one_index = sequence_index -1
            return out
        return traverse(self.root)
    
    def preorderBracets(self, node = None):
        if node is None:
            node = self.root
        result = []
        def traverse(current):
            if current:
                result.append(current.value)
                result.append("(")
                traverse(current.left)
                result.append(")")
                result.append("(")
                traverse(current.right)
                result.append(")")
        traverse(node)
        return result
        
class Command:
    elements:list[int]
    available:set[int]
    def __init__(self):
        raise NotImplementedError()
    def __str__(self):
        raise NotImplementedError()
    def __call__(self, *args, **kwds):
        raise NotImplementedError()

class Print(Command):
    def __init__(self):
        pass
    def __str__(self):
        return "PRINT"
    def __call__(self, input:list[str]):
        def is_max_heap(arr:list[int]):
            n = len(arr)
            for i in range(n // 2):
                left = 2 * i + 1
                right = 2 * i + 2
                if left < n and arr[i] < arr[left]:
                    raise ValueError(f"array is does not belong to a max heap, {i}(P):{arr[i]} < {left}(L):{arr[left]}. (key:value)")
                if right < n and arr[i] < arr[right]:
                    raise ValueError(f"array is does not belong to a max heap, {i}(P):{arr[i]} < {right}(R):{arr[right]}. (key:value)")
            return True
        if len(input) == 0:
            raise ValueError("expected another output")
        line = input[0]
        split_s = line.split()
        if split_s[0] != "PQ:":
            raise ValueError(f"expected output to start with 'PQ:'. Received:{line}")
        if len(split_s)-1 != len(self.elements):
            raise ValueError(f"expected and actual lengths do not align. Number of elements in output:{len(split_s)-1}, number of elements in python:{len(elements)}.")
        is_max_heap([int(s) for s in split_s[1:]])
        return input[1:]  

class GetMax(Command):
    def __init__(self):
        pass
    def __str__(self):
        return "GET_MAX"
    def __call__(self, input:list[str]):   
        if len(input) == 0:
            raise ValueError("expected another output")
        line = input[0]
        if len(self.elements) and line != (expected:=f"MAX: {max(self.elements)}\n"):
            raise ValueError(f"expected output:{expected}, got {line}.")
        if len(self.elements) == 0 and line != (expected:=f"EMPTY\n"):
            raise ValueError(f"expected output:{expected}, got {line}.")
        return input[1:] 
    
class RemoveMax(Command):
    def __init__(self):
        pass
    def __str__(self):
        return "REMOVE_MAX"
    def __call__(self, input:list[str]):
        if len(self.elements):
            self.elements.remove(max(self.elements))
        return input 
    
class ChangeMax(Command):
    def __init__(self):
        self.e = choice(list(self.available))
        self.available.remove(self.e)
    def __str__(self):
        return f"CHANGE_MAX {self.e}"
    def __call__(self, input:list[str]):
        if len(self.elements):
            self.elements.remove(max(self.elements))
            self.elements.append(self.e)
            return input 
        else:
            line = input[0]
            if len(self.elements) == 0 and line != (expected:=f"EMPTY\n"):
                raise ValueError(f"expected output:{expected}, got {line}.")
            return input[1:] 
        
class Insert(Command):
    def __init__(self):
        self.e = choice(list(self.available))
        self.available.remove(self.e)
    def __str__(self):
        return f"INSERT {self.e}"
    def __call__(self, input:list[str]):
        self.elements.append(self.e)
        return input 


def create_tree(a= 30,b=50,no_single_child= False,arr= None):
    if arr is None:
        number_of_elements = randint(a,b)
        array = sample(list(range(1,number_of_elements+1)),number_of_elements)
    else:
        array = arr
    t = BinaryTree(array[0])
    for n in array[1:]:
        t.add_node(n, no_single_child)
    return t

def a2str(arr):
    return [str(a) for a in arr]

def test_1(number_of_runs:int, executable:str):
    for iteration in tqdm(range(number_of_runs)):
        t = create_tree(700,999)
        in_order = t.inorder()
        limits = [(l[0],l[-1]) for l in t.level_order()]
        width = [(idx,in_order.index(e[1])-in_order.index(e[0])) for idx, e in enumerate(limits)]
        result = " ".join(a2str(max(width,key=lambda e:e[1])))
        input_post = "POST\n"+" ".join(a2str(in_order))+"\n"+" ".join(a2str(t.postorder()))
        input_pre = "PRE\n"+" ".join(a2str(in_order))+"\n"+" ".join(a2str(t.preorder()))

        with open("POST_test","w") as f:
            f.write(input_post)
        with open("PRE_test","w") as f:
            f.write(input_pre)
               

        subprocess.run([executable, "POST_test"])
        with open("output1.txt") as f:
            out = f.readline()
            if result != out:
                with open("TREE_view","w") as f:
                    f.write(t.print_tree())
                print(f"found error in POST({iteration})! {result} is not {out}.")
                return
        
        subprocess.run([executable, "PRE_test"])
        with open("output1.txt") as f:
            out = f.readline()
            if result != out:
                with open("TREE_view","w") as f:
                    f.write(t.print_tree())
                print(f"found error in PRE({iteration})! {result} is not {out}.")
                return
                
    print(f"ran {number_of_runs} tests of {executable}, Pre and Post each and did not find a mistake.")

def test_2(number_of_runs:int, executable:str):
    for iteration in tqdm(range(number_of_runs)):
        t = create_tree(700,999, True)
        assert isinstance(t.root, Node2)   
        dfs_str = t.getDFSSequence()
        while len((ancestor := t.root.GetRandomNodeInSubtree()).children) == 0:
            pass
        pack = lambda a,b: f"{a} {b}"
        indices = lambda n:(n.zero_index,n.one_index)

        result = pack(*indices(ancestor))
        single = pack(*sample(indices(ancestor),2))

        child_indicees = [indices(c.GetRandomNodeInSubtree()) for c in ancestor.children]

        two_indices = sample([*child_indicees,indices(ancestor)],2)

        two = pack(choice(two_indices[0]),choice(two_indices[1]))
        
        with open("SINGLE_test","w") as f:
            f.write("\n".join([str(t.size),dfs_str,single]))
        with open("DOUBLE_test","w") as f:
            f.write("\n".join([str(t.size),dfs_str,two]))
               

        subprocess.run([executable, "SINGLE_test"])
        with open("output2.txt") as f:
            out = f.readline()
            if result != out:
                with open("TREE_view","w") as f:
                    f.write(t.print_tree())
                print(f"found error in SINGLE_test({iteration})! {result} is not {out}.")
                return
        
        subprocess.run([executable, "DOUBLE_test"])
        with open("output2.txt") as f:
            out = f.readline()
            if result != out:
                with open("TREE_view","w") as f:
                    f.write(t.print_tree())
                print(f"found error in DOUBLE_test({iteration})! {result} is not {out}.")
                return
                
    print(f"ran {number_of_runs} tests of {executable}, Single and Double each and did not find a mistake.")

def test_3(number_of_runs:int, executable:str):
    tested_empty = False
    for iteration in tqdm(range(number_of_runs)):
        t = create_tree(50,100,False,sample(range(1,1000),randint(50,100)))
        Command.elements = t.inorder()
        Command.available = set(sample(range(1,1000),999))-set(Command.elements)

        number_of_commands = randint(200,400)
        commands = [Print()]
        commands.extend(c() for c in choices([Print,RemoveMax,GetMax,ChangeMax,Insert],[0.1,0.3,0.1,0.3,0.2],k=number_of_commands-2))
        commands.append(Print())

        
        input_str = "\n".join(["".join(a2str(t.preorderBracets())),str(len(commands)),"\n".join(a2str(commands))])
        with open("3_test","w") as f:
            f.write(input_str)

        
        subprocess.run([executable, "3_test"])
        with open("output3.txt") as f:
            out = f.readlines()
        if not tested_empty and "EMPTY\n" in out:
            tested_empty = True
        for i, c in enumerate(commands):
            try:
                out = c(out)
            except ValueError as err:
                print(f"Command {c}, line {i} produced the following error: {repr(err)}")
                return
                
    print(f"ran {number_of_runs} tests of {executable}, ran all commands and did not find a mistake.")
    print(f"tested the interactions with an empty heap: {tested_empty}")


if __name__ == "__main__":
    #test_1(1000, "./task1")
    #test_2(1000, "./task2")
    test_3(1000, "./task3")


    
