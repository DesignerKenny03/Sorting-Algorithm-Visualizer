#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;
using namespace chrono;

// ==========================================
// SORTING STATISTICS
// ==========================================

struct SortStats {
    long long comparisons = 0;
    long long swaps = 0;
    long long moves = 0;
    double executionTime = 0.0;
};

// ==========================================
// DISPLAY ARRAY
// ==========================================

void displayArray(const vector<int>& arr) {
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
}

// ==========================================
// BUBBLE SORT
// O(n^2) Average and Worst Case
// ==========================================

void bubbleSort(vector<int>& arr, SortStats& stats,
                bool visualize) {

    auto start = high_resolution_clock::now();

    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++) {

        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {

            stats.comparisons++;

            if (arr[j] > arr[j + 1]) {

                swap(arr[j], arr[j + 1]);

                stats.swaps++;
                swapped = true;

                if (visualize) {
                    displayArray(arr);
                }
            }
        }

        if (!swapped) {
            break;
        }
    }

    auto end = high_resolution_clock::now();

    stats.executionTime =
        duration<double, milli>(end - start).count();
}

// ==========================================
// INSERTION SORT
// O(n^2) Average and Worst Case
// ==========================================

void insertionSort(vector<int>& arr, SortStats& stats,
                   bool visualize) {

    auto start = high_resolution_clock::now();

    for (int i = 1; i < static_cast<int>(arr.size()); i++) {

        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {

            stats.comparisons++;

            if (arr[j] > key) {

                arr[j + 1] = arr[j];

                stats.moves++;

                if (visualize) {
                    displayArray(arr);
                }

                j--;
            }
            else {
                break;
            }
        }

        arr[j + 1] = key;
        stats.moves++;
    }

    auto end = high_resolution_clock::now();

    stats.executionTime =
        duration<double, milli>(end - start).count();
}

// ==========================================
// MERGE SORT HELPER
// ==========================================

void merge(vector<int>& arr, int left, int mid, int right,
           SortStats& stats, bool visualize) {

    vector<int> L(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> R(arr.begin() + mid + 1, arr.begin() + right + 1);

    int i = 0;
    int j = 0;
    int k = left;

    while (i < static_cast<int>(L.size()) &&
           j < static_cast<int>(R.size())) {

        stats.comparisons++;

        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        }
        else {
            arr[k++] = R[j++];
        }

        stats.moves++;

        if (visualize) {
            displayArray(arr);
        }
    }

    while (i < static_cast<int>(L.size())) {

        arr[k++] = L[i++];

        stats.moves++;

        if (visualize) {
            displayArray(arr);
        }
    }

    while (j < static_cast<int>(R.size())) {

        arr[k++] = R[j++];

        stats.moves++;

        if (visualize) {
            displayArray(arr);
        }
    }
}

// ==========================================
// MERGE SORT
// O(n log n)
// ==========================================

void mergeSortHelper(vector<int>& arr, int left, int right,
                     SortStats& stats, bool visualize) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortHelper(arr, left, mid, stats, visualize);

    mergeSortHelper(arr, mid + 1, right, stats, visualize);

    merge(arr, left, mid, right, stats, visualize);
}

void mergeSort(vector<int>& arr, SortStats& stats,
               bool visualize) {

    auto start = high_resolution_clock::now();

    if (!arr.empty()) {

        mergeSortHelper(
            arr, 0,
            static_cast<int>(arr.size()) - 1,
            stats, visualize
        );
    }

    auto end = high_resolution_clock::now();

    stats.executionTime =
        duration<double, milli>(end - start).count();
}

// ==========================================
// QUICK SORT PARTITION
// ==========================================

int partitionArray(vector<int>& arr, int low, int high,
                   SortStats& stats, bool visualize) {

    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++) {

        stats.comparisons++;

        if (arr[j] < pivot) {

            i++;

            if (i != j) {

                swap(arr[i], arr[j]);

                stats.swaps++;

                if (visualize) {
                    displayArray(arr);
                }
            }
        }
    }

    if (i + 1 != high) {

        swap(arr[i + 1], arr[high]);

        stats.swaps++;

        if (visualize) {
            displayArray(arr);
        }
    }

    return i + 1;
}

// ==========================================
// QUICK SORT HELPER
// ==========================================

