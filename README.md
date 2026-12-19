# Parallel Sensor Data Processing | High Performance Computing (HPC)

**A comparative C++ implementation of sequential computing, OpenMP shared-memory parallelism, and MPI distributed-memory programming for sensor data processing.**

The project processes **1,000,000 integer sensor readings** from each of two sources, combines them, validates their aggregate statistics, and benchmarks the same workload with 1, 2, and 4 workers. It demonstrates practical parallel programming, reductions, message passing, performance measurement, speedup, and parallel efficiency.

## Performance at a glance

![Measured mean execution time: Sequential, OpenMP and MPI](assets/performance-comparison.png)

**Best measured configuration:** OpenMP with 2 threads — 1.600 ms mean execution time, 1.3749× speedup, and 68.74% parallel efficiency on the tested machine.

## What the project does

- Generates deterministic simulated sensor readings in arrays `A` and `B`, each containing 1,000,000 elements.
- Adds corresponding values to produce `C[i] = A[i] + B[i]`.
- Computes the **sum**, **maximum**, and **number of values greater than or equal to 50**.
- Implements identical processing in sequential C++, OpenMP, and MPI; the parallel programs compare their statistics with the sequential reference.
- Measures execution time and benchmarks each parallel model with 1, 2, and 4 workers.

```mermaid
flowchart TD
    A[Sensor arrays A and B] --> B{Execution model}
    B --> C[Sequential loop]
    B --> D[OpenMP parallel for + reduction]
    B --> E[MPI scatter + local work + reduce + gather]
    C --> F[Array C and statistics]
    D --> F
    E --> F
    F --> G[Validate results and compare performance]
```

## Three implementations

| Approach | Parallelism model | Key C++ / API concepts |
| --- | --- | --- |
| [Sequential](Task1_Sequential/sequential.cpp) | Single execution flow | Array addition, aggregate statistics, `omp_get_wtime()` |
| [OpenMP](Task2_OpenMP/openmp.cpp) | Shared-memory threads | `#pragma omp parallel for`, sum/max reductions, thread IDs |
| [MPI](Task3_MPI/mpi.cpp) | Independent communicating processes | `MPI_Init`, `MPI_Scatter`, local statistics, `MPI_Reduce`, `MPI_Gather`, `MPI_Wtime` |

## Correctness and results

All implementations produced the same verified statistics:

| Metric | Result |
| --- | ---: |
| Array length | 1,000,000 |
| Sum | 99,000,000 |
| Maximum | 188 |
| Count of `C[i] >= 50` | 870,000 |

The benchmark uses **five measured runs per configuration (35 total)**. All 30 parallel correctness checks passed.

| Method | Workers | Mean time (ms) | Speedup | Efficiency |
| --- | ---: | ---: | ---: | ---: |
| Sequential | 1 | 2.200 | 1.0000 | 100.00% |
| OpenMP | 1 | 2.400 | 0.9167 | 91.67% |
| **OpenMP** | **2** | **1.600** | **1.3749** | **68.74%** |
| OpenMP | 4 | 2.000 | 1.1000 | 27.50% |
| MPI | 1 | 6.479 | 0.3395 | 33.95% |
| MPI | 2 | 6.380 | 0.3448 | 17.24% |
| MPI | 4 | 5.702 | 0.3858 | 9.64% |

**Speedup** = mean sequential time / mean parallel time  
**Parallel efficiency** = (speedup / number of workers) × 100%

See the [raw five-run measurements and calculated metrics](benchmarks/benchmark_results.csv).

> **Benchmark context:** Windows, GCC 16.2.0 with `-O2`, OpenMP, and Microsoft MPI 10.1.12498.52. Input initialization and output are excluded from the timed interval. MPI also times distribution, reductions, gathering, and synchronization. The workload is short, so scheduling, timer resolution, memory behavior and communication overhead may affect timings. These results describe this experiment, not universal rankings.

## Execution evidence

Original console captures from separate verification runs. Times shown in the screenshots are individual runs, not the benchmark means.

<details>
<summary>Sequential output</summary>

![Sequential execution](assets/screenshots/01_Sequential.png)

</details>

<details>
<summary>OpenMP: 1, 2, and 4 threads</summary>

![OpenMP execution with three worker configurations](assets/screenshots/02_OpenMP.png)

</details>

<details>
<summary>MPI: 1, 2, and 4 processes</summary>

![MPI with one process](assets/screenshots/03_MPI_1.png)
![MPI with two processes](assets/screenshots/04_MPI_2.png)
![MPI with four processes](assets/screenshots/05_MPI_4.png)

</details>

## How to build and run

### Windows / VS Code (verified)

Requirements: a 64-bit GCC/G++ installation with OpenMP, [Microsoft MPI Runtime and SDK](https://www.microsoft.com/en-us/download/details.aspx?id=105289), and Command Prompt. The MPI commands assume the SDK is installed at its default path.

Clone the repository and open its root:

```cmd
git clone https://github.com/nourannasser2210/Parallel-Sensor-Data-Processing-HPC.git
cd Parallel-Sensor-Data-Processing-HPC
```

Build:

```cmd
g++ -O2 -fopenmp Task1_Sequential\sequential.cpp -o Results\sequential.exe
g++ -O2 -fopenmp Task2_OpenMP\openmp.cpp -o Results\openmp.exe
g++ -O2 -I"C:\Program Files (x86)\Microsoft SDKs\MPI\Include" Task3_MPI\mpi.cpp -L"C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64" -lmsmpi -o Results\mpi.exe
```

Run Sequential first; it creates the baseline results file required by both parallel implementations.

```cmd
cd Results
sequential.exe
openmp.exe
mpiexec -n 1 mpi.exe
mpiexec -n 2 mpi.exe
mpiexec -n 4 mpi.exe
```

OpenMP automatically tests all three thread counts. To reproduce the benchmark, execute each configuration five times and calculate its arithmetic mean.

### Linux (portable build example)

With GCC/OpenMP and an MPI implementation providing `mpic++` and `mpirun`:

```bash
g++ -O2 -fopenmp Task1_Sequential/sequential.cpp -o Results/sequential
g++ -O2 -fopenmp Task2_OpenMP/openmp.cpp -o Results/openmp
mpic++ -O2 Task3_MPI/mpi.cpp -o Results/mpi
cd Results
./sequential
./openmp
mpirun -np 1 ./mpi
mpirun -np 2 ./mpi
mpirun -np 4 ./mpi
```

Linux commands are provided for portability; the recorded benchmark was verified on Windows. The included Visual Studio solution provides an alternative IDE setup.

## Repository structure

```text
Parallel-Sensor-Data-Processing-HPC/
├── Task1_Sequential/          # Sequential C++ implementation
├── Task2_OpenMP/              # OpenMP implementation
├── Task3_MPI/                 # MPI implementation
├── Results/                   # Generated result files and binaries
├── benchmarks/               # Raw timing measurements and calculated metrics
├── assets/                   # Performance chart and genuine execution screenshots
└── ParallelSensorProcessing.sln
```

## What we learned

OpenMP with two threads gave the lowest measured mean time. Adding threads or processes does **not** always improve performance: the overhead of communication or coordination can exceed the benefits for a short workload. MPI illustrates the distributed-memory model and its communication cost, while OpenMP illustrates shared-memory parallelism and reductions.

Built as a four-member academic team project for **High Performance Computing (CSC4110)**. Contributions covered sequential processing, the OpenMP implementation, the MPI implementation, and performance analysis and documentation.

**Technical focus:** C++, HPC, parallel computing, OpenMP, MPI, sensor data processing, message passing, reduction, benchmarking, speedup, and parallel efficiency.
