#include <fstream>
#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>

using namespace std;

int main() {

    const int N = 1000000;

    vector<int> A(N), B(N), C(N);

    // Initialize arrays
    for (int i = 0; i < N; i++) {
        A[i] = (i * 17 + 13) % 100;
        B[i] = (i * 29 + 7) % 100;
    }

    // Read Sequential results from file
    long long seq_sum;
    int seq_maximum;
    int seq_count;

    ifstream file("sequential_results.txt");

    if (!file.is_open()) {
        cout << "Error: Sequential results file not found!" << endl;
        cout << "Please run Task1 first." << endl;
        return 1;
    }

    file >> seq_sum;
    file >> seq_maximum;
    file >> seq_count;

    file.close();

    cout << "Sequential results loaded successfully!" << endl;


    // Test with 1, 2 and 4 threads
    int thread_counts[] = { 1, 2, 4 };

    for (int t = 0; t < 3; t++) {

        int num_threads = thread_counts[t];

        omp_set_num_threads(num_threads);

        long long sum = 0;
        int maximum = INT_MIN;
        int count = 0;

        cout << "\n===== OpenMP: "
            << num_threads << " Threads =====\n";

        // Display thread information
#pragma omp parallel
        {
#pragma omp critical
            {
                cout << "Thread ID: "
                    << omp_get_thread_num()
                    << " / Total Threads: "
                    << omp_get_num_threads() << endl;
            }
        }

        double start = omp_get_wtime();

        // Parallel array addition and calculations
#pragma omp parallel for reduction(+:sum,count) reduction(max:maximum)
        for (int i = 0; i < N; i++) {

            C[i] = A[i] + B[i];

            sum += C[i];

            if (C[i] > maximum)
                maximum = C[i];

            if (C[i] >= 50)
                count++;
        }

        double end = omp_get_wtime();

        // Display results
        cout << "Sum = " << sum << endl;
        cout << "Maximum = " << maximum << endl;
        cout << "Count (C[i] >= 50) = " << count << endl;

        cout << "Execution Time = "
            << end - start << " seconds" << endl;

        // Compare with Sequential results
        if (sum == seq_sum &&
            maximum == seq_maximum &&
            count == seq_count) {

            cout << "Correctness Check: PASSED\n";
        }
        else {
            cout << "Correctness Check: FAILED\n";
        }
    }

    return 0;
}
