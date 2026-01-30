#!/bin/bash

rm -rf build 

mkdir build
cd build
cmake ..
cmake --build .
#48 32 24 16 8 4 2 
values=(48) # run with max threads
for i in "${values[@]}"
do
    # Bind threads to cores
    export VERBOSE=1
    export OMP_NUM_THREADS=$i
    export GOMP_CPU_AFFINITY="0-$((i - 1))"
    export OMP_DISPLAY_ENV=verbose
    export OMP_DISPLAY_AFFINITY=true
    
    # Confirm the environment variables are set
    echo "VERBOSE = $VERBOSE"
    echo "OMP_NUM_THREADS = $OMP_NUM_THREADS"
    echo "OMP_DISPLAY_ENV = $OMP_DISPLAY_ENV"
    echo "OMP_DISPLAY_AFFINITY = $OMP_DISPLAY_AFFINITY"
    echo "GOMP_CPU_AFFINITY = $GOMP_CPU_AFFINITY"

    #numactl --cpunodebind=0,1 --membind=0,1 ./benchmarks --benchmark_repetitions=1 --benchmark_out_format=json --benchmark_out="benchmark_results_threads_${i}.json"
    numactl --cpunodebind=0,1 --membind=0,1 ./benchmark_RQC --benchmark_repetitions=1 --benchmark_out_format=json --benchmark_out="benchmark_RQC_results_threads_${i}.json"
done 
