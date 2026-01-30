#include <benchmark/benchmark.h>
#include "quest.h"
#include <iostream>
#include <random>

auto min_estimator = [](const std::vector<double>& v) -> double {return *(std::min_element(std::begin(v), std::end(v)));};

#define MIN_QUBITS 35
#define MAX_QUBITS 35


// Benchmark one qubit gate
static void Benchmark_H(benchmark::State& state) {
	// Apply Hadamard on the last qubit
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));
	
	for (auto _: state){
		applyHadamard(qureg, state.range(0) - 1);
	}
	
	destroyQureg(qureg);
	state.SetLabel("H");
}
BENCHMARK(Benchmark_H)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);

// Benchmark two-qubit gate
static void Benchmark_CNOT(benchmark::State& state) {
	// Apply CNOT with control first qubit and target last qubit
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));
	
	for (auto _: state){
		applyControlledPauliX(qureg, 0, state.range(0) - 1);
	}
	
	destroyQureg(qureg);
	state.SetLabel("CNOT");
	
}
BENCHMARK(Benchmark_CNOT)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);

// Toffoli
static void Benchmark_Toffoli(benchmark::State& state) {
	// Apply Toffoli with control (0, 1) qubits and target last qubit
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));
	int controls[] = {0,1};
	for (auto _: state){
		applyMultiControlledPauliX(qureg, controls, 2, state.range(0) - 1);
	}
	
	destroyQureg(qureg);
	state.SetLabel("Toffoli");
	
}
BENCHMARK(Benchmark_Toffoli)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);

// QFT - built in
static void Benchmark_QFT(benchmark::State& state) {
	// built in QFT
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));
	
	for (auto _: state){
		applyFullQuantumFourierTransform(qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("QFT");
	
}
BENCHMARK(Benchmark_QFT)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);

// Shor
// static void Benchmark_SHOR(benchmark::State& state) {
// 	// built in QFT
// 	if (isQuESTEnvInit() == 0)
// 		initQuESTEnv();
//     Qureg qureg = createQureg(state.range(0));
	
// 	for (auto _: state){
		
// 	}
	
// 	destroyQureg(qureg);
// 	state.SetLabel("SHOR");
	
// }
// BENCHMARK(Benchmark_SHOR)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);

// Grover
// void applyOracle(Qureg &qureg, int numQubits, int& omega)
// {
	
// }
// void applyDiffuser(Qureg &qureg, int numQubits)
// {
	
// }

// void measureResult(Qureg &qureg, int& omega)
// {
	
// }

// void applyGrover(Qureg &qureg, int& omega, int numQubits)
// {
//     int numElems = (int) pow(2, numQubits);
//     int numReps = ceil(M_PI/4 * sqrt(numElems));

//     // prepare |+><+|
//     initPlusState(qureg);

//     // repeatedly apply Grover's iteration
//     for (int r=0; r<numReps; r++) {
//         applyOracle(qureg, numQubits, omega);
//         applyDiffuser(qureg, numQubits);
//     }

//     // collapse into the output classical state
//     measureResult(qureg, omega);
// }

// static void Benchmark_Grover(benchmark::State& state) {
// 	// randomly selected value to find Grover
// 	// https://quest.qtechtheory.org/docs/grovers-search/
// 	if (isQuESTEnvInit() == 0)
// 		initQuESTEnv();
//     Qureg qureg = createQureg(state.range(0));
// 	int numElems = (int) pow(2, state.range(0));
//     // randomly choose the element for which to search
//     srand(time(NULL));

//     int omega = rand() % numElems;

// 	for (auto _: state){
// 		applyGrover(qureg, omega, state.range(0);
// 	}
	
// 	destroyQureg(qureg);
// 	state.SetLabel("GROVER");
	
// }
// BENCHMARK(Benchmark_Grover)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);


BENCHMARK_MAIN();