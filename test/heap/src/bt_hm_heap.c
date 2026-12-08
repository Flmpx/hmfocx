/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_heap.h"

#include <stdlib.h>
#include <stdint.h>

static void bt_oper_empty_fixed_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | BOUNDARY | OPER EMPTY HEAP | CAPACITY: 64");
    hm_heap heap;
    int capacity = 64;
    
    /* peek */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_peek(&heap) == NULL, "the peek val should be NULL when heap is empty", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* shrink */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_shrink(&heap) == hm_heap_ret_none, "shrink function should return none when heap is dynamic-grow", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* shrink to fit */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_shrink_to_fit(&heap) == hm_heap_ret_none, "shrink to fit on a fixed-size heap should return none", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* extract */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_extract(&heap) == NULL, "the extract val should be NULL when heap is empty", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* insert */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    int val = 10;
    hm_heap_insert(&heap, &val);
    test_integrity(&heap, &fail_cnt, tag++, 1, false, capacity, NULL, cmp_int_up);
    int* pointer = hm_heap_peek(&heap);
    check_res(pointer, "the peek val shouldn't be NULL after insert a val in the empty heap", &fail_cnt, tag++);
    if (pointer) {
        check_res(*pointer == val, "the peek val is wrong after insert a val in the empty heap", &fail_cnt, tag++);
    }
    hm_heap_free(&heap);
    
    /* build */
    void** vals = (void**)malloc(sizeof(void*) * capacity);
    hm_heap_build(&heap, vals, 0, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* rebuild */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    hm_heap_rebuild(&heap, cmp_int_down);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_down);
    hm_heap_free(&heap);
    
    /* clear */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    
    /* free */
    hm_heap_free(&heap);


    print_end("HEAP(FIXED) | BOUNDARY | OPER EMPTY HEAP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_empty_dynamic_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | BOUNDARY | OPER EMPTY HEAP | CAPACITY: 64");

    hm_heap heap;
    int capacity = 64;
    
    
    /* peek */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_peek(&heap) == NULL, "the peek val should be NULL when heap is empty", &fail_cnt, tag++);    
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* extract */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_extract(&heap) == NULL, "the extract val should be NULL when heap is empty", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* insert */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    int val = 10;
    hm_heap_insert(&heap, &val);
    test_integrity(&heap, &fail_cnt, tag++, 1, true, capacity, NULL, cmp_int_up);
    int* pointer = hm_heap_peek(&heap);
    check_res(pointer, "the peek val shouldn't be NULL after insert a val in the empty heap", &fail_cnt, tag++);
    if (pointer) {
        check_res(*pointer == val, "the peek val is wrong after insert a val in the empty heap", &fail_cnt, tag++);
    }
    hm_heap_free(&heap);
    
    /* build */
    void** vals = (void**)malloc(sizeof(void*) * capacity);
    hm_heap_build_dynamic_grow(&heap, vals, 0, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* rebuild */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_rebuild(&heap, cmp_int_down);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_down);
    hm_heap_free(&heap);
    
    
    /* clear */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    
    
    
    /* free */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);

    /* shrink */
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    check_res(hm_heap_shrink(&heap) == hm_heap_ret_suc, "shrink should return suc when heap is empty", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, free, cmp_int_up);
    hm_heap_free(&heap);

    /* shrink to fit */
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    check_res(hm_heap_shrink_to_fit(&heap) == hm_heap_ret_suc, "shrink to fit should return suc when heap is dynamic-grow", &fail_cnt, tag++);
    check_res(heap.capacity == 0, "the capacity of heap should be 0 when shrink to fit on empty and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, 0, free, cmp_int_up);
    hm_heap_free(&heap);

    print_end("HEAP(DYNAMIC) | BOUNDARY | OPER EMPTY HEAP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_full_fixed_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | BOUNDARY | OPER FULL HEAP | CAPACITY: 64");

    hm_heap heap;
    int capacity = 64;
    hm_heap_init(&heap, capacity, free, cmp_int_up);

    /* insert to full */

    int seed = 10000;
    srand(seed);
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }

    /* insert a val */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_heap_ret ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);
    check_res(ret == hm_heap_ret_full, "insert function should return full when insert a val in a fixed-size and full heap", &fail_cnt, tag++);

    void** vals = heap.vals;
    int cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 0, "the insert val shouldn't existed in heap after insert a val in fixed-size and full heap", &fail_cnt, tag++);
    
    if (ret == hm_heap_ret_full) {
        free(val);
    }

    hm_heap_free(&heap);
    
    srand(seed);

    /* build */
    vals = (void**)malloc(capacity * sizeof(void*));
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        vals[i] = v;       
    }

    hm_heap_build(&heap, vals, capacity, capacity, free, cmp_int_up);

    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);

    /* insert a val */
    val = (int*)malloc(sizeof(int));
    *val = -1;
    ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);
    check_res(ret == hm_heap_ret_full, "insert function should return full when insert a val in a fixed-size and full `build` heap", &fail_cnt, tag++);

    vals = heap.vals;
    cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 0, "the insert val shouldn't existed in heap after insert a val in fixed-size and full `build` heap", &fail_cnt, tag++);
    
    if (ret == hm_heap_ret_full) {
        free(val);
    }

    hm_heap_free(&heap);

    /* rebuild */

    hm_heap_init(&heap, capacity, free, cmp_int_up);
    /* insert to full */

    srand(seed);
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }

    hm_heap_rebuild(&heap, cmp_int_down);
    
    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_down);

    /* insert a val */
    val = (int*)malloc(sizeof(int));
    *val = -1;
    ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_down);
    check_res(ret == hm_heap_ret_full, "insert function should return full when insert a val in a fixed-size and full `rebuild` heap", &fail_cnt, tag++);

    vals = heap.vals;
    cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 0, "the insert val shouldn't existed in heap after insert a val in fixed-size and full `rebuild` heap", &fail_cnt, tag++);
    
    if (ret == hm_heap_ret_full) {
        free(val);
    }


    /* shrink */

    check_res(hm_heap_shrink(&heap) == hm_heap_ret_none, "shrink function should return none when when heap is full", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_down);


    hm_heap_free(&heap);

    print_end("HEAP(FIXED) | BOUNDARY | OPER FULL HEAP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_oper_full_dynamic_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | BOUNDARY | OPER FULL HEAP | CAPACITY: 64");
    
    hm_heap heap;
    int capacity = 4;
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    
    /* insert to full */
    
    int seed = 10000;
    srand(seed);
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }
    
    /* insert a val */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_heap_ret ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, free, cmp_int_up);
    check_res(ret == hm_heap_ret_suc, "insert function should return suc when insert a val in a fixed-size and full heap", &fail_cnt, tag++);
    
    void** vals = heap.vals;
    int cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 1, "the insert val should(only one) existed in heap after insert a val in dynamic-grow and full heap", &fail_cnt, tag++);
    

    
    hm_heap_free(&heap);
    
    
    /* build */
    srand(seed);
    vals = (void**)malloc(capacity * sizeof(void*));
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        vals[i] = v;       
    }
    
    hm_heap_build_dynamic_grow(&heap, vals, capacity, capacity, free, cmp_int_up);
    
    test_integrity(&heap, &fail_cnt, tag++, capacity, true, capacity, free, cmp_int_up);
    
    /* insert a val */
    val = (int*)malloc(sizeof(int));
    *val = -1;
    ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, free, cmp_int_up);
    check_res(ret == hm_heap_ret_suc, "insert function should return full when insert a val in a dynamic-grow and full `build` heap", &fail_cnt, tag++);
    
    vals = heap.vals;
    cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 1, "the insert val should(only one) existed in heap after insert a val in dynamic-grow and full `build` heap", &fail_cnt, tag++);
    
    hm_heap_free(&heap);
    
    /* rebuild */
    
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    /* insert to full */
    
    srand(seed);
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }
    
    hm_heap_rebuild(&heap, cmp_int_down);
    
    test_integrity(&heap, &fail_cnt, tag++, capacity, true, capacity, free, cmp_int_down);
    
    /* insert a val */
    val = (int*)malloc(sizeof(int));
    *val = -1;
    ret = hm_heap_insert(&heap, val);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, free, cmp_int_down);
    check_res(ret == hm_heap_ret_suc, "insert function should return full when insert a val in a dynamic-grow and full `rebuild` heap", &fail_cnt, tag++);
    
    vals = heap.vals;
    cnt = 0;
    for (int i = 0; i < heap.capacity; i++) {
        int* v = vals[i];
        if (v == val) {
            cnt++;
        } 
    }

    check_res(cnt == 1, "the insert val should(only one) existed in heap after insert a val in dynamic-grow and full `rebuild` heap", &fail_cnt, tag++);
    
    hm_heap_free(&heap);


    /* shrink */

    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    /* insert */
    srand(seed);
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }

    check_res(hm_heap_shrink(&heap) == hm_heap_ret_none, "shrink function should return none when when heap is full", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, capacity, true, capacity, free, cmp_int_up);
    hm_heap_free(&heap);
    
    print_end("HEAP(DYNAMIC) | BOUNDARY | OPER FULL HEAP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_oper_no_capacity_fixed_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | BOUNDARY | NO CAPACITY HEAP OPER | CAPACITY: 0");

    hm_heap heap;
    int capacity = 0;
    
    
    /* insert */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    int val = -1;
    check_res(hm_heap_insert(&heap, &val) == hm_heap_ret_full, "it insert function should return full when insert a val in 0-capacity and fixed-size heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* peek */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_peek(&heap) == NULL, "the peek val should be NULL in 0-capacity and fixed-size heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* extract */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_extract(&heap) == NULL, "the extract val should be NULL in 0-capacity and fixed-size heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* clear */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* free */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* build */
    hm_heap_build(&heap, NULL, 0, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* rebuild */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    hm_heap_rebuild(&heap, cmp_int_down);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_down);
    hm_heap_free(&heap);
    
    /* shrink */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_shrink(&heap) == hm_heap_ret_none, "shrink function should return none in a 0-capacity and fixed-size heap", &fail_cnt, tag++);;
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);

    /* shrink to fit */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_shrink_to_fit(&heap) == hm_heap_ret_none, "shrink to fit on 0-capacity and fixed-size heap should return none", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);


    print_end("HEAP(FIXED) | BOUNDARY | NO CAPACITY HEAP OPER | CAPACITY: 0", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_oper_no_capacity_dynamic_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | BOUNDARY | NO CAPACITY HEAP OPER | CAPACITY: 0");

    hm_heap heap;
    int capacity = 0;
    
    
    
    /* peek */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_peek(&heap) == NULL, "the peek val should be NULL in 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* extract */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_extract(&heap) == NULL, "the extract val should be NULL in 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* insert */
    int val = -1;
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    check_res(hm_heap_insert(&heap, &val) == hm_heap_ret_suc, "it insert function should return suc when insert a val in 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, NULL, cmp_int_up);
    void** vals = heap.vals;
    int* v = (int*)vals[0];
    check_res(v == &val, "the val is wrong when insert a val in a 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    hm_heap_free(&heap);
    
    
    /* clear */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    /* free */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_free(&heap);
    
    
    /* build */
    hm_heap_build_dynamic_grow(&heap, NULL, 0, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    check_res(hm_heap_insert(&heap, &val) == hm_heap_ret_suc, "it insert function should return suc when insert a val in 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, NULL, cmp_int_up);
    vals = heap.vals;
    v = (int*)vals[0];
    check_res(v == &val, "the val is wrong when insert a val in a 0-capacity and dynamic-grow `build` heap", &fail_cnt, tag++);
    hm_heap_free(&heap);

    /* rebuild */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    hm_heap_rebuild(&heap, cmp_int_down);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_down);
    check_res(hm_heap_insert(&heap, &val) == hm_heap_ret_suc, "it insert function should return suc when insert a val in 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, capacity + 1, true, capacity, NULL, cmp_int_down);
    vals = heap.vals;
    v = (int*)vals[0];
    check_res(v == &val, "the val is wrong when insert a val in a 0-capacity and dynamic-grow `rebuild` heap", &fail_cnt, tag++);
    hm_heap_free(&heap);

    /* shrink */
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    check_res(hm_heap_shrink(&heap) == hm_heap_ret_none, "shrink function should return none in a 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, free, cmp_int_up);
    hm_heap_free(&heap);

    /* shrink to fit */
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    check_res(hm_heap_shrink_to_fit(&heap) == hm_heap_ret_suc, "shrink to fit on 0-capacity and dynamic-grow heap should return suc", &fail_cnt, tag++);
    check_res(heap.capacity == 0, "the capacity should be 0 when shrink to fit on 0-capacity and dynamic-grow heap", &fail_cnt, tag++);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, free, cmp_int_up);
    hm_heap_free(&heap);

    print_end("HEAP(DYNAMIC) | BOUNDARY | NO CAPACITY HEAP OPER | CAPACITY: 0", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_init_big_capacity_fixed_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | BOUNDARY | INIT BIG CAPACITY HEAP");

    hm_heap heap;
    hm_heap_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity heap should return error", capacity);
        ret = hm_heap_init(&heap, capacity, free, cmp_int_up);
        check_res(ret == hm_heap_ret_error, info, &fail_cnt, tag++);
    }
    

    print_end("HEAP(FIXED) | BOUNDARY | INIT BIG CAPACITY HEAP", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_init_big_capacity_dynamic_heap() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY HEAP");
    
    hm_heap heap;
    hm_heap_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity heap should return error", capacity);
        ret = hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
        check_res(ret == hm_heap_ret_error, info, &fail_cnt, tag++);
    }
    
    
    print_end("HEAP(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY HEAP", fail_cnt);
    HM_TEST_COUNTER

}


void boundary_test() {
    bt_oper_empty_fixed_heap();         
    bt_oper_empty_dynamic_heap();       
    
    bt_oper_full_fixed_heap();          
    bt_oper_full_dynamic_heap();        
    
    bt_oper_no_capacity_fixed_heap();   
    bt_oper_no_capacity_dynamic_heap(); 
    
    bt_init_big_capacity_fixed_heap();  
    bt_init_big_capacity_dynamic_heap();
}
