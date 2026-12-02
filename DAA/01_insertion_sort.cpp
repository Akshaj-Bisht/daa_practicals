#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
#include <vector>
using namespace std;

long long insertionSort(vector<int>& arr, int size) {
    long long comparisons = 0;

    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        // Count the failed value comparison too, if there is one.
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    return comparisons;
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
            total += insertionSort(arr, size);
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

    long long comparisons = insertionSort(arr, size);

    cout << "Sorted array:";
    for (int i = 0; i < size; i++) {
        cout << ' ' << arr[i];
    }
    cout << '\n';
    cout << "Number of comparisons: " << comparisons << '\n';
    return 0;
}
*/
