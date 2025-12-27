#include <iostream>
#include <fstream>
using namespace std;

const int N = 100;



// g++ -std=c++11 -o task1 task1.cpp

int max(int a, int b) { return (a > b) ? a : b; }
int min(int a, int b) { return (a < b) ? a : b; }

void print_arr(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; ++i) {
        cout << arr[i];
        if (i + 1 < n) cout << " ";
    }
    cout << "]";
}

void insert_in_sorted(int arr[], int index_elem, int start_index, int size) {
    for (int i = size; arr[index_elem] <= arr[i] && i >= start_index; i--) {
        swap(arr[index_elem], arr[i]);
        index_elem--;
    }
    return;
}
// Insertion sort on [l, r)
void insertion_sort(int arr[], int l, int r, int n) {
    // TODO: implement insertion sort on [l, r)
    int step = 1;
    for (int i = l; i < r - 1; i++) {
        if (arr[i+1] < arr[i]) {
            insert_in_sorted(arr, i+1, l, i);
        }
        cout << "Step " << step << ": ";
        print_arr(arr, n);
        cout << endl;
    }
}

// In-place merge of [l, m) and [m, r)
void merge(int arr[], int l, int m, int r) {
    // TODO: implement in-place merge of two sorted ranges
    for(;m != r;r--) {
        int max1 = arr[r-1];
        int max2 = arr[m-1];
        if (max1 < max2) {
            swap(arr[r-1], arr[m-1]);
            insert_in_sorted(arr, m-1, l, m-2);
        }
    }
}

// Merge sort using insertion sort for small blocks
void merge_sort(int arr[], int n, int start_size) {
    // TODO: call insertion_sort() and merge()
    // print progress and final array using print_arr()

    int i = 0; 
    if (start_size != 1) {
        for (; i <= n - start_size * 2; i+=start_size * 2) {
            cout << "Insertion sort [" << i << "," << i + start_size << "):" << endl;
            insertion_sort(arr, i, i + start_size, n);
            cout << "Insertion sort [" << i + start_size << "," << i + start_size * 2 << "):" << endl;
            insertion_sort(arr, i + start_size, i + 2 * start_size, n);
        }
        if (n - i >= start_size) {
            cout << "Insertion sort [" << i << ", " << i + start_size << "):" << endl;
            insertion_sort(arr, i, i + start_size, n);
            cout << "Insertion sort [" << i + start_size << "," << n << "):" << endl;
            insertion_sort(arr, i + start_size, n, n);
        } else {
            cout << "Insertion sort [" << i << "," << n << "):" << endl;
            insertion_sort(arr, i, n, n);
        }
    }

    while (start_size < n) {
        int i = 0;
        cout << "Merge size " << start_size << ":" << endl;
        for (; i <= n - start_size * 2; i+=start_size * 2) {
            merge(arr, i, i + start_size, i + start_size * 2);

            cout << "Merge [";
            cout << i << "," << i + start_size << ") and [";
            cout << i + start_size << "," << i + start_size * 2 << ") -> ";
            print_arr(arr, n);
            cout << endl;
        }
        if (n - i > start_size) {
            merge(arr, i, i + start_size, n);
            cout << "Merge [";
            cout << i << "," << i + start_size << ") and [";
            cout << i + start_size << "," << n << ") -> ";
            print_arr(arr, n);
            cout << endl;
        } 
        start_size *= 2;
    }
    cout << "Sorted array: ";
    print_arr(arr, n);
}

int main() {
    int n, start_size;
    cin >> n >> start_size;

    int arr[N];
    for (int i = 0; i < n; ++i)
        cin >> arr[i];

    merge_sort(arr, n, start_size);

    ofstream fout("output1.txt");
    if (!fout) {
        cerr << "Failed to create output1.txt\n";
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        fout << arr[i];
        if (i + 1 < n) fout << ",";
    }


    return 0;
}
