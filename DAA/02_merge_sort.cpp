#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
#include <vector>
using namespace std;

void merge(vector<int>& arr, int left, int mid, int right, long long& comparisons) {
    int firstSize = mid - left + 1;
    int secondSize = right - mid;
    vector<int> first(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> second(arr.begin() + mid + 1, arr.begin() + right + 1);
    int i = 0;
    int j = 0;
    int k = left;

    // Only this loop compares values from both halves.
    while (i < firstSize && j < secondSize) {
        comparisons++;
        if (first[i] <= second[j]) {
            arr[k++] = first[i++];
        } else {
            arr[k++] = second[j++];
        }
    }
    while (i < firstSize) {
        arr[k++] = first[i++];
    }
    while (j < secondSize) {
        arr[k++] = second[j++];
    }
}

void mergeSort(vector<int>& arr, int left, int right, long long& comparisons) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, comparisons);
    mergeSort(arr, mid + 1, right, comparisons);
    merge(arr, left, mid, right, comparisons);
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
            mergeSort(arr, 0, size - 1, comparisons);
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
    mergeSort(arr, 0, size - 1, comparisons);

    cout << "Sorted array:";
    for (int i = 0; i < size; i++) {
        cout << ' ' << arr[i];
    }
    cout << '\n';
    cout << "Number of comparisons: " << comparisons << '\n';
    return 0;
}
*/
