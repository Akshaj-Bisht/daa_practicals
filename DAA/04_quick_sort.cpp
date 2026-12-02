#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
#include <vector>
#include <utility>
using namespace std;

int partition(vector<int>& arr, int low, int high, long long& comparisons) {
    int pivot = arr[high];
    int i = low;
    // Move elements at most the pivot before index i.
    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[i], arr[high]);
    return i;
}

void quickSort(vector<int>& arr, int low, int high, long long& comparisons) {
    if (low >= high) {
        return;
    }
    int pivot = partition(arr, low, high, comparisons);
    quickSort(arr, low, pivot - 1, comparisons);
    quickSort(arr, pivot + 1, high, comparisons);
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
            quickSort(arr, 0, size - 1, comparisons);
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
    quickSort(arr, 0, size - 1, comparisons);

    cout << "Sorted array:";
    for (int i = 0; i < size; i++) {
        cout << ' ' << arr[i];
    }
    cout << '\n';
    cout << "Number of comparisons: " << comparisons << '\n';
    return 0;
}
*/
