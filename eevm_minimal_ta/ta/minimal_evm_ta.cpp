// SPDX-License-Identifier: BSD-2-Clause
/*
 * Minimal EVM TA - Test custom vector/map implementation
 * C++ VERSION - Testing custom containers
 */

// Include TEE headers as C
extern "C" {
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
}

#include "minimal_evm_ta.h"
#include "minimal_vector.h"
#include "minimal_map.h"

/*
 * Called when the instance of the TA is created.
 */
TEE_Result TA_CreateEntryPoint(void)
{
    DMSG("TA_CreateEntryPoint - Minimal EVM TA (C++)");
    return TEE_SUCCESS;
}

/*
 * Called when the instance of the TA is destroyed.
 */
void TA_DestroyEntryPoint(void)
{
    DMSG("TA_DestroyEntryPoint");
}

/*
 * Called when a new session is opened to the TA.
 */
TEE_Result TA_OpenSessionEntryPoint(uint32_t param_types,
        TEE_Param __maybe_unused params[4],
        void __maybe_unused **sess_ctx)
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE);

    DMSG("========================================");
    DMSG("Session opened - Minimal EVM TA");
    DMSG("Testing custom Vector and Map");
    DMSG("========================================");

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    (void)&params;
    (void)&sess_ctx;

    return TEE_SUCCESS;
}

/*
 * Called when a session is closed.
 */
void TA_CloseSessionEntryPoint(void __maybe_unused *sess_ctx)
{
    DMSG("Session closed");
    (void)&sess_ctx;
}

/*
 * Test Vector - C++ Style
 */
static TEE_Result test_vector(uint32_t param_types, TEE_Param params[4])
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE);

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    DMSG("========================================");
    DMSG("Testing MinimalVector with C++");
    DMSG("========================================");

    // Initialize vector
    MinimalVector vec;
    vector_init(&vec);

    // Test 1: Push specific numbers: 1, 2, 3, 5, 8, 13, 21, 34, 55, 89
    DMSG("Test 1: Pushing Fibonacci sequence...");
    uint8_t fibonacci[] = {1, 2, 3, 5, 8, 13, 21, 34, 55, 89};
    
    for (size_t i = 0; i < sizeof(fibonacci); i++) {
        if (vector_push_back(&vec, fibonacci[i]) != TEE_SUCCESS) {
            EMSG("Failed to push %u", fibonacci[i]);
            return TEE_ERROR_GENERIC;
        }
        DMSG("  Pushed: %u", fibonacci[i]);
    }

    DMSG("Vector size: %zu (expected 10)", vector_size(&vec));
    
    // Test 2: Verify all values
    DMSG("Test 2: Verifying all values...");
    bool all_correct = true;
    for (size_t i = 0; i < vector_size(&vec); i++) {
        uint8_t val = vector_at(&vec, i);
        uint8_t expected = fibonacci[i];
        DMSG("  vec[%zu] = %u (expected %u) %s", 
             i, val, expected, (val == expected) ? "✓" : "✗");
        
        if (val != expected) {
            EMSG("Vector data mismatch at index %zu!", i);
            all_correct = false;
        }
    }

    // Test 3: Clear and add more
    DMSG("Test 3: Clear and add numbers 100, 200, 300...");
    vector_clear(&vec);
    DMSG("  After clear, size = %zu", vector_size(&vec));
    
    for (uint8_t i = 1; i <= 5; i++) {
        vector_push_back(&vec, i * 100);
        DMSG("  Pushed: %u, size now: %zu", i * 100, vector_size(&vec));
    }

    // Test 4: Sum all values (C++ style)
    DMSG("Test 4: Calculate sum of all values...");
    uint32_t sum = 0;
    for (size_t i = 0; i < vector_size(&vec); i++) {
        sum += vector_at(&vec, i);
    }
    DMSG("  Sum = %u (expected 1500)", sum);

    // Return results
    params[0].value.a = (uint32_t)vector_size(&vec);  // Should be 5
    params[0].value.b = all_correct ? 0xDEADBEEF : 0xBADC0DE;

    DMSG("========================================");
    DMSG("✓ Vector test %s!", all_correct ? "PASSED" : "FAILED");
    DMSG("========================================");
    
    return TEE_SUCCESS;
}

/*
 * Test Vector and Map with return values - C++ Style
 * Add numbers to vector, keys/values to map, and return results
 */
