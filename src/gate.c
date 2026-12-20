#include "gate.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

QuantumState apply_gate(QuantumState a, Gate gate) {
    size_t n = a.num_qubits, c = gate.num_control_qubits, t = gate.num_target_qubits;
    size_t k = c + t;
    size_t num_groups = 1ULL << (n - k);
    size_t num_local_states = 1ULL << k;
    for (size_t i = 0; i < num_groups; i++) {
        QuantumState local_state;
        local_state.num_qubits = (size_t)k;
        local_state.size =
            num_local_states; // Since the number of elements in quantum state will also be 2^k
        local_state.amplitudes = malloc(sizeof(Complex) * num_local_states);

        if (local_state.amplitudes == NULL) {
            return (QuantumState){0};
        }

        size_t base = 0;
        size_t spectator_bit = 0;

        // Construct base index from spectator qubits.
        for (size_t q = 0; q < n; q++) {
            bool is_gate_qubit = false;

            for (size_t p = 0; p < c; p++) {
                if (gate.control_qubits[p] == q) {
                    is_gate_qubit = true;
                    break;
                }
            }

            if (!is_gate_qubit) {
                for (size_t p = 0; p < t; p++) {
                    if (gate.target_qubits[p] == q) {
                        is_gate_qubit = true;
                        break;
                    }
                }
            }

            if (!is_gate_qubit) {
                size_t bit = (i >> spectator_bit) & 1ULL;
                if (bit)
                    base |= 1ULL << q;
                spectator_bit++;
            }
        }

        // Gather amplitudes.
        for (size_t j = 0; j < num_local_states; j++) {
            size_t global_index = base;

            // Controls occupy the first c local bit positions.
            for (size_t p = 0; p < c; p++) {
                size_t bit = (j >> (k - 1 - p)) & 1ULL;
                if (bit)
                    global_index |= 1ULL << gate.control_qubits[p];
            }

            // Targets occupy the remaining t local bit positions.
            for (size_t p = 0; p < t; p++) {
                size_t bit = (j >> (t - 1 - p)) & 1ULL;
                if (bit)
                    global_index |= 1ULL << gate.target_qubits[p];
            }

            local_state.amplitudes[j] = a.amplitudes[global_index];
        }

        QuantumState result = operate_on_quantum_state(gate.op, local_state);

        if (result.amplitudes == NULL) {
            free(local_state.amplitudes);
            return (QuantumState){0};
        }

        for (size_t j = 0; j < num_local_states; j++) {
            size_t global_index = base;

            for (size_t p = 0; p < c; p++) {
                size_t bit = (j >> (k - 1 - p)) & 1ULL;
                if (bit)
                    global_index |= 1ULL << gate.control_qubits[p];
            }

            for (size_t p = 0; p < t; p++) {
                size_t bit = (j >> (t - 1 - p)) & 1ULL;
                if (bit)
                    global_index |= 1ULL << gate.target_qubits[p];
            }

            a.amplitudes[global_index] = result.amplitudes[j];
        }

        if (result.amplitudes != local_state.amplitudes)
            free(result.amplitudes);
        free(local_state.amplitudes);
    }
    return a;
}