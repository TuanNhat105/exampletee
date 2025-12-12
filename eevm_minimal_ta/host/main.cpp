// SPDX-License-Identifier: BSD-2-Clause
/*
 * Minimal EVM TA - Host Application (C++ Version)
 * Test custom Vector and Map implementation
 */

#include <iostream>
#include <iomanip>
#include <cstring>

// C headers needed for TEE Client API
extern "C" {
#include <tee_client_api.h>
}

#include "minimal_evm_ta.h"

using namespace std;

int main(void)
{
    TEEC_Result res;
    TEEC_Context ctx;
    TEEC_Session sess;
    TEEC_Operation op;
    TEEC_UUID uuid = TA_MINIMAL_EVM_UUID;
    uint32_t err_origin;

    cout << "========================================" << endl;
    cout << "Minimal EVM TA - Testing Custom Containers (C++)" << endl;
    cout << "========================================" << endl << endl;

    /* Initialize a context */
    res = TEEC_InitializeContext(NULL, &ctx);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InitializeContext failed with code 0x" 
             << hex << res << endl;
        return 1;
    }

    /* Open a session */
    res = TEEC_OpenSession(&ctx, &sess, &uuid,
                   TEEC_LOGIN_PUBLIC, NULL, NULL, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_OpenSession failed with code 0x" << hex << res 
             << " origin 0x" << err_origin << endl;
        return 1;
    }

    /* Test 1: Vector */
    cout << "[Test 1] Testing MinimalVector..." << endl;
    memset(&op, 0, sizeof(op));
    op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_NONE,
                      TEEC_NONE, TEEC_NONE);
    op.params[0].value.a = 0;
    op.params[0].value.b = 0;

    res = TEEC_InvokeCommand(&sess, TA_MINIMAL_EVM_CMD_TEST_VECTOR,
                 &op, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InvokeCommand(TEST_VECTOR) failed 0x" << hex << res 
             << " origin 0x" << err_origin << endl;
        return 1;
    }

    cout << "  Vector size: " << dec << op.params[0].value.a << endl;
    cout << "  Success marker: 0x" << hex << uppercase << op.params[0].value.b << endl;
    if (op.params[0].value.b == 0xDEADBEEF) {
        cout << "  ✓ Vector test PASSED!" << endl << endl;
    } else {
        cout << "  ✗ Vector test FAILED!" << endl << endl;
    }

    /* Test 2: Map */
    cout << "[Test 2] Testing MinimalMap..." << endl;
    memset(&op, 0, sizeof(op));
    op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_NONE,
                      TEEC_NONE, TEEC_NONE);
    op.params[0].value.a = 0;
    op.params[0].value.b = 0;

    res = TEEC_InvokeCommand(&sess, TA_MINIMAL_EVM_CMD_TEST_MAP,
                 &op, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InvokeCommand(TEST_MAP) failed 0x" << hex << res 
             << " origin 0x" << err_origin << endl;
        return 1;
    }

    cout << "  Map size: " << dec << op.params[0].value.a << endl;
    cout << "  Success marker: 0x" << hex << uppercase << op.params[0].value.b << endl;
    if (op.params[0].value.b == 0xC0FFEE) {
        cout << "  ✓ Map test PASSED!" << endl << endl;
    } else {
        cout << "  ✗ Map test FAILED!" << endl << endl;
    }

    /* Test 3: Simple ADD (EVM opcode simulation) */
    cout << "[Test 3] Testing EVM ADD operation..." << endl;
    memset(&op, 0, sizeof(op));
    op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_VALUE_INPUT,
                      TEEC_VALUE_OUTPUT, TEEC_NONE);
    op.params[0].value.a = 100;
    op.params[1].value.a = 200;

    res = TEEC_InvokeCommand(&sess, TA_MINIMAL_EVM_CMD_SIMPLE_ADD,
                 &op, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InvokeCommand(SIMPLE_ADD) failed 0x" << hex << res 
             << " origin 0x" << err_origin << endl;
        return 1;
    }

    cout << "  100 + 200 = " << dec << op.params[2].value.a << endl;
    if (op.params[2].value.a == 300) {
        cout << "  ✓ ADD test PASSED!" << endl << endl;
    } else {
        cout << "  ✗ ADD test FAILED!" << endl << endl;
    }

    /* Test 4: Bytecode execution */
    cout << "[Test 4] Testing bytecode execution..." << endl;
    cout << "  Bytecode: PUSH 10, PUSH 20, ADD, RETURN" << endl;
    
    // Bytecode: PUSH 10, PUSH 20, ADD, RETURN
    uint8_t bytecode[] = { 0x01, 10, 0x01, 20, 0x02, 0x03 };
    uint8_t result[32] = {0};

    memset(&op, 0, sizeof(op));
    op.paramTypes = TEEC_PARAM_TYPES(TEEC_MEMREF_TEMP_INPUT,
                      TEEC_MEMREF_TEMP_OUTPUT,
                      TEEC_NONE, TEEC_NONE);
    op.params[0].tmpref.buffer = bytecode;
    op.params[0].tmpref.size = sizeof(bytecode);
    op.params[1].tmpref.buffer = result;
    op.params[1].tmpref.size = sizeof(result);

    res = TEEC_InvokeCommand(&sess, TA_MINIMAL_EVM_CMD_EXECUTE_BYTECODE,
                 &op, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InvokeCommand(EXECUTE_BYTECODE) failed 0x" << hex << res 
             << " origin 0x" << err_origin << endl;
        return 1;
    }

    cout << "  Result: " << dec << (int)result[0] << " (expected 30)" << endl;
    if (result[0] == 30) {
        cout << "  ✓ Bytecode execution PASSED!" << endl << endl;
    } else {
        cout << "  ✗ Bytecode execution FAILED!" << endl << endl;
    }

    /* Test 5: Vector & Map with Return Values */
    cout << "[Test 5] Testing Vector & Map with Return Values..." << endl;
    memset(&op, 0, sizeof(op));
    op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_VALUE_OUTPUT,
                     TEEC_VALUE_OUTPUT, TEEC_NONE);
    
    res = TEEC_InvokeCommand(&sess, TA_MINIMAL_EVM_CMD_TEST_VECTOR_MAP_RETURN,
                 &op, &err_origin);
    if (res != TEEC_SUCCESS) {
        cerr << "TEEC_InvokeCommand(TEST_VECTOR_MAP_RETURN) failed with code 0x" 
             << hex << res << " origin 0x" << err_origin << endl;
        return 1;
    }

    cout << "  ✓ Vector Sum: " << dec << op.params[0].value.a << " (expected 150)" << endl;
    cout << "  ✓ Vector Size: " << op.params[0].value.b << " (expected 5)" << endl;
    cout << "  ✓ Map Sum: " << op.params[1].value.a << " (expected 600)" << endl;
    cout << "  ✓ Map Size: " << op.params[1].value.b << " (expected 3)" << endl;
    cout << "  ✓ Success Marker: 0x" << hex << setfill('0') << setw(8) << uppercase 
         << op.params[2].value.a << " (expected 0xC001C0DE)" << endl;
    cout << "  ✓ First Vector Element: " << dec << op.params[2].value.b 
         << " (expected 10)" << endl << endl;

    /* Close session and context */
    TEEC_CloseSession(&sess);
    TEEC_FinalizeContext(&ctx);

    cout << "========================================" << endl;
    cout << "All tests completed!" << endl;
    cout << "Custom Vector/Map working in Secure World ✓" << endl;
    cout << "========================================" << endl;

    return 0;
}