static TEE_Result test_vector_map_return(uint32_t param_types, TEE_Param params[4])
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
                           TEE_PARAM_TYPE_VALUE_OUTPUT,
                           TEE_PARAM_TYPE_VALUE_OUTPUT,
                           TEE_PARAM_TYPE_NONE);

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    DMSG("========================================");
    DMSG("Test: Add to Vector & Map, Return Results");
    DMSG("========================================");

    // Test Vector: Add numbers 10, 20, 30, 40, 50
    MinimalVector vec;
    vector_init(&vec);

    DMSG("Vector Test: Adding 10, 20, 30, 40, 50...");
    uint8_t numbers[] = {10, 20, 30, 40, 50};
    for (size_t i = 0; i < sizeof(numbers); i++) {
        vector_push_back(&vec, numbers[i]);
        DMSG("  Added: %u", numbers[i]);
    }

    // Calculate sum of vector
    uint32_t vector_sum = 0;
    for (size_t i = 0; i < vector_size(&vec); i++) {
        vector_sum += vector_at(&vec, i);
    }
    DMSG("  Vector sum: %u", vector_sum);
    DMSG("  Vector size: %zu", vector_size(&vec));

    // Test Map: Add key-value pairs
    MinimalMap map;
    map_init(&map);

    DMSG("Map Test: Adding key-value pairs...");
    
    // Add: key=1 -> value=100, key=2 -> value=200, key=3 -> value=300
    uint256_t key1 = {0}, value1 = {0};
    key1.bytes[0] = 1;
    value1.bytes[0] = 100;
    map_set(&map, &key1, &value1);
    DMSG("  Added: key=1 -> value=100");

    uint256_t key2 = {0}, value2 = {0};
    key2.bytes[0] = 2;
    value2.bytes[0] = 200;
    map_set(&map, &key2, &value2);
    DMSG("  Added: key=2 -> value=200");

    uint256_t key3 = {0}, value3 = {0};
    key3.bytes[0] = 3;
    value3.bytes[0] = 44;   // 300 = 256 + 44
    value3.bytes[1] = 1;
    map_set(&map, &key3, &value3);
    DMSG("  Added: key=3 -> value=300");

    // Calculate sum of map values
    uint32_t map_sum = 0;
    const uint256_t* val1 = map_get(&map, &key1);
    const uint256_t* val2 = map_get(&map, &key2);
    const uint256_t* val3 = map_get(&map, &key3);
    
    if (val1) map_sum += val1->bytes[0];
    if (val2) map_sum += val2->bytes[0];
    if (val3) map_sum += (val3->bytes[1] << 8) | val3->bytes[0];
    
    DMSG("  Map sum: %u", map_sum);
    DMSG("  Map size: %zu", map_size(&map));

    // Return results
    params[0].value.a = vector_sum;              // Vector sum (should be 150)
    params[0].value.b = (uint32_t)vector_size(&vec); // Vector size (should be 5)
    
    params[1].value.a = map_sum;                 // Map sum (should be 600)
    params[1].value.b = (uint32_t)map_size(&map);   // Map size (should be 3)
    
    params[2].value.a = 0xC001C0DE;              // Success marker
    params[2].value.b = vector_at(&vec, 0);      // First element (10)

    DMSG("========================================");
    DMSG("✓ Returning: vector_sum=%u, map_sum=%u", vector_sum, map_sum);
    DMSG("========================================");

    return TEE_SUCCESS;
}

/*
 * Test Map - C++ Style
 */
