#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <random>
#include <utility>
#include <cstdlib>
#include <chrono>
#include "csv_results.h"
#include "svg_graph.h"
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

void quickSort(vector<int>& arr, int low, int high, long long& comparisons,
               bool randomized = false) {
    if (low >= high) {
        return;
    }
    if (randomized) {
        int choice = low + rand() % (high - low + 1);
        swap(arr[choice], arr[high]);
    }
    int pivot = partition(arr, low, high, comparisons);
    quickSort(arr, low, pivot - 1, comparisons, randomized);
    quickSort(arr, pivot + 1, high, comparisons, randomized);
}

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

const int trials = 10;

vector<int> inputSizes(bool terminal) {
    vector<int> sizes;
    if (terminal) {
        for (int size = 30; size <= 100; size++) {
            sizes.push_back(size);
        }
        return sizes;
    }
    // Spread 100 integer sizes evenly across the range, including both ends.
    for (int i = 0; i < 100; i++) {
        sizes.push_back(30 + (1000 - 30) * i / 99);
    }
    return sizes;
}

void printResults(const string& title, const vector<int>& sizes,
                  const vector<string>& names, const vector<vector<double>>& curves) {
    cout << title << " (average of " << trials << " random arrays per size)\n";
    cout << setw(6) << "Size";
    for (const string& name : names) {
        cout << "  " << setw(16) << name;
    }
    cout << '\n' << fixed << setprecision(2);
    for (int row = 0; row < static_cast<int>(sizes.size()); row++) {
        cout << setw(6) << sizes[row];
        for (const vector<double>& curve : curves) {
            cout << "  " << setw(16) << curve[row];
        }
        cout << '\n';
    }
}

bool runExperiment(bool terminal) {
    mt19937 randomNumber(42);
    vector<int> sizes = inputSizes(terminal);
    vector<string> names = {"Insertion Sort", "Merge Sort", "Heap Sort", "Quick Sort",
                            "Reference n log2(n)"};
    vector<vector<double>> curves(names.size());

    for (int size : sizes) {
        vector<long long> totals(4, 0);
        for (int trial = 0; trial < trials; trial++) {
            vector<int> original(size);
            for (int i = 0; i < size; i++) {
                original[i] = randomNumber() % 1000;
            }

            // Reset the array and counter before each sort.
            vector<int> arr = original;
            long long comparisons = 0;
            totals[0] += insertionSort(arr, size);

            arr = original;
            comparisons = 0;
            mergeSort(arr, 0, size - 1, comparisons);
            totals[1] += comparisons;

            arr = original;
            comparisons = 0;
            heapSort(arr, size, comparisons);
            totals[2] += comparisons;

            arr = original;
            comparisons = 0;
            quickSort(arr, 0, size - 1, comparisons);
            totals[3] += comparisons;
        }

        for (int i = 0; i < 4; i++) {
            double average = static_cast<double>(totals[i]) / trials;
            curves[i].push_back(average);
        }
        double nLogN = size * log2(size);
        curves[4].push_back(nLogN);
    }

    if (terminal) {
        printResults("Average element comparisons", sizes,
                     {"Insertion", "Merge", "Heap", "Quick", "n log2(n)"}, curves);
        return true;
    }

    bool csvSaved = writeCsv("sorting_comparison.csv",
                             "size,insertion_sort,merge_sort,heap_sort,quick_sort,n_log2_n",
                             sizes, curves);
    bool fullGraph = writeSvg("sorting_comparison.svg", "Sorting Algorithm Comparison",
                              "Average element comparisons", sizes, names, curves, 4);

    // Reuse the same measurements for the three-sort graph.
    names.erase(names.begin() + 3);
    curves.erase(curves.begin() + 3);
    bool mainGraph = writeSvg("sorting_comparison_main.svg", "Insertion, Merge and Heap Sort",
                              "Average element comparisons", sizes, names, curves, 3);
    if (!csvSaved || !fullGraph || !mainGraph) {
        cerr << "Could not save experiment results.\n";
        return false;
    }
    cout << "Saved sorting_comparison.csv, sorting_comparison.svg and sorting_comparison_main.svg\n";
    return true;
}

