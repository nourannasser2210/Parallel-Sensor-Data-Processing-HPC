#include <iostream>
#include <vector>
#include <fstream>
#include <climits>
#include <mpi.h>

using namespace std;

int main(int argc, char* argv[]) {

    // 1. Initialize MPI
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int N = 1000000;

    // Each process gets an equal portion
    int local_N = N / size;

    // 2. Create arrays
    vector<int> A, B, C;

    vector<int> local_A(local_N);
    vector<int> local_B(local_N);
    vector<int> local_C(local_N);

    // 3. Read sequential results
    long long seq_sum = 0;
    int seq_maximum = 0;
    int seq_count = 0;

    if (rank == 0) {

        A.resize(N);
        B.resize(N);
        C.resize(N);

        // Initialize sensor data
        for (int i = 0; i < N; i++) {
            A[i] = (i * 17 + 13) % 100;
            B[i] = (i * 29 + 7) % 100;
        }

        ifstream file("sequential_results.txt");

        if (!file.is_open()) {
            cout << "Error: Sequential results file not found!"
                << endl;

            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        file >> seq_sum;
        file >> seq_maximum;
        file >> seq_count;

        file.close();
    }

    // 4. Synchronize processes before timing
    MPI_Barrier(MPI_COMM_WORLD);

    double start_time = MPI_Wtime();

    // 5. Distribute arrays
    MPI_Scatter(
        rank == 0 ? A.data() : nullptr,
        local_N,
        MPI_INT,
        local_A.data(),
        local_N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    MPI_Scatter(
        rank == 0 ? B.data() : nullptr,
        local_N,
        MPI_INT,
        local_B.data(),
        local_N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    // 6. Local computation
    long long local_sum = 0;
    int local_maximum = INT_MIN;
    int local_count = 0;

    for (int i = 0; i < local_N; i++) {

        local_C[i] = local_A[i] + local_B[i];

        local_sum += local_C[i];

        if (local_C[i] > local_maximum)
            local_maximum = local_C[i];

        if (local_C[i] >= 50)
            local_count++;
    }

    // 7. Gather final results
    long long total_sum = 0;
    int total_maximum = INT_MIN;
    int total_count = 0;

    MPI_Reduce(
        &local_sum,
        &total_sum,
        1,
        MPI_LONG_LONG_INT,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    MPI_Reduce(
        &local_maximum,
        &total_maximum,
        1,
        MPI_INT,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    MPI_Reduce(
        &local_count,
        &total_count,
        1,
        MPI_INT,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    // Collect all parts of C on Process 0
    MPI_Gather(
        local_C.data(),
        local_N,
        MPI_INT,
        rank == 0 ? C.data() : nullptr,
        local_N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    MPI_Barrier(MPI_COMM_WORLD);

    double end_time = MPI_Wtime();

    // 8. Display results on Process 0 only
    if (rank == 0) {

        cout << "\n===== MPI Results =====" << endl;

        cout << "Number of Processes: " << size << endl;

        cout << "Sum = " << total_sum << endl;

        cout << "Maximum = " << total_maximum << endl;

        cout << "Count (C[i] >= 50) = "
            << total_count << endl;

        cout << "Execution Time = "
            << end_time - start_time
            << " seconds" << endl;

        // 9. Correctness check
        if (total_sum == seq_sum &&
            total_maximum == seq_maximum &&
            total_count == seq_count) {

            cout << "Correctness Check: PASSED" << endl;

        }
        else {

            cout << "Correctness Check: FAILED" << endl;
        }

        // Save MPI results
        ofstream output("mpi_results.txt");

        if (output.is_open()) {

            output << total_sum << endl;
            output << total_maximum << endl;
            output << total_count << endl;

            output.close();

            cout << "MPI results saved successfully!" << endl;
        }
    }

    // 10. Finalize MPI
    MPI_Finalize();

    return 0;
}