void quickSortHelper(vector<int>& arr, int low, int high,
                     SortStats& stats, bool visualize) {

    if (low < high) {

        int pivot = partitionArray(
            arr, low, high, stats, visualize
        );

        quickSortHelper(
            arr, low, pivot - 1, stats, visualize
        );

        quickSortHelper(
            arr, pivot + 1, high, stats, visualize
        );
    }
}

// ==========================================
// QUICK SORT
// Average: O(n log n)
// Worst: O(n^2)
// ==========================================

void quickSort(vector<int>& arr, SortStats& stats,
               bool visualize) {

    auto start = high_resolution_clock::now();

    if (!arr.empty()) {

        quickSortHelper(
            arr, 0,
            static_cast<int>(arr.size()) - 1,
            stats, visualize
        );
    }

    auto end = high_resolution_clock::now();

    stats.executionTime =
        duration<double, milli>(end - start).count();
}

// ==========================================
// ARRAY GENERATORS
// ==========================================

vector<int> generateRandomArray(int size) {

    vector<int> arr(size);

    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<int> dist(-1000, 1000);

    for (int& num : arr) {
        num = dist(gen);
    }

    return arr;
}

vector<int> generateSortedArray(int size) {

    vector<int> arr(size);

    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    return arr;
}

vector<int> generateReverseArray(int size) {

    vector<int> arr(size);

    for (int i = 0; i < size; i++) {
        arr[i] = size - i;
    }

    return arr;
}

vector<int> generateNearlySortedArray(int size) {

    vector<int> arr = generateSortedArray(size);

    if (size > 1) {

        static random_device rd;
        static mt19937 gen(rd());

        uniform_int_distribution<int> dist(0, size - 1);

        int numberOfSwaps = max(1, size / 10);

        for (int i = 0; i < numberOfSwaps; i++) {

            int a = dist(gen);
            int b = dist(gen);

            swap(arr[a], arr[b]);
        }
    }

    return arr;
}

// ==========================================
// DISPLAY STATISTICS
// ==========================================

void displayStats(const string& name,
                  const SortStats& stats) {

    cout << "\n" << name << " Results\n";

    cout << "----------------------------------\n";

    cout << "Comparisons: " << stats.comparisons << endl;

    cout << "Swaps: " << stats.swaps << endl;

    cout << "Moves: " << stats.moves << endl;

    cout << fixed << setprecision(6);

    cout << "Execution Time: "
         << stats.executionTime << " ms" << endl;
}

// ==========================================
// RUN SELECTED ALGORITHM
// ==========================================

void runSort(const vector<int>& original,
             int choice, bool visualize) {

    vector<int> arr = original;

    SortStats stats;

    cout << "\nOriginal Array:\n";

    displayArray(arr);

    cout << "\nSorting Process:\n";

    switch (choice) {

        case 1:
            bubbleSort(arr, stats, visualize);
            displayStats("Bubble Sort", stats);
            break;

        case 2:
            insertionSort(arr, stats, visualize);
            displayStats("Insertion Sort", stats);
            break;

        case 3:
            mergeSort(arr, stats, visualize);
            displayStats("Merge Sort", stats);
            break;

        case 4:
            quickSort(arr, stats, visualize);
            displayStats("Quick Sort", stats);
            break;

        default:
            cout << "Invalid choice.\n";
            return;
    }

    cout << "\nSorted Array:\n";

    displayArray(arr);

    vector<int> expected = original;

    sort(expected.begin(), expected.end());

    cout << "\nCorrectness Test: "
         << (arr == expected ? "PASSED" : "FAILED")
         << endl;
}

// ==========================================
// BENCHMARK ALL ALGORITHMS
// ==========================================

void benchmarkAll(const vector<int>& original) {

    cout << "\n";
    cout << "===============================================================\n";
    cout << "                    BENCHMARK RESULTS                          \n";
    cout << "===============================================================\n";

    cout << left
         << setw(18) << "Algorithm"
         << setw(13) << "Comparisons"
         << setw(10) << "Swaps"
         << setw(10) << "Moves"
         << setw(15) << "Time (ms)"
         << endl;

    cout << "---------------------------------------------------------------\n";

    vector<int> arr;

    SortStats stats;

    // Bubble Sort
    arr = original;
    stats = {};

    bubbleSort(arr, stats, false);

    displayStats("Bubble Sort", stats);

    // Insertion Sort
    arr = original;
    stats = {};

    insertionSort(arr, stats, false);

    displayStats("Insertion Sort", stats);

    // Merge Sort
    arr = original;
    stats = {};

    mergeSort(arr, stats, false);

    displayStats("Merge Sort", stats);

    // Quick Sort
    arr = original;
    stats = {};

    quickSort(arr, stats, false);

    displayStats("Quick Sort", stats);

    cout << "\nAll algorithms used the same original input array.\n";
}

