#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace std::chrono;

int main() {

    int n, low, high;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter range (low high): ";
    cin >> low >> high;

    vector<int> arr(n);

    srand(time(0));

    for (int i = 0; i < n; i++) {
        arr[i] = low + rand() % (high - low + 1);
    }

    cout << "\nGenerated random array of length " << n
         << " with elements between " << low << " to " << high << "\n\n";

    cout << "Given array is >\n";

    for (int i = 0; i < min(n, 100); i++) {
        cout << arr[i];
        if (i != min(n, 100) - 1) cout << ", ";
    }

    cout << "\n\n";

    int minSeq = arr[0], maxSeq = arr[0], sumSeq = 0;
    int minPar = arr[0], maxPar = arr[0], sumPar = 0;

    int threads = omp_get_max_threads();

    /* ================= SEQUENTIAL ================= */

    auto start = high_resolution_clock::now();

    for (int i = 0; i < n; i++) {
        if (arr[i] < minSeq) minSeq = arr[i];
        if (arr[i] > maxSeq) maxSeq = arr[i];
        sumSeq += arr[i];
    }

    int avgSeq = sumSeq / n;

    auto end = high_resolution_clock::now();

    auto seq_time = duration_cast<milliseconds>(end - start).count();

    cout << "Sequential Min: " << minSeq << " (" << seq_time << "ms)\n";
    cout << "Sequential Max: " << maxSeq << " (" << seq_time << "ms)\n";
    cout << "Sequential Sum: " << sumSeq << " (" << seq_time << "ms)\n";
    cout << "Sequential Average: " << avgSeq << " (" << seq_time << "ms)\n\n";

    /* ================= PARALLEL ================= */

    minPar = arr[0];
    maxPar = arr[0];
    sumPar = 0;

    start = high_resolution_clock::now();

    #pragma omp parallel for reduction(min:minPar)
    for (int i = 0; i < n; i++) {
        if (arr[i] < minPar)
            minPar = arr[i];
    }

    #pragma omp parallel for reduction(max:maxPar)
    for (int i = 0; i < n; i++) {
        if (arr[i] > maxPar)
            maxPar = arr[i];
    }

    #pragma omp parallel for reduction(+:sumPar)
    for (int i = 0; i < n; i++) {
        sumPar += arr[i];
    }

    int avgPar = sumPar / n;

    end = high_resolution_clock::now();

    auto par_time = duration_cast<milliseconds>(end - start).count();

    cout << "Parallel (" << threads << ") Min: " << minPar << " (" << par_time << "ms)\n";
    cout << "Parallel (" << threads << ") Max: " << maxPar << " (" << par_time << "ms)\n";
    cout << "Parallel (" << threads << ") Sum: " << sumPar << " (" << par_time << "ms)\n";
    cout << "Parallel (" << threads << ") Average: " << avgPar << " (" << par_time << "ms)\n";

    return 0;
}



// #include <iostream>
// #include <vector>
// #include <cstdlib>
// #include <ctime>
// #include <omp.h>

// using namespace std;

// int main() {

//     int n, low, high;

//     cout << "Enter number of elements: ";
//     cin >> n;

//     cout << "Enter range (low high): ";
//     cin >> low >> high;

//     vector<int> arr(n);

//     srand(time(0));

//     // Generate random array based on user input
//     for (int i = 0; i < n; i++) {
//         arr[i] = low + rand() % (high - low + 1);
//     }

//     cout << "\nGenerated random array of length " << n
//          << " with elements between " << low << " to " << high << "\n\n";

//     cout << "Given array is >\n";

//     for (int i = 0; i < min(n, 100); i++) {
//         cout << arr[i];
//         if (i != min(n, 100) - 1) cout << ", ";
//     }

//     cout << "\n\n";

//     /* ---------------- VARIABLES ---------------- */

//     int minSeq = arr[0], maxSeq = arr[0], sumSeq = 0;
//     int minPar = arr[0], maxPar = arr[0], sumPar = 0;

//     double start, end;

//     int threads = omp_get_max_threads();

//     /* ---------------- SEQUENTIAL ---------------- */

//     start = omp_get_wtime();

//     for (int i = 0; i < n; i++) {
//         if (arr[i] < minSeq) minSeq = arr[i];
//         if (arr[i] > maxSeq) maxSeq = arr[i];
//         sumSeq += arr[i];
//     }

//     int avgSeq = sumSeq / n;

//     end = omp_get_wtime();

//     cout << "Sequential Min: " << minSeq
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Sequential Max: " << maxSeq
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Sequential Sum: " << sumSeq
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Sequential Average: " << avgSeq
//          << " (" << (end - start) * 1000 << "ms)\n\n";

//     /* ---------------- PARALLEL ---------------- */

//     minPar = arr[0];
//     maxPar = arr[0];
//     sumPar = 0;

//     start = omp_get_wtime();

//     #pragma omp parallel for reduction(min:minPar)
//     for (int i = 0; i < n; i++) {
//         if (arr[i] < minPar)
//             minPar = arr[i];
//     }

//     #pragma omp parallel for reduction(max:maxPar)
//     for (int i = 0; i < n; i++) {
//         if (arr[i] > maxPar)
//             maxPar = arr[i];
//     }

//     #pragma omp parallel for reduction(+:sumPar)
//     for (int i = 0; i < n; i++) {
//         sumPar += arr[i];
//     }

//     int avgPar = sumPar / n;

//     end = omp_get_wtime();

//     cout << "Parallel (" << threads << ") Min: " << minPar
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Parallel (" << threads << ") Max: " << maxPar
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Parallel (" << threads << ") Sum: " << sumPar
//          << " (" << (end - start) * 1000 << "ms)\n";

//     cout << "Parallel (" << threads << ") Average: " << avgPar
//          << " (" << (end - start) * 1000 << "ms)\n";

//     return 0;
// }

// MINIMAL FIX
// Replace:
// #include <omp.h>
// With nothing.
// Replace:
// int threads = omp_get_max_threads();
// With:
// int threads = 4;