#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>
#include <chrono>  

using namespace std;
using namespace std::chrono; 

/* ---------------- DISPLAY FUNCTION ---------------- */

void displayArray(vector<int>& arr, int limit = 20) {

    int n = arr.size();

    for (int i = 0; i < min(n, limit); i++) {
        cout << arr[i] << " ";
    }

    if (n > limit)
        cout << "...";

    cout << endl;
}

/* ---------------- BUBBLE SORT ---------------- */

void sequentialBubbleSort(vector<int>& arr) {

    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void parallelBubbleSort(vector<int>& arr) {

    int n = arr.size();

    for (int i = 0; i < n; i++) {

        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }

        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

/* ---------------- MERGE SORT ---------------- */

void merge(vector<int>& arr, int left, int mid, int right) {

    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void sequentialMergeSort(vector<int>& arr, int left, int right) {

    if (left < right) {

        int mid = left + (right - left) / 2;

        sequentialMergeSort(arr, left, mid);
        sequentialMergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void parallelMergeSort(vector<int>& arr, int left, int right, int depth) {

    if (left < right) {

        int mid = left + (right - left) / 2;

        if (depth <= 0) {
            sequentialMergeSort(arr, left, right);
            return;
        }

        #pragma omp parallel sections
        {
            #pragma omp section
            parallelMergeSort(arr, left, mid, depth - 1);

            #pragma omp section
            parallelMergeSort(arr, mid + 1, right, depth - 1);
        }

        merge(arr, left, mid, right);
    }
}

/* ---------------- MAIN ---------------- */

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> original(n);

    srand(time(0));

    for (int i = 0; i < n; i++) {
        original[i] = rand() % 1000;
    }

    cout << "\nGenerated Random Array:\n";
    displayArray(original);

    vector<int> arr1 = original;
    vector<int> arr2 = original;
    vector<int> arr3 = original;
    vector<int> arr4 = original;

    /* ---------------- SEQUENTIAL BUBBLE SORT ---------------- */
    auto start = high_resolution_clock::now();

    sequentialBubbleSort(arr1);

    auto end = high_resolution_clock::now();

    cout << "\nSequential Bubble Sorted Array:\n";
    displayArray(arr1);

    cout << "Execution Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " seconds\n";

    /* ---------------- PARALLEL BUBBLE SORT ---------------- */
    start = high_resolution_clock::now();

    parallelBubbleSort(arr2);

    end = high_resolution_clock::now();

    cout << "\nParallel Bubble Sorted Array:\n";
    displayArray(arr2);

    cout << "Execution Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " seconds\n";

    /* ---------------- SEQUENTIAL MERGE SORT ---------------- */
    start = high_resolution_clock::now();

    sequentialMergeSort(arr3, 0, n - 1);

    end = high_resolution_clock::now();

    cout << "\nSequential Merge Sorted Array:\n";
    displayArray(arr3);

    cout << "Execution Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " seconds\n";

    /* ---------------- PARALLEL MERGE SORT ---------------- */
    start = high_resolution_clock::now();

    parallelMergeSort(arr4, 0, n - 1, 4);

    end = high_resolution_clock::now();

    cout << "\nParallel Merge Sorted Array:\n";
    displayArray(arr4);

    cout << "Execution Time: "
         << duration_cast<duration<double>>(end - start).count()
         << " seconds\n";

    return 0;
}

// #include <iostream>
// #include <vector>
// #include <cstdlib>
// #include <ctime>
// #include <omp.h>

// using namespace std;

// /* ---------------- DISPLAY FUNCTION ---------------- */

// // Display only first few elements for large arrays
// void displayArray(vector<int>& arr, int limit = 20) {

//     int n = arr.size();

//     for (int i = 0; i < min(n, limit); i++) {
//         cout << arr[i] << " ";
//     }

//     if (n > limit)
//         cout << "...";

//     cout << endl;
// }

// /* ---------------- BUBBLE SORT ---------------- */

// // Sequential Bubble Sort
// void sequentialBubbleSort(vector<int>& arr) {

//     int n = arr.size();

//     for (int i = 0; i < n - 1; i++) {

//         for (int j = 0; j < n - i - 1; j++) {

//             if (arr[j] > arr[j + 1]) {
//                 swap(arr[j], arr[j + 1]);
//             }
//         }
//     }
// }

// // Parallel Bubble Sort using Odd-Even Transposition
// void parallelBubbleSort(vector<int>& arr) {

//     int n = arr.size();

//     for (int i = 0; i < n; i++) {

//         // Even Phase
//         #pragma omp parallel for
//         for (int j = 0; j < n - 1; j += 2) {

//             if (arr[j] > arr[j + 1]) {
//                 swap(arr[j], arr[j + 1]);
//             }
//         }

//         // Odd Phase
//         #pragma omp parallel for
//         for (int j = 1; j < n - 1; j += 2) {

//             if (arr[j] > arr[j + 1]) {
//                 swap(arr[j], arr[j + 1]);
//             }
//         }
//     }
// }

// /* ---------------- MERGE SORT ---------------- */

// // Merge Function
// void merge(vector<int>& arr, int left, int mid, int right) {

//     int n1 = mid - left + 1;
//     int n2 = right - mid;

//     vector<int> L(n1), R(n2);

//     for (int i = 0; i < n1; i++)
//         L[i] = arr[left + i];

//     for (int i = 0; i < n2; i++)
//         R[i] = arr[mid + 1 + i];

//     int i = 0, j = 0, k = left;

//     while (i < n1 && j < n2) {

//         if (L[i] <= R[j])
//             arr[k++] = L[i++];
//         else
//             arr[k++] = R[j++];
//     }

//     while (i < n1)
//         arr[k++] = L[i++];

//     while (j < n2)
//         arr[k++] = R[j++];
// }

// // Sequential Merge Sort
// void sequentialMergeSort(vector<int>& arr, int left, int right) {

//     if (left < right) {

//         int mid = left + (right - left) / 2;

//         sequentialMergeSort(arr, left, mid);
//         sequentialMergeSort(arr, mid + 1, right);

//         merge(arr, left, mid, right);
//     }
// }

// // Parallel Merge Sort
// void parallelMergeSort(vector<int>& arr, int left, int right, int depth) {

//     if (left < right) {

//         int mid = left + (right - left) / 2;

//         // Switch to sequential if depth limit reached
//         if (depth <= 0) {
//             sequentialMergeSort(arr, left, right);
//             return;
//         }

//         #pragma omp parallel sections
//         {
//             #pragma omp section
//             {
//                 parallelMergeSort(arr, left, mid, depth - 1);
//             }

//             #pragma omp section
//             {
//                 parallelMergeSort(arr, mid + 1, right, depth - 1);
//             }
//         }

//         merge(arr, left, mid, right);
//     }
// }

// /* ---------------- MAIN FUNCTION ---------------- */

// int main() {

//     int n;

//     cout << "=========================================\n";
//     cout << " Parallel Bubble Sort & Merge Sort\n";
//     cout << " Using OpenMP\n";
//     cout << "=========================================\n";

//     cout << "\nEnter number of elements: ";
//     cin >> n;

//     vector<int> original(n);

//     srand(time(0));

//     // Generate Random Numbers
//     for (int i = 0; i < n; i++) {
//         original[i] = rand() % 1000;
//     }

//     cout << "\nGenerated Random Array:\n";
//     displayArray(original);

//     // Create Copies
//     vector<int> arr1 = original;
//     vector<int> arr2 = original;
//     vector<int> arr3 = original;
//     vector<int> arr4 = original;

//     double start, end;

//     /* -------- Sequential Bubble Sort -------- */

//     start = omp_get_wtime();

//     sequentialBubbleSort(arr1);

//     end = omp_get_wtime();

//     cout << "\nSequential Bubble Sorted Array:\n";
//     displayArray(arr1);

//     cout << "Execution Time: "
//          << (end - start)
//          << " seconds\n";

//     /* -------- Parallel Bubble Sort -------- */

//     start = omp_get_wtime();

//     parallelBubbleSort(arr2);

//     end = omp_get_wtime();

//     cout << "\nParallel Bubble Sorted Array:\n";
//     displayArray(arr2);

//     cout << "Execution Time: "
//          << (end - start)
//          << " seconds\n";

//     /* -------- Sequential Merge Sort -------- */

//     start = omp_get_wtime();

//     sequentialMergeSort(arr3, 0, n - 1);

//     end = omp_get_wtime();

//     cout << "\nSequential Merge Sorted Array:\n";
//     displayArray(arr3);

//     cout << "Execution Time: "
//          << (end - start)
//          << " seconds\n";

//     /* -------- Parallel Merge Sort -------- */

//     start = omp_get_wtime();

//     parallelMergeSort(arr4, 0, n - 1, 4);

//     end = omp_get_wtime();

//     cout << "\nParallel Merge Sorted Array:\n";
//     displayArray(arr4);

//     cout << "Execution Time: "
//          << (end - start)
//          << " seconds\n";

//     cout << "\n=========================================\n";
//     cout << " Program Executed Successfully\n";
//     cout << "=========================================\n";

//     return 0;
// }