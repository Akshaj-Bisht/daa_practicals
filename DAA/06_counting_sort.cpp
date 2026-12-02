#include <iostream>
#include <random>
#include <chrono>
#include <vector>
#include <exception>
using namespace std;

// Negative values use the same count array, offset by the minimum.
void countingSort(vector<int>& arr, int size) {
    if (size == 0) {
        return;
    }

    int smallest = arr[0];
    int largest = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < smallest) {
            smallest = arr[i];
        }
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }

    long long range = static_cast<long long>(largest) - smallest + 1;
    vector<int> count(range, 0);
    for (int i = 0; i < size; i++) {
        count[static_cast<long long>(arr[i]) - smallest]++;
    }

    // Write each integer back as many times as it appeared.
    int position = 0;
    for (long long i = 0; i < range; i++) {
        for (int copy = 0; copy < count[i]; copy++) {
            arr[position++] = static_cast<int>(smallest + i);
        }
    }
}

void runExperiment() {
    const int trials = 10;
    mt19937 randomNumber(42);
    cout << "Average of " << trials << " random arrays per size\n";
    cout << "Size\tAverage time (ns)\n";
    for (int size = 30; size <= 100; size++) {
        double total = 0;
        for (int trial = 0; trial < trials; trial++) {
            vector<int> arr(size);
            for (int i = 0; i < size; i++) {
                arr[i] = randomNumber() % 1000;
            }
            chrono::steady_clock::time_point start = chrono::steady_clock::now();
            countingSort(arr, size);
            chrono::steady_clock::time_point end = chrono::steady_clock::now();
            total += chrono::duration<double, nano>(end - start).count();
        }
        double average = total / trials;
        cout << size << '\t' << average << '\n';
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

    try {
        countingSort(arr, size);
    } catch (const exception&) {
        cerr << "The range of values is too large for the count array.\n";
        return 1;
    }

    cout << "Sorted array:";
    for (int i = 0; i < size; i++) {
        cout << ' ' << arr[i];
    }
    cout << '\n';
    return 0;
}
*/