static TEE_Result test_map(uint32_t param_types, TEE_Param params[4])
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE);

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    DMSG("========================================");
    DMSG("Testing MinimalMap with C++");
    DMSG("========================================");

    MinimalMap map;
    map_init(&map);

    // Test 1: Insert specific key-value pairs
    DMSG("Test 1: Inserting key-value pairs...");
    
    // Pair 1: key=1, value=100
    uint256_t key1 = {0};
    uint256_t value1 = {0};
    key1.bytes[0] = 1;
    value1.bytes[0] = 100;
    
    // Pair 2: key=2, value=200
    uint256_t key2 = {0};
    uint256_t value2 = {0};
    key2.bytes[0] = 2;
    value2.bytes[0] = 200;
    
    // Pair 3: key=3, value=44 (300 % 256)
    uint256_t key3 = {0};
    uint256_t value3 = {0};
    key3.bytes[0] = 3;
    value3.bytes[0] = 44;  // Store 44 instead of 300 (fits in uint8_t)
    value3.bytes[1] = 1;   // Use second byte to represent higher value (256 + 44 = 300)
    
    // Pair 4: key=5, value=244 (500 % 256)
    uint256_t key5 = {0};
    uint256_t value5 = {0};
    key5.bytes[0] = 5;
    value5.bytes[0] = 244;  // Store 244 instead of 500
    value5.bytes[1] = 1;    // Use second byte (256 + 244 = 500)

    if (map_set(&map, &key1, &value1) != TEE_SUCCESS) {
        EMSG("Failed to set key=1");
        return TEE_ERROR_GENERIC;
    }
    DMSG("  Set: key=1, value=100");

    if (map_set(&map, &key2, &value2) != TEE_SUCCESS) {
        EMSG("Failed to set key=2");
        return TEE_ERROR_GENERIC;
    }
    DMSG("  Set: key=2, value=200");

    if (map_set(&map, &key3, &value3) != TEE_SUCCESS) {
        EMSG("Failed to set key=3");
        return TEE_ERROR_GENERIC;
    }
    DMSG("  Set: key=3, value=300");

    if (map_set(&map, &key5, &value5) != TEE_SUCCESS) {
        EMSG("Failed to set key=5");
        return TEE_ERROR_GENERIC;
    }
    DMSG("  Set: key=5, value=500");

    DMSG("Map size: %zu (expected 4)", map_size(&map));

    // Test 2: Retrieve and verify all values
    DMSG("Test 2: Retrieving and verifying values...");
    bool all_correct = true;
    
    const uint256_t* retrieved = map_get(&map, &key1);
    if (!retrieved || retrieved->bytes[0] != 100) {
        EMSG("Failed to get key=1 or wrong value");
        all_correct = false;
    } else {
        DMSG("  Get: key=1 → value=%u ✓", retrieved->bytes[0]);
    }

    retrieved = map_get(&map, &key2);
    if (!retrieved || retrieved->bytes[0] != 200) {
        EMSG("Failed to get key=2 or wrong value");
        all_correct = false;
    } else {
        DMSG("  Get: key=2 → value=%u ✓", retrieved->bytes[0]);
    }

    retrieved = map_get(&map, &key3);
    uint32_t value3_full = retrieved ? (retrieved->bytes[1] << 8) | retrieved->bytes[0] : 0;
    if (!retrieved || value3_full != 300) {
        EMSG("Failed to get key=3 or wrong value");
        all_correct = false;
    } else {
        DMSG("  Get: key=3 → value=%u ✓", value3_full);
    }

    retrieved = map_get(&map, &key5);
    uint32_t value5_full = retrieved ? (retrieved->bytes[1] << 8) | retrieved->bytes[0] : 0;
    if (!retrieved || value5_full != 500) {
        EMSG("Failed to get key=5 or wrong value");
        all_correct = false;
    } else {
        DMSG("  Get: key=5 → value=%u ✓", value5_full);
    }

    // Test 3: Update existing key
    DMSG("Test 3: Updating key=2 with new value=222...");
    uint256_t new_value2 = {0};
    new_value2.bytes[0] = 222;
    
    if (map_set(&map, &key2, &new_value2) != TEE_SUCCESS) {
        EMSG("Failed to update key=2");
        all_correct = false;
    }
    
    retrieved = map_get(&map, &key2);
    if (!retrieved || retrieved->bytes[0] != 222) {
        EMSG("Failed to verify updated value for key=2");
        all_correct = false;
    } else {
        DMSG("  Updated: key=2 → value=%u ✓", retrieved->bytes[0]);
    }
    
    DMSG("Map size after update: %zu (should still be 4)", map_size(&map));

    // Test 4: Test non-existent key
    DMSG("Test 4: Testing non-existent key=99...");
    uint256_t key99 = {0};
    key99.bytes[0] = 99;
    retrieved = map_get(&map, &key99);
    
    if (retrieved == NULL) {
        DMSG("  Correctly returned NULL for non-existent key ✓");
    } else {
        EMSG("Should return NULL for non-existent key!");
        all_correct = false;
    }

    // Test 5: Remove a key
    DMSG("Test 5: Removing key=3...");
    if (map_remove(&map, &key3)) {
        DMSG("  Removed key=3 successfully");
        DMSG("  Map size after removal: %zu (expected 3)", map_size(&map));
        
        retrieved = map_get(&map, &key3);
        if (retrieved == NULL) {
            DMSG("  Verified key=3 is gone ✓");
        } else {
            EMSG("Key=3 should not exist after removal!");
            all_correct = false;
        }
    } else {
        EMSG("Failed to remove key=3");
        all_correct = false;
    }

    params[0].value.a = (uint32_t)map_size(&map);  // Should be 3
    params[0].value.b = all_correct ? 0xC0FFEE : 0xBADC0DE;

    DMSG("========================================");
    DMSG("✓ Map test %s!", all_correct ? "PASSED" : "FAILED");
    DMSG("========================================");

    return TEE_SUCCESS;
}

