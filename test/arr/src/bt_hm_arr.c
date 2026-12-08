/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_arr.h"

#include <stdlib.h>
#include <stdint.h>

static void bt_oper_empty_fixed_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | BOUNDARY | OPER EMPTY ARR | CAPACITY: 64");

   
    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, NULL);
    
    /* get */
    check_res(hm_arr_get(&arr, 0) == NULL, "get on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_get(&arr, 100) == NULL, "get with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* get pointer */
    check_res(hm_arr_get_pointer(&arr, 0) == NULL, "get_pointer on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 100) == NULL, "get_pointer with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* del head */
    check_res(hm_arr_del_head(&arr) == hm_arr_ret_none, "del head on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* del tail */
    check_res(hm_arr_del_tail(&arr) == hm_arr_ret_none, "del tail on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* dels */
    check_res(hm_arr_del(&arr, 0) == hm_arr_ret_none, "del on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_del(&arr, 100) == hm_arr_ret_none, "del with a large index on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* pop */
    check_res(hm_arr_pop(&arr, 0) == NULL, "pop on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_pop(&arr, 100) == NULL, "pop with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* shrink */
    check_res(hm_arr_shrink(&arr) == hm_arr_ret_none, "shrink on empty and fixed-size arr should return none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* shrink to fit */
    check_res(hm_arr_shrink_to_fit(&arr) == hm_arr_ret_none, "shrink to fit on empty and fixed-size arr should return none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);

    /* sort */
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);

    /* clear */
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    /* free */
    hm_arr_free(&arr);
    
    
    
    int v = -1;
    hm_arr_init(&arr, capacity, NULL);
    
    /* insert head */
    check_res(hm_arr_insert_head(&arr, &v) == hm_arr_ret_suc, "insert head on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, false, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset head in empty arr", &fail_cnt, tag++);
    hm_arr_clear(&arr);
    
    
    /* insert head */
    check_res(hm_arr_insert_tail(&arr, &v) == hm_arr_ret_suc, "insert tail on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, false, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset tail in empty arr", &fail_cnt, tag++);
    hm_arr_clear(&arr);
    
    /* insert */
    check_res(hm_arr_insert(&arr, &v, 100) == hm_arr_ret_warn, "insert with a big index on empty arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, &v, 0) == hm_arr_ret_suc, "insert at 0 index on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, false, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset index in empty arr", &fail_cnt, tag++);
    hm_arr_clear(&arr);
    
    hm_arr_free(&arr);

    print_end("ARR(FIXED) | BOUNDARY | OPER EMPTY ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_oper_empty_dynamic_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | BOUNDARY | OPER EMPTY ARR | CAPACITY: 64");

   
    int capacity = 64;
    hm_arr arr;
    
    /* get */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == NULL, "get on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 100) == NULL, "get with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* get pointer */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 0) == NULL, "get_pointer on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 100) == NULL, "get_pointer with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del_head(&arr) == hm_arr_ret_none, "del head on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del tail */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del_tail(&arr) == hm_arr_ret_none, "del tail on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del(&arr, 0) == hm_arr_ret_none, "del on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_del(&arr, 100) == hm_arr_ret_none, "del with a large index on empty arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* pop */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_pop(&arr, 0) == NULL, "pop on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_pop(&arr, 100) == NULL, "pop with a large index on empty arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* shrink */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_shrink(&arr) == hm_arr_ret_suc, "shrink on empty and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);

    /* shrink to fit */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_shrink_to_fit(&arr) == hm_arr_ret_suc, "shrink to fit on empty and dynamic-grow arr should return suc", &fail_cnt, tag++);
    check_res(arr.capacity == 0, "the capacity of arr should be 0 when shrink to fit on empty and dynamic-grow arr", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, 0, NULL);
    hm_arr_free(&arr);

    /* sort */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, 0, NULL);
    hm_arr_free(&arr);

    /* clear */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* free */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_free(&arr);
    
    
    
    int v = -1;
    
    /* insert head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert_head(&arr, &v) == hm_arr_ret_suc, "insert head on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset head in empty arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    
    /* insert head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert_tail(&arr, &v) == hm_arr_ret_suc, "insert tail on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset tail in empty arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    /* insert */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert(&arr, &v, 100) == hm_arr_ret_warn, "insert with a big index on empty arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, &v, 0) == hm_arr_ret_suc, "insert at 0 index on empty arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset index in empty arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    
    print_end("ARR(DYNAMIC) | BOUNDARY | OPER EMPTY ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_oper_full_fixed_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | BOUNDARY | OPER FULL ARR | CAPACITY: 64");

   
    int capacity = 64;
    hm_arr arr;
    int* val;
    int cnt, s;
    
    /**
     *  insert a val at head
     * 
     */
    hm_arr_init(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert_head(&arr, val) == hm_arr_ret_full, "insert head on a full and fixed-size arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 0, "the val shouldn't existed in arr when insert this val in a full and fixed-size arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    free(val);


    /**
     *  insert a val at tail
     * 
     */
    hm_arr_init(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert_tail(&arr, val) == hm_arr_ret_full, "insert tail on a full and fixed-size arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 0, "the val shouldn't existed in arr when insert this val in a full and fixed-size arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    free(val);



    /**
     *  insert a val at index
     * 
     */
    hm_arr_init(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert(&arr, val, 3 * capacity) == hm_arr_ret_warn, "insert with a large index on a full and fixed-size arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, val, capacity / 2) == hm_arr_ret_full, "insert on a full and fixed-size arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 0, "the val shouldn't existed in arr when insert this val in a full and fixed-size arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    free(val);

    
    print_end("ARR(FIXED) | BOUNDARY | OPER FULL ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_oper_full_dynamic_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | BOUNDARY | OPER FULL ARR | CAPACITY: 64");

   
    int capacity = 64;
    hm_arr arr;
    int* val;
    int cnt, s;
    
    /**
     *  insert a val at head
     * 
     */
    hm_arr_init_dynamic_grow(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert_head(&arr, val) == hm_arr_ret_suc, "insert head on a full and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity + 1, true, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 1, "the val shouldn existed in arr when insert this val in a full and dynamic arr", &fail_cnt, tag++);
    hm_arr_free(&arr);


    /**
     *  insert a val at tail
     * 
     */
    hm_arr_init_dynamic_grow(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert_tail(&arr, val) == hm_arr_ret_suc, "insert tail on a full and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity + 1, true, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 1, "the val shouldn existed in arr when insert this val in a full and dynamic-grow arr", &fail_cnt, tag++);
    hm_arr_free(&arr);



    /**
     *  insert a val at index
     * 
     */
    hm_arr_init_dynamic_grow(&arr, capacity, free);
    /* insert to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    val = (int*)malloc(sizeof(int));
    *val = -1;
    
    check_res(hm_arr_insert(&arr, val, 3 * capacity) == hm_arr_ret_warn, "insert with a large index on a full and dynamic-grow arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, val, capacity / 2) == hm_arr_ret_suc, "insert on a full and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity + 1, true, capacity, free);
    /* verify */
    cnt = 0;
    s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == val) {
            cnt++;
        }
    }
    check_res(cnt == 1, "the val should existed in arr when insert this val in a full and dynamic-grow arr", &fail_cnt, tag++);
    hm_arr_free(&arr);

    
    print_end("ARR(DYNAMIC) | BOUNDARY | OPER FULL ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_oper_no_capacity_fixed_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | BOUNDARY | OPER NO CAPACITY ARR | CAPACITY: 64");

   
    int capacity = 0;
    hm_arr arr;
    
    /* get */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == NULL, "get on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_get(&arr, 100) == NULL, "get with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* get pointer */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 0) == NULL, "get_pointer on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 100) == NULL, "get_pointer with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del head */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_del_head(&arr) == hm_arr_ret_none, "del head on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del tail */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_del_tail(&arr) == hm_arr_ret_none, "del tail on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_del(&arr, 0) == hm_arr_ret_none, "del on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_del(&arr, 100) == hm_arr_ret_none, "del with a large index on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* pop */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_pop(&arr, 0) == NULL, "pop on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(hm_arr_pop(&arr, 100) == NULL, "pop with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* shrink */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_shrink(&arr) == hm_arr_ret_none, "shrink on 0-capacity and fixed-size arr should return none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);

    /* shrink to fit */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_shrink_to_fit(&arr) == hm_arr_ret_none, "shrink to fit on 0-capacity and fixed-size arr should return none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);

    /* sort */
    hm_arr_init(&arr, capacity, NULL);
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* clear */
    hm_arr_init(&arr, capacity, NULL);
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* free */
    hm_arr_init(&arr, capacity, NULL);
    hm_arr_free(&arr);
    
    
    
    int v = -1;
    
    /* insert head */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_insert_head(&arr, &v) == hm_arr_ret_full, "insert head on 0-capacity arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    
    /* insert head */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_insert_tail(&arr, &v) == hm_arr_ret_full, "insert tail on 0-capacity arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    
    /* insert */
    hm_arr_init(&arr, capacity, NULL);
    check_res(hm_arr_insert(&arr, &v, 100) == hm_arr_ret_warn, "insert with a big index on 0-capacity arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, &v, 0) == hm_arr_ret_full, "insert at 0 index on 0-capacity arr should return full", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_arr_free(&arr);
    

    print_end("ARR(FIXED) | BOUNDARY | OPER NO CAPACITY ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_oper_no_capacity_dynamic_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | BOUNDARY | OPER NO CAPACITY ARR | CAPACITY: 64");

   
    int capacity = 0;
    hm_arr arr;
    
    /* get */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == NULL, "get on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 100) == NULL, "get with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* get pointer */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 0) == NULL, "get_pointer on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_get_pointer(&arr, 100) == NULL, "get_pointer with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del_head(&arr) == hm_arr_ret_none, "del head on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del tail */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del_tail(&arr) == hm_arr_ret_none, "del tail on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* del */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_del(&arr, 0) == hm_arr_ret_none, "del on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_del(&arr, 100) == hm_arr_ret_none, "del with a large index on 0-capacity arr should reutrn none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* pop */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_pop(&arr, 0) == NULL, "pop on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(hm_arr_pop(&arr, 100) == NULL, "pop with a large index on 0-capacity arr should return NULL", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* shrink */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_shrink(&arr) == hm_arr_ret_none, "shrink on 0-capacity and dynamic-grow arr should return none", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);

    /* shrink to fit */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_shrink_to_fit(&arr) == hm_arr_ret_suc, "shrink to fit on 0-capacity and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);

    /* sort */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* clear */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_arr_free(&arr);
    
    /* free */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    hm_arr_free(&arr);
    
    
    
    int v = -1;
    
    /* insert head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert_head(&arr, &v) == hm_arr_ret_suc, "insert head on 0-capacity and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset head in 0-capacity and dynamic-grow arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    
    /* insert head */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert_tail(&arr, &v) == hm_arr_ret_suc, "insert tail on 0-capacity and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset tail in 0-capacity and dynamic-grow arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    /* insert */
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    check_res(hm_arr_insert(&arr, &v, 100) == hm_arr_ret_warn, "insert with a big index on 0-capacity and dynamic-grow arr should return warn", &fail_cnt, tag++);
    check_res(hm_arr_insert(&arr, &v, 0) == hm_arr_ret_suc, "insert at 0 index on 0-capacity and dynamic-grow arr should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(hm_arr_get(&arr, 0) == &v, "val is wrong when inset index in 0-capacity and dynamic-grow arr", &fail_cnt, tag++);
    hm_arr_free(&arr);
    
    print_end("ARR(DYNAMIC) | BOUNDARY | OPER NO CAPACITY ARR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_init_big_capacity_fixed_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | BOUNDARY | INIT BIG CAPACITY ARR");

    hm_arr arr;
    hm_arr_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity arr should return error", capacity);
        ret = hm_arr_init(&arr, capacity, free);
        check_res(ret == hm_arr_ret_error, info, &fail_cnt, tag++);
    }
    

    print_end("ARR(FIXED) | BOUNDARY | INIT BIG CAPACITY ARR", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_init_big_capacity_dynamic_arr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY ARR");
    
    hm_arr arr;
    hm_arr_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity arr should return error", capacity);
        ret = hm_arr_init_dynamic_grow(&arr, capacity, free);
        check_res(ret == hm_arr_ret_error, info, &fail_cnt, tag++);
    }
    
    
    print_end("ARR(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY ARR", fail_cnt);
    HM_TEST_COUNTER

}


void boundary_test() {
    bt_oper_empty_fixed_arr();         
    bt_oper_empty_dynamic_arr();       
    
    bt_oper_full_fixed_arr();          
    bt_oper_full_dynamic_arr();        
    
    bt_oper_no_capacity_fixed_arr();   
    bt_oper_no_capacity_dynamic_arr(); 
    
    bt_init_big_capacity_fixed_arr();  
    bt_init_big_capacity_dynamic_arr();
}
