
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "gate.h"

#define EPSILON 1e-12L

static int complex_approx_equal(Complex a, Complex b) {
    return fabsl(a.x - b.x) < EPSILON && fabsl(a.y - b.y) < EPSILON;
}

static int quantum_states_equal(QuantumState a, QuantumState b) {
    if (a.num_qubits != b.num_qubits)
        return 0;
    if (a.size != b.size)
        return 0;
    for (size_t i = 0; i < a.size; i++) {
        if (!complex_approx_equal(a.amplitudes[i], b.amplitudes[i]))
            return 0;
    }
    return 1;
}

static int test_gate_on_basis_state(Gate gate, QuantumState input, QuantumState expected,
                                    const char* description) {
    int failures = 0;

    QuantumState actual = apply_gate(input, gate);

    if (!quantum_states_equal(expected, actual)) {
        failures++;
        printf("FAIL: %s\n", description);

        printf("Expected:\n");
        quantum_state_print(expected);

        printf("Actual:\n");
        quantum_state_print(actual);
    } else {
        printf("PASS: %s\n", description);
    }

    free(input.amplitudes);
    free(expected.amplitudes);

    return failures;
}

static int test_cnot_on_basis_states(void) {
    int failures = 0;

    size_t control_qubits[] = {1};
    size_t target_qubits[] = {0};

    Gate CNOT = {.op = CX_OPERATOR,
                 .control_qubits = control_qubits,
                 .num_control_qubits = 1,
                 .target_qubits = target_qubits,
                 .num_target_qubits = 1};
    failures += test_gate_on_basis_state(CNOT, quantum_states_tensor(ZERO_STATE, ZERO_STATE),
                                         quantum_states_tensor(ZERO_STATE, ZERO_STATE),
                                         "CNOT |00> -> |00>");
    failures +=
        test_gate_on_basis_state(CNOT, quantum_states_tensor(ONE_STATE, ONE_STATE),
                                 quantum_states_tensor(ONE_STATE, ZERO_STATE), "CNOT |11> -> |10>");
    failures +=
        test_gate_on_basis_state(CNOT, quantum_states_tensor(ZERO_STATE, ONE_STATE),
                                 quantum_states_tensor(ZERO_STATE, ONE_STATE), "CNOT |01> -> |01>");
    failures +=
        test_gate_on_basis_state(CNOT, quantum_states_tensor(ONE_STATE, ZERO_STATE),
                                 quantum_states_tensor(ONE_STATE, ONE_STATE), "CNOT |10> -> |11>");

    if (failures == 0)
        printf("PASS: apply_gate | CNOT\n");

    return failures;
}

int main(void) {
    printf("----- TESTING QUANTUM GATES -----\n\n");

    int failures = 0;

    failures += test_cnot_on_basis_states();

    if (failures == 0) {
        printf("\nAll gate tests passed.\n");
        return 0;
    }

    printf("\n%d gate test(s) failed.\n", failures);
    return 1;
}
