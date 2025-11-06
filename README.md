# HLS FIR Filter Optimization - Lab 2

This project demonstrates the process of accelerating a FIR (Finite Impulse Response) filter design using Vivado High-Level Synthesis (HLS). The goal is to showcase the performance improvements gained by applying parallelization techniques through HLS pragmas.

## Implementations

This lab explores two primary FIR filter implementations:

1.  **`source_fir.cpp`**: A standard FIR filter that processes one complex sample at a time.
2.  **`second_part/coeff_symm.cpp`**: A FIR filter optimized for symmetric coefficients, which processes a batch of 256 samples in a single function call.

## Optimization and Parallelization

We optimized the `source_fir.cpp` implementation by systematically removing performance bottlenecks.

### 1. Baseline Performance (Unoptimized)

Initially, without any HLS pragmas, the `source_fir.cpp` design had the following performance:

*   **Latency**: 233 cycles
*   **Interval**: 233 cycles

This was due to several bottlenecks, including sequential memory access and loop-carried dependencies.

### 2. Applying Parallelization (Optimized)

We applied several HLS pragmas to introduce parallelism:

*   `#pragma HLS ARRAY_PARTITION`
    *   **Purpose**: To break down arrays into individual registers, allowing for simultaneous access to all data elements. This removed the memory access bottleneck.

*   `#pragma HLS PIPELINE`
    *   **Purpose**: To create a pipelined hardware architecture (like an assembly line) for loops. This allows the hardware to begin processing the next piece of data before the current one is finished, dramatically improving throughput.

*   `#pragma HLS UNROLL`
    *   **Purpose**: To duplicate hardware for loop operations, allowing all iterations of a loop to execute in parallel in a single clock cycle.

### 3. Final Performance (Optimized `source_fir.cpp`)

After applying these pragmas and resolving loop dependencies, the final optimized `source_fir.cpp` design achieved:

*   **Latency**: 33 cycles
*   **Interval**: 33 cycles

This represents a **~7x performance improvement** over the unoptimized baseline, clearly demonstrating the power of HLS for hardware acceleration.

### 4. Optimized `coeff_symm.cpp` Performance

The `coeff_symm.cpp` implementation, designed for batch processing of 256 samples, achieved:

*   **Latency**: 261 cycles
*   **Interval**: 261 cycles

This indicates that the function processes approximately one sample per clock cycle for the entire batch, which is highly optimized for its design.

## How to Use

1.  **C Simulation**: Use the provided testbenches (`firtb.cpp` and `coeff_symm_testbench.cpp`) in Vivado HLS to verify the functional correctness of the C++ code.
2.  **C Synthesis**: Synthesize the design files (`source_fir.cpp` or `coeff_symm.cpp`) to generate hardware. Analyze the synthesis reports to see the performance (Latency and Interval) and resource usage.