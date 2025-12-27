import numpy as np
import subprocess

def generate_test_list(size : int) :
    return np.random.randint(0, 100, size=size)

def is_sorted(l) :
    return np.all(l[:-1] <= l[1:])


def main() :
    n = 100
    test_num = 100
    for i in range(test_num):
        chunk_size = np.random.randint(1, n)
        test_list = generate_test_list(n)
        input = f"{n} {chunk_size}\n" + "".join([str(i) + " " for i in test_list])
        subprocess.run(["task1.exe"], input = input, text = True, capture_output= True)
        sorted_list = np.genfromtxt("output1.txt", delimiter=',', dtype=np.int32)
        np_sort = np.sort(test_list)
        if (not np.array_equal(sorted_list, np_sort)) :
            print(sorted_list)
            print(np_sort)
            print(input)
            raise ValueError(f"Found mismatch at test case {i}")
    
    print(f"Successully ran {test_num} tests without error")
if __name__ == "__main__" :
    main()