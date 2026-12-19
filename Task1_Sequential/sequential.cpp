#include <fstream>
#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

int main() {

    const int N = 1000000;

    // Create arrays
    vector<int> A(N);
    vector<int> B(N);
    vector<int> C(N);

    // Initialize arrays
    for (int i = 0; i < N; i++) {
        A[i] = (i * 17 + 13) % 100;
        B[i] = (i * 29 + 7) % 100;
    }

    // Variables for statistics
    long long sum = 0;
    int maximum = 0;
    int count = 0;

    // Start measuring execution time
    double start_time = omp_get_wtime();

    // Sequential processing
    for (int i = 0; i < N; i++) {

        C[i] = A[i] + B[i];

        sum += C[i];

        if (C[i] > maximum) {
            maximum = C[i];
        }

        if (C[i] >= 50) {
            count++;
        }
    }

    // End measuring execution time
    double end_time = omp_get_wtime();

    double execution_time = end_time - start_time;

    // Display results
    cout << "===== Sequential Results =====" << endl;

    cout << "Array Size: " << N << endl;

    cout << "Sum = " << sum << endl;

    cout << "Maximum = " << maximum << endl;

    cout << "Count (C[i] >= 50) = " << count << endl;

    cout << "Execution Time = "
        << execution_time << " seconds" << endl;

    // Save Sequential results to a file
    ofstream file("sequential_results.txt");

    if (file.is_open()) {
        file << sum << endl;
        file << maximum << endl;
        file << count << endl;

        file.close();

        cout << "Sequential results saved successfully!" << endl;
    }
    else {
        cout << "Error: Could not save results!" << endl;
    }

    return 0;
}
