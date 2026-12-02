#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
#include <vector>
#include <utility>
using namespace std;

void heapify(vector<int>& arr, int size, int root, long long& comparisons) {
    if (root >= size / 2) {
        return; // Leaves have no children.
    }
    int largest = root;
    int left = 2 * root + 1;
    int right = left + 1;

    comparisons++;
    if (arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < size) {
        comparisons++;
        if (arr[right] > arr[largest]) {
            largest = right;
        }
    }
    if (largest != root) {
        swap(arr[root], arr[largest]);
        heapify(arr, size, largest, comparisons);
    }
}

void heapSort(vector<int>& arr, int size, long long& comparisons) {
    // Build a max heap, then move each maximum to the end.
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(arr, size, i, comparisons);
    }
    for (int end = size - 1; end > 0; end--) {
        swap(arr[0], arr[end]);
        heapify(arr, end, 0, comparisons);
    }
}

void runExperiment() {
    const int trials = 10;
    mt19937 randomNumber(42);
    cout << "Average of " << trials << " random arrays per size\n";
    cout << setw(6) << "Size" << setw(22) << "Average comparisons"
         << setw(14) << "n log2(n)" << '\n';
    for (int size = 30; size <= 100; size++) {
        long long total = 0;
        for (int trial = 0; trial < trials; trial++) {
            vector<int> arr(size);
            for (int i = 0; i < size; i++) {
                arr[i] = randomNumber() % 1000;
            }
            long long comparisons = 0;
            heapSort(arr, size, comparisons);
            total += comparisons;
        }
        double average = static_cast<double>(total) / trials;
        cout << setw(6) << size << setw(22) << average
             << setw(14) << size * log2(size) << '\n';
    }
}

int main() {
    runExperiment();
    return 0;
}

/* Manual array input example
int main() {
    int size;
    cout << "Enter size of array: ";
    if (!(cin >> size) || size < 0) {
        return 1;
    }

    vector<int> arr(size);
    cout << "Enter elements: ";
    for (int i = 0; i < size; i++) {
        if (!(cin >> arr[i])) {
            return 1;
        }
    }

    long long comparisons = 0;
    heapSort(arr, size, comparisons);

    cout << "Sorted array:";
    for (int i = 0; i < size; i++) {
        cout << ' ' << arr[i];
    }
    cout << '\n';
    cout << "Number of comparisons: " << comparisons << '\n';
    return 0;
}
*/