// ==========================================
// GET ARRAY SIZE
// ==========================================

int getArraySize() {

    int size;

    while (true) {

        cout << "Enter array size (1-10000): ";

        if (cin >> size && size >= 1 && size <= 10000) {
            return size;
        }

        cout << "Invalid input. Try again.\n";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );
    }
}

// ==========================================
// MAIN MENU
// ==========================================

int main() {

    vector<int> arr;

    int choice;

    do {

        cout << "\n========================================\n";
        cout << "       SORTING ALGORITHM VISUALIZER      \n";
        cout << "========================================\n";

        cout << "1. Generate Random Array\n";
        cout << "2. Enter Custom Array\n";
        cout << "3. Generate Sorted Array\n";
        cout << "4. Generate Reverse-Sorted Array\n";
        cout << "5. Generate Nearly-Sorted Array\n";
        cout << "6. Bubble Sort\n";
        cout << "7. Insertion Sort\n";
        cout << "8. Merge Sort\n";
        cout << "9. Quick Sort\n";
        cout << "10. Benchmark All Algorithms\n";
        cout << "11. Display Current Array\n";
        cout << "12. Exit\n";

        cout << "========================================\n";

        cout << "Choose an option: ";

        if (!(cin >> choice)) {

            cout << "Invalid input. Enter a number.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            continue;
        }

        switch (choice) {

            case 1: {

                int size = getArraySize();

                arr = generateRandomArray(size);

                cout << "\nRandom Array Generated:\n";

                displayArray(arr);

                break;
            }

            case 2: {

                int size = getArraySize();

                vector<int> temp(size);

                cout << "Enter " << size << " integers:\n";

                bool valid = true;

                for (int& num : temp) {

                    if (!(cin >> num)) {

                        cout << "Invalid number entered.\n";

                        cin.clear();

                        cin.ignore(
                            numeric_limits<streamsize>::max(), '\n'
                        );

                        valid = false;

                        break;
                    }
                }

                if (valid) {

                    arr = temp;

                    cout << "\nCustom Array Saved:\n";

                    displayArray(arr);
                }

                break;
            }

            case 3: {

                int size = getArraySize();

                arr = generateSortedArray(size);

                cout << "\nSorted Array Generated:\n";

                displayArray(arr);

                break;
            }

            case 4: {

                int size = getArraySize();

                arr = generateReverseArray(size);

                cout << "\nReverse-Sorted Array Generated:\n";

                displayArray(arr);

                break;
            }

            case 5: {

                int size = getArraySize();

                arr = generateNearlySortedArray(size);

                cout << "\nNearly-Sorted Array Generated:\n";

                displayArray(arr);

                break;
            }

            case 6:
            case 7:
            case 8:
            case 9: {

                if (arr.empty()) {

                    cout << "\nPlease create an array first.\n";

                    break;
                }

                int algorithm = choice - 5;

                char visualChoice;

                cout << "Show sorting process? (y/n): ";

                cin >> visualChoice;

                runSort(
                    arr,
                    algorithm,
                    visualChoice == 'y' || visualChoice == 'Y'
                );

                break;
            }

            case 10: {

                if (arr.empty()) {

                    cout << "\nPlease create an array first.\n";

                    break;
                }

                benchmarkAll(arr);

                break;
            }

            case 11: {

                if (arr.empty()) {

                    cout << "\nNo array currently loaded.\n";
                }
                else {

                    cout << "\nCurrent Array:\n";

                    displayArray(arr);
                }

                break;
            }

            case 12:

                cout << "\nThank you for using the visualizer!\n";

                break;

            default:

                cout << "\nInvalid option. Try again.\n";
        }

    } while (choice != 12);

    return 0;
}