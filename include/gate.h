#ifndef GATE_H
#define GATE_H

#include "operator.h"
#include <stdio.h>

/**
 * @brief Represents a quantum gate carrying additional information about target qubits and number
 * of target qubits along with the operator.
 */
typedef struct {
    Operator op;
    size_t num_control_qubits; /** Number of control qubits involved in the operation*/
    size_t* control_qubits;    /** Ordered indices of control qubits in the quantum circuit*/
    size_t num_target_qubits;  /** Number of target qubits involved in the operation*/
    size_t* target_qubits;     /** Ordered indices of target qubits in the quantum circuit*/
} Gate;

/**
 * Apply a quantum gate to a quantum state with any number of qubits greater than or equal to that
 * on gate's operator acts upon
 *
 * @param a A quantum state in the quantum circuit
 * @param gate The gate that acts upon the quantum state
 *
 * @returns The quantum state obtained when `gate` acts upon `a`
 */
QuantumState apply_gate(QuantumState a, Gate gate);

#endif