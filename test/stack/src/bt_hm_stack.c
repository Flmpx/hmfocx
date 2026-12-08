/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_stack.h"

#include <stdlib.h>
#include <stdint.h>

static void bt_oper_empty_fixed_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | BOUNDARY | OPER EMPTY STACK | CAPACITY: 64 TYPE: [INT]");
    

    hm_stack stack;
    int val = 10;

    /* fixed-size */
    int capacity = 64;

    /* peek */
    hm_stack_init(&stack, capacity, NULL);
    void* pointer = hm_stack_peek(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(pointer == NULL, "the peek top should be NULL when stack is empty", &fail_cnt, tag++);
    hm_stack_free(&stack);

    /* shrink */
    hm_stack_init(&stack, capacity, NULL);
    check_res(hm_stack_shrink(&stack) == hm_stack_ret_none, "shrink function should return none when stack is fixed-size", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_stack_free(&stack);

    
    /* shrink to fit */
    hm_stack_init(&stack, capacity, NULL);
    check_res(hm_stack_shrink_to_fit(&stack) == hm_stack_ret_none, "shrink function should return none when stack is fixed-size", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_stack_free(&stack);


    /* pop */
    hm_stack_init(&stack, capacity, NULL);
    pointer = hm_stack_pop(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(pointer == NULL, "the peek top should be NULL when stack is empty", &fail_cnt, tag++);
    hm_stack_free(&stack);

    /* push */
    hm_stack_init(&stack, capacity, NULL);
    hm_stack_push(&stack, &val);
    test_integrity(&stack, &fail_cnt, tag++, 1, false, capacity, NULL);
    check_res(*(int*)(stack.vals[0]) == val, "the val in stack is wrong when push val in a empty stack", &fail_cnt, tag++);
    hm_stack_free(&stack);

    /* clear */
    hm_stack_init(&stack, capacity, NULL);
    hm_stack_clear(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_stack_free(&stack);
    
    /* free */
    hm_stack_init(&stack, capacity, NULL);
    hm_stack_free(&stack);

    
    print_end("STACK(FIXED) | BOUNDARY | OPER EMPTY STACK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_oper_empty_dynamic_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | BOUNDARY | OPER EMPTY STACK | CAPACITY: 64 TYPE: [INT]");
    

    hm_stack stack;
    int val = 10;
    
    /* dynamic-grow */
    int start_capacity = 64;

    /* peek */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    void* pointer = hm_stack_peek(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, NULL);
    check_res(pointer == NULL, "the peek top should be NULL when stack is empty", &fail_cnt, tag++);
    hm_stack_free(&stack);

    /* pop */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    pointer = hm_stack_pop(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, NULL);
    check_res(pointer == NULL, "the peek top should be NULL when stack is empty", &fail_cnt, tag++);
    hm_stack_free(&stack);
    
    /* push */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    hm_stack_push(&stack, &val);
    test_integrity(&stack, &fail_cnt, tag++, 1, true, start_capacity, NULL);
    check_res(*(int*)(stack.vals[0]) == val, "the val in stack is wrong when push val in a empty stack", &fail_cnt, tag++);
    hm_stack_free(&stack);
    
    /* clear */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    hm_stack_clear(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, NULL);
    hm_stack_free(&stack);
    
    /* free */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    hm_stack_free(&stack);
    
    /* shrink */
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    check_res(hm_stack_shrink(&stack) == hm_stack_ret_suc, "shrink should return suc when stack is empty", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, NULL);
    hm_stack_free(&stack);

    
    hm_stack_init_dynamic_grow(&stack, start_capacity, NULL);
    check_res(hm_stack_shrink_to_fit(&stack) == hm_stack_ret_suc, "shrink tof it should return suc when stack is empty and dynamic-grow", &fail_cnt, tag++);
    check_res(stack.capacity == 0, "the capapcity of stack of stack should be 0 when shrink to fit on empty and dyanmic-grow stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, 0, NULL);
    hm_stack_free(&stack);
    
    print_end("STACK(DYNAMIC) | BOUNDARY | OPER EMPTY STACK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void bt_oper_full_fixed_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | BOUNDARY | OPER FULL STACK | CAPACITY: 64 TYPE: [INT]");


    hm_stack stack;
    int capacity = 64;
    hm_stack_init(&stack, capacity, free);
    /* push to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);
    }

    /* push  */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_stack_ret ret = hm_stack_push(&stack, val);
    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(ret == hm_stack_ret_full, "push function should return full when fixed-size stack is full", &fail_cnt, tag++);

    int* top = hm_stack_peek(&stack);
    check_res(*top != -1, "the peek val is wrong after push a val in a full and fixed-size stack", &fail_cnt, tag++);
    
    if (ret == hm_stack_ret_full) {
        free(val);
    }

    check_res(hm_stack_shrink(&stack) == hm_stack_ret_none, "shrink function should return none when when stack is full", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);

    hm_stack_free(&stack);
    
    
    print_end("STACK(FIXED) | BOUNDARY | OPER FULL STACK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_full_dynamic_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | BOUNDARY | OPER FULL STACK | CAPACITY: 64 TYPE: [INT]");
    

    hm_stack stack;
    int start_capacity = 64;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);
    /* push to full */
    for (int i = 0; i < start_capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);
    }

    check_res(hm_stack_shrink(&stack) == hm_stack_ret_none, "shrink function should return none when when stack is full", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, start_capacity, true, start_capacity, free);
    
    /* push  */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_stack_ret ret = hm_stack_push(&stack, val);
    test_integrity(&stack, &fail_cnt, tag++, start_capacity + 1, true, start_capacity, free);
    check_res(ret == hm_stack_ret_suc, "push function should return suc when dynamic stack is full", &fail_cnt, tag++);
    
    val = hm_stack_peek(&stack);
    check_res(*val == -1, "the peek val is wrong after push a val in a full and dynamic stack", &fail_cnt, tag++);


    hm_stack_free(&stack);
    
    
    print_end("STACK(DYNAMIC) | BOUNDARY | OPER FULL STACK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void bt_oper_no_capacity_fixed_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIEXE) | BOUNDARY | NO CAPACITY STACK OPER | TYPE: [INT]");


    hm_stack stack;
    int capacity = 0;

    /* push */
    hm_stack_init(&stack, capacity, free);
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_stack_ret ret = hm_stack_push(&stack, val);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    check_res(ret == hm_stack_ret_full, "it should return full when push a val in 0-capacity and fixed-sizestack", &fail_cnt, tag++);
    if (ret == hm_stack_ret_full) {
        free(val);
    }
    hm_stack_free(&stack);
    
    /* peek */
    hm_stack_init(&stack, capacity, free);
    check_res(hm_stack_peek(&stack) == NULL, "the peek val should be NULL in a 0-capacity and fixed-sizestack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    hm_stack_free(&stack);
    
    /* push */
    hm_stack_init(&stack, capacity, free);
    check_res(hm_stack_pop(&stack) == NULL, "the pop val should be NULL in a 0-capacity and fixed-sizestack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    hm_stack_free(&stack);
    
    /* clear */
    hm_stack_init(&stack, capacity, free);
    hm_stack_clear(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    hm_stack_free(&stack);
    
    /* free */
    hm_stack_init(&stack, capacity, free);
    hm_stack_free(&stack);
    
    /* shrink */
    hm_stack_init(&stack, capacity, free);
    check_res(hm_stack_shrink(&stack) == hm_stack_ret_none, "shrink function should return none in a 0-capacity and fixed-size stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    hm_stack_free(&stack);
    
    /* shrink to fit */
    hm_stack_init(&stack, capacity, free);
    check_res(hm_stack_shrink_to_fit(&stack) == hm_stack_ret_none, "shrink to fit function should return none in a 0-capacity and fixed-size stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);
    hm_stack_free(&stack);

    
    print_end("STACK(FIEXE) | BOUNDARY | NO CAPACITY STACK OPER | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void bt_oper_no_capacity_dynamic_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | BOUNDARY | NO CAPACITY STACK OPER | TYPE: [INT]");


    hm_stack stack;
    int capacity = 0;

    /* push */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_stack_ret ret = hm_stack_push(&stack, val);
    test_integrity(&stack, &fail_cnt, tag++, 1, true, capacity, free);
    check_res(ret == hm_stack_ret_suc, "it should return suc when push a val in 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    hm_stack_free(&stack);

    /* peek */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    int* pointer = hm_stack_peek(&stack);
    check_res(pointer == NULL, "the peek val is wrong in 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);
    hm_stack_free(&stack);
    
    /* pop */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    pointer = hm_stack_pop(&stack);
    check_res(pointer == NULL, "the pop val is wrong in 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);
    hm_stack_free(&stack);
    
    /* clear */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    hm_stack_clear(&stack);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);
    hm_stack_free(&stack);
    
    /* free */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    hm_stack_free(&stack);
    
    /* shrink */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    check_res(hm_stack_shrink(&stack) == hm_stack_ret_none, "shrink function should return none in a 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);
    hm_stack_free(&stack);
    
    /* shrink to fit */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    check_res(hm_stack_shrink_to_fit(&stack) == hm_stack_ret_suc, "shrink to fit function should return suc in a 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    check_res(stack.capacity == 0, "the capacity should be 0 when shrink to fit on 0-capacity and dynamic-grow stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);
    hm_stack_free(&stack);

    
    
    print_end("STACK(DYNAMIC) | BOUNDARY | NO CAPACITY STACK OPER | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_init_big_capacity_fixed_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIEXE) | BOUNDARY | INIT BIG CAPACITY STACK | TYPE: [INT]");
    

    hm_stack stack;
    hm_stack_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity staack should return error", capacity);
        ret = hm_stack_init(&stack, capacity, free);
        check_res(ret == hm_stack_ret_error, info, &fail_cnt, tag++);
    }
    
    
    print_end("STACK(FIEXE) | BOUNDARY | INIT BIG CAPACITY STACK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_init_big_capacity_dynamic_stack() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY STACK | TYPE: [INT]");
    

    hm_stack stack;
    hm_stack_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity stack should return error", capacity);
        ret = hm_stack_init_dynamic_grow(&stack, capacity, free);
        check_res(ret == hm_stack_ret_error, info, &fail_cnt, tag++);
    }

    
    print_end("STACK(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY STACK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


void boundary_test() {
    bt_oper_empty_fixed_stack();         
    bt_oper_empty_dynamic_stack();       
    
    bt_oper_full_fixed_stack();          
    bt_oper_full_dynamic_stack();        
    
    bt_oper_no_capacity_fixed_stack();   
    bt_oper_no_capacity_dynamic_stack(); 
    
    bt_init_big_capacity_fixed_stack();  
    bt_init_big_capacity_dynamic_stack();
}