bool runSingleExperiment(const string& algorithm, bool terminal) {
    string fileBase = algorithm + "_sort";
    string title;
    if (algorithm == "insertion") {
        title = "Insertion Sort";
    } else if (algorithm == "merge") {
        title = "Merge Sort";
    } else if (algorithm == "heap") {
        title = "Heap Sort";
    } else if (algorithm == "quick") {
        title = "Quick Sort";
    } else if (algorithm == "quick-randomized") {
        title = "Quick Sort (Randomized Pivot)";
        fileBase = "quick_sort_randomized";
        srand(42);
    } else if (algorithm == "counting") {
        title = "Counting Sort";
        fileBase = "counting_sort_time";
    } else {
        cerr << "Choose insertion, merge, heap, quick, quick-randomized, counting, or all.\n";
        return false;
    }

    bool timing = algorithm == "counting";
    bool square = algorithm == "insertion" || algorithm == "quick" || algorithm == "quick-randomized";
    vector<string> names = {timing ? "Measured sort time" : "Measured comparisons"};
    string headings = timing ? "size,average_nanoseconds" : "size,average_comparisons";
    if (!timing) {
        names.push_back("Reference n log2(n)");
        headings += ",n_log2_n";
    }
    if (square) {
        names.push_back("Reference n^2");
        headings += ",n_squared";
    }

    mt19937 randomNumber(42);
    vector<int> sizes = inputSizes(terminal);
    vector<vector<double>> curves(names.size());

    for (int size : sizes) {
        double total = 0;
        for (int trial = 0; trial < trials; trial++) {
            vector<int> arr(size);
            for (int i = 0; i < size; i++) {
                arr[i] = randomNumber() % 1000;
            }

            long long comparisons = 0;
            if (algorithm == "insertion") {
                comparisons = insertionSort(arr, size);
            } else if (algorithm == "merge") {
                mergeSort(arr, 0, size - 1, comparisons);
            } else if (algorithm == "heap") {
                heapSort(arr, size, comparisons);
            } else if (timing) {
                chrono::steady_clock::time_point start = chrono::steady_clock::now();
                countingSort(arr, size);
                chrono::steady_clock::time_point end = chrono::steady_clock::now();
                total += chrono::duration<double, nano>(end - start).count();
            } else {
                quickSort(arr, 0, size - 1, comparisons, algorithm == "quick-randomized");
            }
            total += comparisons;
        }

        curves[0].push_back(total / trials);
        if (!timing) {
            curves[1].push_back(size * log2(size));
        }
        if (square) {
            curves[2].push_back(size * size);
        }
    }

    string label = timing ? "Average sort time (ns)" : "Average element comparisons";
    if (terminal) {
        vector<string> columns = {timing ? "Avg time (ns)" : "Avg comparisons"};
        if (!timing) {
            columns.push_back("n log2(n)");
        }
        if (square) {
            columns.push_back("n^2");
        }
        printResults(title, sizes, columns, curves);
        return true;
    }
    if (!writeCsv(fileBase + ".csv", headings, sizes, curves, timing ? 2 : 6) ||
        !writeSvg(fileBase + ".svg", title, label, sizes, names, curves, 1)) {
        cerr << "Could not save experiment results.\n";
        return false;
    }

    cout << "Saved " << fileBase << ".csv and " << fileBase << ".svg\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc > 3 || (argc == 3 && string(argv[2]) != "--terminal")) {
        cerr << "Usage: comparison [insertion|merge|heap|quick|quick-randomized|counting|all] [--terminal]\n";
        return 1;
    }
    string algorithm = argc > 1 ? argv[1] : "all";
    bool terminal = argc == 3 || algorithm == "--terminal";
    if (algorithm == "all" || algorithm == "--terminal") {
        return runExperiment(terminal) ? 0 : 1;
    }
    return runSingleExperiment(algorithm, terminal) ? 0 : 1;
}
