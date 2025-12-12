// SPDX-License-Identifier: BSD-2-Clause
/*
 * Minimal Map Implementation for OP-TEE TA
 * Replacement for std::map<uint256_t, uint256_t>
 * Simple array-based implementation
 */

#ifndef MINIMAL_MAP_H
#define MINIMAL_MAP_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <tee_api.h>

#define MAP_MAX_ENTRIES 256  // Max 256 key-value pairs
#define UINT256_SIZE 32      // 32 bytes = 256 bits

// 256-bit unsigned integer (simple byte array)
typedef struct {
    uint8_t bytes[UINT256_SIZE];
} uint256_t;

// Map entry
typedef struct {
    uint256_t key;
    uint256_t value;
    bool used;
} MapEntry;

// Map structure
typedef struct {
    MapEntry entries[MAP_MAX_ENTRIES];
    size_t size;
} MinimalMap;

// Compare two uint256_t
static inline int uint256_compare(const uint256_t* a, const uint256_t* b) {
    return TEE_MemCompare(a->bytes, b->bytes, UINT256_SIZE);
}

// Initialize map
static inline void map_init(MinimalMap* m) {
    m->size = 0;
    TEE_MemFill(m->entries, 0, sizeof(m->entries));
}

// Find entry by key
static inline MapEntry* map_find(MinimalMap* m, const uint256_t* key) {
    for (size_t i = 0; i < MAP_MAX_ENTRIES; i++) {
        if (m->entries[i].used && uint256_compare(&m->entries[i].key, key) == 0) {
            return &m->entries[i];
        }
    }
    return NULL;
}

// Insert or update key-value pair
static inline TEE_Result map_set(MinimalMap* m, const uint256_t* key, const uint256_t* value) {
    // Check if key exists
    MapEntry* entry = map_find(m, key);
    if (entry) {
        // Update existing
        TEE_MemMove(&entry->value, value, sizeof(uint256_t));
        return TEE_SUCCESS;
    }
    
    // Find empty slot
    for (size_t i = 0; i < MAP_MAX_ENTRIES; i++) {
        if (!m->entries[i].used) {
            TEE_MemMove(&m->entries[i].key, key, sizeof(uint256_t));
            TEE_MemMove(&m->entries[i].value, value, sizeof(uint256_t));
            m->entries[i].used = true;
            m->size++;
            return TEE_SUCCESS;
        }
    }
    
    return TEE_ERROR_OVERFLOW;
}

// Get value by key (returns NULL if not found)
static inline const uint256_t* map_get(MinimalMap* m, const uint256_t* key) {
    MapEntry* entry = map_find(m, key);
    return entry ? &entry->value : NULL;
}

// Remove entry by key
static inline bool map_remove(MinimalMap* m, const uint256_t* key) {
    MapEntry* entry = map_find(m, key);
    if (entry) {
        entry->used = false;
        TEE_MemFill(entry, 0, sizeof(MapEntry));
        m->size--;
        return true;
    }
    return false;
}

// Clear map
static inline void map_clear(MinimalMap* m) {
    map_init(m);
}

// Get map size
static inline size_t map_size(const MinimalMap* m) {
    return m->size;
}

#endif /* MINIMAL_MAP_H */
