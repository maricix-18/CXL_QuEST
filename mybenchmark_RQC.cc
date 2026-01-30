#include <benchmark/benchmark.h>
#include "quest.h"
#include <iostream>
#include <random>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

#define MIN_QUBITS 20
#define MAX_QUBITS 35
auto min_estimator = [](const std::vector<double>& v) -> double {return *(std::min_element(std::begin(v), std::end(v)));};

// Parser for QASM files
// Evaluate simple expressions like "pi*0.5"
double evalExpression(const string &expr) {
    string s = expr;
    // replace "pi" with M_PI
    size_t pos;
    while ((pos = s.find("pi")) != string::npos) {
        s.replace(pos, 2, to_string(M_PI));
    }

    double result = 1.0;
    size_t mulPos = s.find("*");
    if (mulPos != string::npos) {
        double left = stod(s.substr(0, mulPos));
        double right = stod(s.substr(mulPos + 1));
        result = left * right;
    } else {
        result = stod(s);
    }
    return result;
}

// Parse qubit index from "q[x]"
int parseQubitIndex(const string &token) {
    size_t start = token.find("[");
    size_t end = token.find("]");
    if (start == string::npos || end == string::npos || end <= start) return -1;
    return stoi(token.substr(start + 1, end - start - 1));
}

// Split string by comma
vector<string> split(const string &s, char delim) {
    vector<string> elems;
    stringstream ss(s);
    string item;
    while (getline(ss, item, delim)) {
        elems.push_back(item);
    }
    return elems;
}

void read_file_apply_gates(const string& filepath, Qureg &qureg)
{
	ifstream infile(filepath);
	if (!infile.is_open()) {
		cerr << "Cannot open QASM file: " << filepath << endl;
		return;
	}

	string line;
	while (getline(infile, line)) {
		// Remove comments and trim
		size_t commentPos = line.find("//");
		if (commentPos != string::npos) line = line.substr(0, commentPos);
		if (line.empty()) continue;
		if (line.find("OPENQASM") != string::npos || line.find("include") != string::npos) continue;
		if (line.find("qreg") != string::npos) continue; // skip qreg line

		// Remove trailing semicolon
		if (!line.empty() && line.back() == ';') line.pop_back();

		// Identify gate and parameters
		size_t parenPos = line.find("(");
		string gate;
		string params;
		if (parenPos != string::npos) {
			gate = line.substr(0, parenPos);
			size_t closeParen = line.find(")", parenPos);
			params = line.substr(parenPos + 1, closeParen - parenPos - 1);
		} else {
			// Gate without parameters (sx, sxdg, s)
			size_t spacePos = line.find(" ");
			gate = line.substr(0, spacePos);
		}

		// Extract qubit indices (last token, possibly multiple qubits)
		size_t spacePos = line.rfind(" ");
		string qubitToken = (spacePos != string::npos) ? line.substr(spacePos + 1) : "";
		vector<string> qubitsTokens = split(qubitToken, ',');

		vector<int> qubitIndices;
		for (auto &qt : qubitsTokens) {
			int idx = parseQubitIndex(qt);
			if (idx >= 0) qubitIndices.push_back(idx);
		}

		// Apply gate
		if (gate == "rx") {
			double theta = evalExpression(params);
			applyRotateX(qureg, qubitIndices[0], theta);
		} else if (gate == "ry") {
			double theta = evalExpression(params);
			applyRotateY(qureg, qubitIndices[0], theta);
		} else if (gate == "rz") {
			double theta = evalExpression(params);
			applyRotateZ(qureg, qubitIndices[0], theta);
		} else if (gate == "u2") {
			auto p = split(params, ',');
			double phi = evalExpression(p[0]);
			double lambda = evalExpression(p[1]);
			applyRotateZ(qureg, qubitIndices[0], phi);
			applyRotateY(qureg, qubitIndices[0], M_PI/2);
			applyRotateZ(qureg, qubitIndices[0], lambda);
		} else if (gate == "u3") {
			auto p = split(params, ',');
			double theta = evalExpression(p[0]);
			double phi = evalExpression(p[1]);
			double lambda = evalExpression(p[2]);
			applyRotateZ(qureg, qubitIndices[0], phi);
			applyRotateY(qureg, qubitIndices[0], theta);
			applyRotateZ(qureg, qubitIndices[0], lambda);
		} else if (gate == "sx") {
			//applySqrtX(qureg, qubitIndices[0]);
			//sqrtX(qureg, qubitIndices[0]);
			applyRotateX(qureg, qubitIndices[0], M_PI/2);
		} else if (gate == "sxdg") {
			//adjSqrtX(qureg, qubitIndices[0]);
			applyRotateX(qureg, qubitIndices[0], -M_PI/2);
		} else if (gate == "s") {
			//phaseShift(qureg, qubitIndices[0], M_PI/2);
			applyPhaseShift(qureg, qubitIndices[0], M_PI/2);
		} else if (gate == "cx") {
			//controlledNot(qureg, qubitIndices[0], qubitIndices[1]);
			applyControlledPauliX(qureg, qubitIndices[0], qubitIndices[1]);
		} else {
			cerr << "Unknown gate: " << gate << endl;
		}
	}
	infile.close();
}

