#include <bits/stdc++.h>
using namespace std;

int deterministicPartition(vector<int> &arr, int low, int high) {
    int pivot = arr[low];
    int i = low;
    int j = high;

    while (i < j) {
        while (arr[i] <= pivot && i <= high - 1) i++;
        while (arr[j] > pivot && j >= low + 1) j--;
        if (i < j) swap(arr[i], arr[j]);
    }
    swap(arr[low], arr[j]);
    return j;
}

int randomizedPartition(vector<int> &arr, int low, int high) {
    int randomIndex = low + rand() % (high - low + 1);
    swap(arr[low], arr[randomIndex]);
    return deterministicPartition(arr, low, high);
}

void quickSortHelper(vector<int> &arr, int low, int high, bool isRandomized) {
    if (low < high) {
        int pIndex;
        if (isRandomized)
            pIndex = randomizedPartition(arr, low, high);
        else
            pIndex = deterministicPartition(arr, low, high);

        quickSortHelper(arr, low, pIndex - 1, isRandomized);
        quickSortHelper(arr, pIndex + 1, high, isRandomized);
    }
}

vector<int> quickSort(vector<int> arr, bool isRandomized) {
    quickSortHelper(arr, 0, arr.size() - 1, isRandomized);
    return arr;
}

void displayArray(const vector<int> &arr) {
    for (int val : arr)
        cout << val << " ";
    cout << endl;
}

void quickSortMenu() {
    int choice, n;
    vector<int> arr;

    cout << "Enter the size of the array: ";
    cin >> n;
    arr.resize(n);

    cout << "Enter the elements of the array:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\nChoose QuickSort Type:\n";
    cout << "1. Deterministic QuickSort\n";
    cout << "2. Randomized QuickSort\n";
    cout << "Enter your choice: ";
    cin >> choice;

    cout << "\nBefore Sorting:\n";
    displayArray(arr);

    if (choice == 1) {
        arr = quickSort(arr, false);
        cout << "\nAfter Deterministic QuickSort:\n";
    } else if (choice == 2) {
        arr = quickSort(arr, true);
        cout << "\nAfter Randomized QuickSort:\n";
    } else {
        cout << "Invalid choice.\n";
        return;
    }

    displayArray(arr);
}

int main() {
    srand(time(0));
    quickSortMenu();
    return 0;
}