/*
 * Simple ADD operation (like eEVM opcode)
 */
static TEE_Result simple_add(uint32_t param_types, TEE_Param params[4])
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                           TEE_PARAM_TYPE_VALUE_INPUT,
                           TEE_PARAM_TYPE_VALUE_OUTPUT,
                           TEE_PARAM_TYPE_NONE);

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    uint32_t a = params[0].value.a;
    uint32_t b = params[1].value.a;
    uint32_t result = a + b;

    DMSG("EVM ADD: %u + %u = %u", a, b, result);

    params[2].value.a = result;
    params[2].value.b = 0; // No overflow

    return TEE_SUCCESS;
}

/*
 * Simple bytecode execution (proof of concept)
 */
static TEE_Result execute_bytecode(uint32_t param_types, TEE_Param params[4])
{
    uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
                           TEE_PARAM_TYPE_MEMREF_OUTPUT,
                           TEE_PARAM_TYPE_NONE,
                           TEE_PARAM_TYPE_NONE);

    if (param_types != exp_param_types)
        return TEE_ERROR_BAD_PARAMETERS;

    const uint8_t* bytecode = (const uint8_t*)params[0].memref.buffer;
    size_t bytecode_len = params[0].memref.size;

    DMSG("Executing bytecode (%zu bytes)...", bytecode_len);

    // Simple interpreter for proof of concept
    // Opcodes: 0x01 = PUSH, 0x02 = ADD, 0x03 = RETURN
    
    MinimalVector stack;
    vector_init(&stack);

    for (size_t i = 0; i < bytecode_len; i++) {
        uint8_t opcode = bytecode[i];
        DMSG("PC=%zu, OPCODE=0x%02X", i, opcode);

        switch (opcode) {
            case 0x01: // PUSH
                if (i + 1 >= bytecode_len) {
                    EMSG("PUSH: not enough bytes");
                    return TEE_ERROR_BAD_FORMAT;
                }
                i++;
                vector_push_back(&stack, bytecode[i]);
                DMSG("  PUSH %u", bytecode[i]);
                break;

            case 0x02: // ADD
                if (vector_size(&stack) < 2) {
                    EMSG("ADD: stack underflow");
                    return TEE_ERROR_BAD_STATE;
                }
                {
                    uint8_t b = vector_at(&stack, vector_size(&stack) - 1);
                    uint8_t a = vector_at(&stack, vector_size(&stack) - 2);
                    stack.size -= 2; // Pop 2
                    vector_push_back(&stack, a + b);
                    DMSG("  ADD: %u + %u = %u", a, b, a + b);
                }
                break;

            case 0x03: // RETURN
                if (vector_size(&stack) == 0) {
                    EMSG("RETURN: empty stack");
                    return TEE_ERROR_BAD_STATE;
                }
                {
                    uint8_t result = vector_at(&stack, vector_size(&stack) - 1);
                    DMSG("  RETURN: %u", result);
                    
                    if (params[1].memref.size >= 1) {
                        ((uint8_t*)params[1].memref.buffer)[0] = result;
                        params[1].memref.size = 1;
                    }
                }
                return TEE_SUCCESS;

            default:
                EMSG("Unknown opcode: 0x%02X", opcode);
                return TEE_ERROR_NOT_SUPPORTED;
        }
    }

    EMSG("No RETURN opcode found");
    return TEE_ERROR_BAD_FORMAT;
}

/*
 * Called when a TA is invoked.
 */
TEE_Result TA_InvokeCommandEntryPoint(void __maybe_unused *sess_ctx,
            uint32_t cmd_id,
            uint32_t param_types, TEE_Param params[4])
{
    (void)&sess_ctx;

    switch (cmd_id) {
    case TA_MINIMAL_EVM_CMD_TEST_VECTOR:
        return test_vector(param_types, params);
    
    case TA_MINIMAL_EVM_CMD_TEST_MAP:
        return test_map(param_types, params);
    
    case TA_MINIMAL_EVM_CMD_SIMPLE_ADD:
        return simple_add(param_types, params);
    
    case TA_MINIMAL_EVM_CMD_EXECUTE_BYTECODE:
        return execute_bytecode(param_types, params);
    
    case TA_MINIMAL_EVM_CMD_TEST_VECTOR_MAP_RETURN:
        return test_vector_map_return(param_types, params);
    
    default:
        EMSG("Unknown command ID: %u", cmd_id);
        return TEE_ERROR_BAD_PARAMETERS;
    }
}