// RQC - Google Sycamore

static void Benchmark_RQC_24(benchmark::State& state) {
	// RQC of 24 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n24_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_24");
	
}
BENCHMARK(Benchmark_RQC_24)->Arg(24)->ComputeStatistics("min", min_estimator);

static void Benchmark_RQC_28(benchmark::State& state) {
	// RQC of 28 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n28_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_28");
	
}
BENCHMARK(Benchmark_RQC_28)->Arg(28)->ComputeStatistics("min", min_estimator);

static void Benchmark_RQC_32(benchmark::State& state) {
	// RQC of 32 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n32_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_32");
	
}
BENCHMARK(Benchmark_RQC_32)->Arg(32)->ComputeStatistics("min", min_estimator);

static void Benchmark_RQC_34(benchmark::State& state) {
	// RQC of 34 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n34_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_34");
	
}
BENCHMARK(Benchmark_RQC_34)->Arg(34)->ComputeStatistics("min", min_estimator);

static void Benchmark_RQC_36(benchmark::State& state) {
	// RQC of 36 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n36_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_36");
	
}
BENCHMARK(Benchmark_RQC_36)->Arg(36)->ComputeStatistics("min", min_estimator);

static void Benchmark_RQC_38(benchmark::State& state) {
	// RQC of 38 from https://datadryad.org/dataset/doi:10.5061/dryad.k6t1rj8#usage
	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	for (auto _: state){
		read_file_apply_gates("../google_data_benchmarks/circuit_n38_m14_s0_e0_pEFGH.qasm", qureg);
	}
	
	destroyQureg(qureg);
	state.SetLabel("RQC_38");
	
}
BENCHMARK(Benchmark_RQC_38)->Arg(38)->ComputeStatistics("min", min_estimator);
	
// RQC - Cliffords
static void Benchmark_RQC_Clifford(benchmark::State& state) {
	// Random RQC circuit made out of clifford gates
	std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> gateDist(0, 4); // 0:H, 1:S, 2:Sdg, 3:CX
    std::uniform_int_distribution<> qubitDist(0, state.range(0) - 1);

	if (isQuESTEnvInit() == 0)
		initQuESTEnv();
    Qureg qureg = createQureg(state.range(0));

	// consider n gates for n qubit circuits
	int ngates = state.range(0); // number of random gates

	for (auto _: state){
		for (int i = 0; i < ngates; i++) {
			int g = gateDist(gen);

			if (g == 0) { // H
				int q = qubitDist(gen);
				applyHadamard(qureg, q);
				std::cout << "H q[" << q << "]\n";
			}
			else if (g == 1) { // S
				int q = qubitDist(gen);
				//phaseS(qureg, q);
				applyPhaseShift(qureg, q, M_PI/2);
				std::cout << "S q[" << q << "]\n";
			}
			else if (g == 2) { // S†
				int q = qubitDist(gen);
				//phaseSdg(qureg, q);
				applyRotateX(qureg, q, -M_PI/2);
				std::cout << "Sdg q[" << q << "]\n";
			}
			else if (g == 3) { // CX
				int control = qubitDist(gen);
				int target = qubitDist(gen);
				while (target == control) target = qubitDist(gen); // avoid self-CX
				//controlledNot(qureg, control, target);
				applyControlledPauliX(qureg, control, target);
				std::cout << "CX q[" << control << "],q[" << target << "]\n";
			}
		}
	}
	destroyQureg(qureg);
	state.SetLabel("RQC_Clifford");
	
}
BENCHMARK(Benchmark_RQC_Clifford)->DenseRange(MIN_QUBITS,MAX_QUBITS)->ComputeStatistics("min", min_estimator);


BENCHMARK_MAIN();