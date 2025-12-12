// SPDX-License-Identifier: BSD-2-Clause
/*
 * Minimal Vector Implementation for OP-TEE TA
 * Replacement for std::vector<uint8_t>
 * No dynamic allocation - uses fixed buffer
 */

#ifndef MINIMAL_VECTOR_H
#define MINIMAL_VECTOR_H

#include <stdint.h>
#include <string.h>
#include <tee_api.h>

#define VECTOR_MAX_SIZE 4096  // 4KB max per vector

typedef struct {
    uint8_t data[VECTOR_MAX_SIZE];
    size_t size;
    size_t capacity;
} MinimalVector;

// Initialize vector
static inline void vector_init(MinimalVector* v) {
    v->size = 0;
    v->capacity = VECTOR_MAX_SIZE;
    TEE_MemFill(v->data, 0, VECTOR_MAX_SIZE);
}

// Push back one byte
static inline TEE_Result vector_push_back(MinimalVector* v, uint8_t value) {
    if (v->size >= v->capacity) {
        return TEE_ERROR_OVERFLOW;
    }
    v->data[v->size++] = value;
    return TEE_SUCCESS;
}

// Get element at index
static inline uint8_t vector_at(const MinimalVector* v, size_t index) {
    return (index < v->size) ? v->data[index] : 0;
}

// Get size
static inline size_t vector_size(const MinimalVector* v) {
    return v->size;
}

// Clear vector
static inline void vector_clear(MinimalVector* v) {
    v->size = 0;
    TEE_MemFill(v->data, 0, v->capacity);
}

// Copy from buffer
static inline TEE_Result vector_copy_from(MinimalVector* v, const uint8_t* src, size_t len) {
    if (len > v->capacity) {
        return TEE_ERROR_OVERFLOW;
    }
    TEE_MemMove(v->data, src, len);
    v->size = len;
    return TEE_SUCCESS;
}

// Get data pointer
static inline const uint8_t* vector_data(const MinimalVector* v) {
    return v->data;
}

#endif /* MINIMAL_VECTOR_H */
