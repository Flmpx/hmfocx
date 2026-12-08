/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_arr.h"

#include <stdlib.h>

static void ft_fixed_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | INIT | CAPACITY: 64");
    
    hm_arr arr;
    size_t capacity = 64;
    
    /* pass in `free` for arr */
    hm_arr_init(&arr, capacity, free);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, free);

    check_res(arr.capacity == capacity, "the arr's capacity isn't to expected capacity", &fail_cnt, tag++);
    check_res(arr.dynamic_grow == false, "the arr's dynamic-grow signal is false", &fail_cnt, tag++);
    check_res(arr.free_val == free, "the arr's free_val should be `free` when pass in `free` to arr", &fail_cnt, tag++);
    check_res(arr.size == 0, "the arr's size should be 0", &fail_cnt, tag++);
    check_res(arr.vals != NULL, "the arr's vals shouldn't be NULL with a small capacity", &fail_cnt, tag++);

    hm_arr_free(&arr);

    /* pass in NULL for arr */

    hm_arr_init(&arr, capacity, NULL);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(arr.free_val == NULL, "the arr's free_val should be `NULL` when pass in `NULL` to arr", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | INIT | CAPACITY: 64");
    
    hm_arr arr;
    size_t capacity = 64;
    
    /* pass in `free` for arr */
    hm_arr_init_dynamic_grow(&arr, capacity, free);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, free);
    
    check_res(arr.capacity == capacity, "the arr's capacity isn't to expected capacity", &fail_cnt, tag++);
    check_res(arr.dynamic_grow == true, "the arr's dynamic-grow signal is true", &fail_cnt, tag++);
    check_res(arr.free_val == free, "the arr's free_val should be `free` when pass in `free` to arr", &fail_cnt, tag++);
    check_res(arr.size == 0, "the arr's size should be 0", &fail_cnt, tag++);
    check_res(arr.vals != NULL, "the arr's vals shouldn't be NULL with a small capacity", &fail_cnt, tag++);
    
    hm_arr_free(&arr);
    
    /* pass in NULL for arr */
    
    hm_arr_init_dynamic_grow(&arr, capacity, NULL);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(arr.free_val == NULL, "the arr's free_val should be `NULL` when pass in `NULL` to arr", &fail_cnt, tag++);
    
    hm_arr_free(&arr);
    
    print_end("ARR(DYNAMIC) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_fixed_insert_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | INSERT HEAD | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert head */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        if (hm_arr_insert_head(&arr, v) != hm_arr_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "insert function should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);

    /* verify */
    int fail_NULL = 0;
    int fail_diff = 0;
    int** vals = (int**)arr.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != (capacity - i - 1) * 100) {
            fail_diff++;
        }
    }
    check_res(fail_NULL == 0, "the pointer of val in arr shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | INSERT HEAD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_dynamic_insert_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | INSERT HEAD | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert head */
    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        if (hm_arr_insert_head(&arr, v) != hm_arr_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "insert function should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    /* verify */
    int fail_NULL = 0;
    int fail_diff = 0;
    int** vals = (int**)arr.vals;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = vals[i];
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != (start_capacity * 2 - i - 1) * 100) {
            fail_diff++;
        }
    }
    check_res(fail_NULL == 0, "the pointer of val in arr shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | INSERT HEAD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}




static void ft_fixed_insert_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | INSERT TAIL | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert tail */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        if (hm_arr_insert_tail(&arr, v) != hm_arr_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "insert function should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);

    /* verify */
    int fail_NULL = 0;
    int fail_diff = 0;
    int** vals = (int**)arr.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != i * 100) {
            fail_diff++;
        }
    }
    check_res(fail_NULL == 0, "the pointer of val in arr shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | INSERT TAIL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_dynamic_insert_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | INSERT TAIL | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert tail */
    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        if (hm_arr_insert_tail(&arr, v) != hm_arr_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "insert function should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    /* verify */
    int fail_NULL = 0;
    int fail_diff = 0;
    int** vals = (int**)arr.vals;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = vals[i];
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != i * 100) {
            fail_diff++;
        }
    }
    check_res(fail_NULL == 0, "the pointer of val in arr shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | INSERT TAIL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_fixed_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | INSERT | CAPACITY: 8");

    int capacity = 8;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    size_t indexs[] = {2, 3, 1, 0, 1, 2, 3, 4, 5, 5, 6, 6, 6, 7, 12, 12, 24};
    int cnt = sizeof(indexs) / sizeof(size_t);

    int fail_full = 0;
    int fail_invalid_index = 0;
    int fail_diff = 0;
    int fail_normal = 0;

    int real_size = 0;
    for (int i = 0; i < cnt; i++) {
        int* v = (int*)malloc(sizeof(int));
        /* this can prevent arr existed same number */
        *v = i;
        
        size_t prev_s = hm_arr_size(&arr);

        hm_arr_ret ret = hm_arr_insert(&arr, v, indexs[i]);

    
        
        if (indexs[i] <= prev_s) {

            if (prev_s < capacity) {
                /* normal situation but return tag wrong */
                if (ret != hm_arr_ret_suc) {
                    fail_normal++;
                }
                int** vals = (int**)arr.vals;
                int* val = vals[indexs[i]];
                if (val != v) {
                    fail_diff++;
                }
                real_size++;
                test_integrity(&arr, &fail_cnt, tag++, real_size, false, capacity, free);

            } else {
                /* arr full */
                if (ret != hm_arr_ret_full) {
                    fail_full++;
                } else {
                    free(v);
                }
                test_integrity(&arr, &fail_cnt, tag++, real_size, false, capacity, free);
            }
            
        } else {
            /* index invalid */
            if (ret != hm_arr_ret_warn) {
                fail_invalid_index++;
            } else {
                free(v);
            }
            test_integrity(&arr, &fail_cnt, tag++, real_size, false, capacity, free);
        }

    }
    

    check_res(fail_invalid_index == 0, "the function should return warn when index is out of bound", &fail_cnt, tag++);
    check_res(fail_full == 0, "the function should return full when arr is full and index is right", &fail_cnt, tag++);
    check_res(fail_normal == 0, "the function shoudld return suc when insert suc", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | INSERT | CAPACITY: 8", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_dynamic_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | INSERT | CAPACITY: 8");

    int start_capacity = 8;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    size_t indexs[] = {2, 3, 1, 0, 1, 2, 3, 4, 1111, 520,  5, 5, 6, 6, 1314, 3, 3, 3, 3, 3, 3, 3, 3, 5, 2, 0, 1, 3, 1, 4, 6, 7, 12, 12, 24};
    int cnt = sizeof(indexs) / sizeof(size_t);

    int fail_invalid_index = 0;
    int fail_diff = 0;
    int fail_normal = 0;

    int real_size = 0;
    for (int i = 0; i < cnt; i++) {
        int* v = (int*)malloc(sizeof(int));
        /* this can prevent arr existed same number */
        *v = i;
        
        size_t prev_s = hm_arr_size(&arr);

        hm_arr_ret ret = hm_arr_insert(&arr, v, indexs[i]);

        if (indexs[i] <= prev_s) {

            /* normal situation but return tag wrong */
            if (ret != hm_arr_ret_suc) {
                fail_normal++;
            }
            int** vals = (int**)arr.vals;
            int* val = vals[indexs[i]];
            if (val != v) {
                fail_diff++;
            }
            real_size++;
            test_integrity(&arr, &fail_cnt, tag++, real_size, true, start_capacity, free);
            
        } else {
            /* index invalid */
            if (ret != hm_arr_ret_warn) {
                fail_invalid_index++;
            } else {
                free(v);
            }
            test_integrity(&arr, &fail_cnt, tag++, real_size, true, start_capacity, free);
        }

    }

    check_res(fail_invalid_index == 0, "the function should return warn when index is out of bound", &fail_cnt, tag++);
    check_res(fail_normal == 0, "the function shoudld return suc when insert suc", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the val in arr is wrong", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | INSERT | CAPACITY: 8", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | GET | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);
    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    /* get and verify[valid] */
    int fail_NULL = 0;
    int fail_diff = 0;
    for (int i = 0; i < capacity; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != i) {
            fail_diff++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(fail_NULL == 0, "val got by `get` shouldn't be NULL when index is right", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val got by `get` is wrong", &fail_cnt, tag++);
    
    /* get and verfiy[invalid] */
    int fail_exist = 0;
    for (int i = capacity; i < capacity * 2; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v) {
            fail_exist++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(fail_exist == 0, "val got by `get` should be NULL when index is out of booud", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | GET | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | GET | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);
    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    /* get and verify[valid] */
    int fail_NULL = 0;
    int fail_diff = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != i) {
            fail_diff++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    check_res(fail_NULL == 0, "val's pointer got by `get` shouldn't be NULL when index is right", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val got by `get` is wrong", &fail_cnt, tag++);
    
    /* get and verfiy[invalid] */
    int fail_exist = 0;
    for (int i = start_capacity * 2; i < start_capacity * 4; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v) {
            fail_exist++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    check_res(fail_exist == 0, "val't pointer got by `get` should be NULL when index is out of booud", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | GET | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_fixed_get_pointer() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | GET POINTER | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);
    /* insert */
    int* flag[capacity];    // store the pointer to the val
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        flag[i] = v;
        hm_arr_insert_tail(&arr, v);
    }
    /* get and verify[valid] */
    int fail_NULL = 0;
    int fail_diff = 0;
    for (int i = 0; i < capacity; i++) {
        int** v = (int**)hm_arr_get_pointer(&arr, i);
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != flag[i]) {
            fail_diff++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(fail_NULL == 0, "the pointer to val's pointer got by `get_pointer` shouldn't be NULL when index is right", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val's pointer got by `get_pointer` is wrong", &fail_cnt, tag++);
    
    /* get and verfiy[invalid] */
    int fail_exist = 0;
    for (int i = capacity; i < capacity * 2; i++) {
        int** v = (int**)hm_arr_get_pointer(&arr, i);
        if (v) {
            fail_exist++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(fail_exist == 0, "the pointer to val's pointer got by `get` should be NULL when index is out of booud", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | GET POINTER | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_get_pointer() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | GET POINTER| CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);
    /* insert */
    int* flag[start_capacity * 2];    // store the pointer to the val
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        flag[i] = v;
        hm_arr_insert_tail(&arr, v);
    }
    /* get and verify[valid] */
    int fail_NULL = 0;
    int fail_diff = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        int** v = (int**)hm_arr_get_pointer(&arr, i);
        if (v == NULL) {
            fail_NULL++;
        } else if (*v != flag[i]) {
            fail_diff++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    check_res(fail_NULL == 0, "the pointer to val's pointer got by `get_pointer` shouldn't be NULL when index is right", &fail_cnt, tag++);
    check_res(fail_diff == 0, "val's pointer got by `get_pointer` is wrong", &fail_cnt, tag++);
    
    /* get and verfiy[invalid] */
    int fail_exist = 0;
    for (int i = start_capacity * 2; i < start_capacity * 4; i++) {
        int** v = (int**)hm_arr_get_pointer(&arr, i);
        if (v) {
            fail_exist++;
        }
    }
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    check_res(fail_exist == 0, "the pointer to val's pointer got by `get` should be NULL when index is out of booud", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | GET POINTER | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_fixed_change() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | CHANGE | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    
    /*  change [use `hm_arr_get`] */
    int diff = 100;
    for (int i = 0; i < capacity; i++) {
        int* v = hm_arr_get(&arr, i);
        *v += diff;
    }
    
    /* verify */
    int fail_diff = 0; 
    for (int i = 0; i < capacity; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != i + diff) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the val change by `get` is wrong", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);

    hm_arr_free(&arr);


    hm_arr_init(&arr, capacity, NULL);
    int flag[capacity];         

    /* insert */
    for (int i = 0; i < capacity; i++) {
        hm_arr_insert_tail(&arr, NULL);
    }

    /* change the pointer */
    for (int i = 0; i < capacity; i++) {
        int** v_p = (int**)hm_arr_get_pointer(&arr, i);
        *v_p = &flag[i];
    }

    /* verify */
    fail_diff = 0;
    for (int i = 0; i < capacity; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v != &flag[i]) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the pointer to the val change by `get_pointer` is wrong", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, NULL);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | CHANGE | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_dynamic_change() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | CHANGE | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    
    /*  change [use `hm_arr_get`] */
    int diff = 100;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = hm_arr_get(&arr, i);
        *v += diff;
    }
    
    /* verify */
    int fail_diff = 0; 
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != i + diff) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the val change by `get` is wrong", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    hm_arr_free(&arr);


    hm_arr_init_dynamic_grow(&arr, start_capacity, NULL);
    int flag[start_capacity * 2];         

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        hm_arr_insert_tail(&arr, NULL);
    }

    /* change the pointer */
    for (int i = 0; i < start_capacity * 2; i++) {
        int** v_p = (int**)hm_arr_get_pointer(&arr, i);
        *v_p = &flag[i];
    }

    /* verify */
    fail_diff = 0;
    for (int i = 0; i < start_capacity *2; i++) {
        int* v = hm_arr_get(&arr, i);
        if (v != &flag[i]) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the pointer to the val change by `get_pointer` is wrong", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, NULL);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | CHANGE | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_fixed_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | POP | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    /* pop */
    size_t pop_indexs[] = {2, 1, 65, 99, 0, 45, 2, 4 * capacity, 4, 10 * capacity, 4, 23, 200, 420, 520, 9, 1314};
    int num = sizeof(pop_indexs) / sizeof(size_t);
    int* pop_v[num];


    int cnt = 0;
    int fail_invalid_index = 0;
    int fail_valid_index = 0;
    for (int i = 0; i < num; i++) {
        size_t s = hm_arr_size(&arr);
        int* v = hm_arr_pop(&arr, pop_indexs[i]);
        if (pop_indexs[i] < s) {
            if (v == NULL) {
                /* valid index but pop invalid val */
                fail_valid_index++;
            } else {
                pop_v[cnt++] = v;
            }
        } else if (v != NULL) {
            /* invalid index but pop valid val */
            fail_invalid_index++;
        }
        test_integrity(&arr, &fail_cnt, tag++, capacity - cnt, false, capacity, free);
    }
    check_res(fail_invalid_index == 0, "pop at invalid index should return NULL", &fail_cnt, tag++);
    check_res(fail_valid_index == 0, "pop at valid shouldn't return NULL", &fail_cnt, tag++);


    /* verify */
    int fail = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < cnt; i++) {
        /* verify valid every pointer get by pop */
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (v == pop_v[i]) {
                fail++;
            }
        }
    }
    check_res(fail == 0, "the pop val should be not existed in arr", &fail_cnt, tag++);

    hm_arr_free(&arr);
    for (int i = 0; i < cnt; i++) {
        free(pop_v[i]);
    }

    print_end("ARR(FIXED) | FUNC | POP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | POP | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }
    
    /* pop */
    size_t pop_indexs[] = {2, 1, 65, 99, 0, 45, 2, 4 * start_capacity, 4, 10 * start_capacity, 4, 23, 200, 420, 520, 9, 1314};
    int num = sizeof(pop_indexs) / sizeof(size_t);
    int* pop_v[num];

    int cnt = 0;
    int fail_invalid_index = 0;
    int fail_valid_index = 0;
    for (int i = 0; i < num; i++) {
        size_t s = hm_arr_size(&arr);
        int* v = hm_arr_pop(&arr, pop_indexs[i]);
        if (pop_indexs[i] < s) {
            if (v == NULL) {
                /* valid index but pop invalid val */
                fail_valid_index++;
            } else {
                pop_v[cnt++] = v;
            }
        } else if (v != NULL) {
            /* invalid index but pop valid val */
            fail_invalid_index++;
        }
        test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2 - cnt, true, start_capacity, free);
    }
    check_res(fail_invalid_index == 0, "pop at invalid index should return NULL", &fail_cnt, tag++);
    check_res(fail_valid_index == 0, "pop at valid shouldn't return NULL", &fail_cnt, tag++);


    /* verify */
    int fail = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < cnt; i++) {
        /* verify valid every pointer get by pop */
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (v == pop_v[i]) {
                fail++;
            }
        }
    }
    check_res(fail == 0, "the pop val should be not existed in arr", &fail_cnt, tag++);

    hm_arr_free(&arr);
    for (int i = 0; i < cnt; i++) {
        free(pop_v[i]);
    }

    print_end("ARR(DYNAMIC) | FUNC | POP | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_sort() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | SORT | CAPACITY: 64");
    
    hm_arr arr;
    int capacity = 64;
    hm_arr_init(&arr, capacity, free);

    srand(555);
    int flag[capacity];

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        flag[i] = *v;
        hm_arr_insert_tail(&arr, v);
    }

    /* sort */
    qsort(flag, capacity, sizeof(int), cmp_int_up);
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, capacity, false, capacity, free);

    /* verify */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != flag[i]) {
            fail++;
        }
    }
    check_res(fail == 0, "the array's order is wrong after sort", &fail_cnt, tag++);

    hm_arr_free(&arr);
    
    
    print_end("ARR(FIXED) | FUNC | SORT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_sort() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | SORT | CAPACITY: 64");
    
    hm_arr arr;
    int start_capacity = 64;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    srand(555);
    int flag[start_capacity * 2];

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        flag[i] = *v;
        hm_arr_insert_tail(&arr, v);
    }

    /* sort */
    qsort(flag, start_capacity * 2, sizeof(int), cmp_int_up);
    hm_arr_sort(&arr, cmp_int_up);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    /* verify */
    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != flag[i]) {
            fail++;
        }
    }
    check_res(fail == 0, "the array's order is wrong after sort", &fail_cnt, tag++);

    hm_arr_free(&arr);
    
    
    print_end("ARR(DYNAMIC) | FUNC | SORT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_del_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | DEL HEAD | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < capacity / 2; i++) {
        if (hm_arr_del_head(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del head should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity - capacity / 2, false, capacity, free);

    /* verify deleted val */
    int fail_exist = 0;
    for (int i = 0; i < capacity / 2; i++) {
        int s = hm_arr_size(&arr);
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (*v == i) {
                fail_exist++;
            }
        }
    }
    check_res(fail_exist == 0, "the deleted vals still existed in arr", &fail_cnt, tag++);

    /* verify existed val */
    int fail_diff = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != capacity / 2 + i) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the existed val in arr is wrong when del some vals", &fail_cnt, tag++);

    /* del all vals */
    fail_del = 0;
    for (int i = capacity / 2; i < capacity; i++) {
        if (hm_arr_del_head(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del head should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, free);
    
    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | DEL HEAD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_del_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | DEL HEAD | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < start_capacity; i++) {
        if (hm_arr_del_head(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del head should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity, true, start_capacity, free);

    /* verify deleted val */
    int fail_exist = 0;
    for (int i = 0; i < start_capacity; i++) {
        int s = hm_arr_size(&arr);
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (*v == i) {
                fail_exist++;
            }
        }
    }
    check_res(fail_exist == 0, "the deleted vals still existed in arr", &fail_cnt, tag++);

    /* verify existed val */
    int fail_diff = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != start_capacity + i) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the existed val in arr is wrong when del some vals", &fail_cnt, tag++);

    /* del all vals */
    fail_del = 0;
    for (int i = start_capacity; i < start_capacity * 2; i++) {
        if (hm_arr_del_head(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del head should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, start_capacity, free);
    
    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | DEL HEAD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_del_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | DEL TAIL | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < capacity / 2; i++) {
        if (hm_arr_del_tail(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del tail should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, capacity - capacity / 2, false, capacity, free);

    /* verify deleted val */
    int fail_exist = 0;
    for (int i = 0; i < capacity / 2; i++) {
        int s = hm_arr_size(&arr);
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (*v == capacity - capacity / 2 + i) {
                fail_exist++;
            }
        }
    }
    check_res(fail_exist == 0, "the deleted vals still existed in arr", &fail_cnt, tag++);

    /* verify existed val */
    int fail_diff = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != i) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the existed val in arr is wrong when del some vals", &fail_cnt, tag++);

    /* del all vals */
    fail_del = 0;
    for (int i = capacity / 2; i < capacity; i++) {
        if (hm_arr_del_tail(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del tail should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, free);
    
    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | DEL TAIL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_del_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | DEL TAIL | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < start_capacity; i++) {
        if (hm_arr_del_tail(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del tail should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, start_capacity, true, start_capacity, free);

    /* verify deleted val */
    int fail_exist = 0;
    for (int i = 0; i < start_capacity; i++) {
        int s = hm_arr_size(&arr);
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (*v == start_capacity + i) {
                fail_exist++;
            }
        }
    }
    check_res(fail_exist == 0, "the deleted vals still existed in arr", &fail_cnt, tag++);

    /* verify existed val */
    int fail_diff = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < s; i++) {
        int* v = hm_arr_get(&arr, i);
        if (*v != i) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the existed val in arr is wrong when del some vals", &fail_cnt, tag++);

    /* del all vals */
    fail_del = 0;
    for (int i = start_capacity; i < start_capacity * 2; i++) {
        if (hm_arr_del_tail(&arr) != hm_arr_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "del tail should return suc", &fail_cnt, tag++);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, start_capacity, free);
    
    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | DEL TAIL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | DEL | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del */
    size_t del_indexs[] = {2, 0, 2, 87, 12, 0, 45, 2, 4 * capacity, 4, 10 * capacity, 4, 23, 200, 420, 520, 9, 1314};
    int num = sizeof(del_indexs) / sizeof(size_t);
    int* del_p[num];

    int del_cnt = 0;

    int fail_none = 0;
    int fail_normal = 0;
    for (int i = 0; i < num; i++) {
        size_t s = hm_arr_size(&arr);
        /* record pointer */
        int* v = hm_arr_get(&arr, del_indexs[i]);
        hm_arr_ret ret = hm_arr_del(&arr, del_indexs[i]);

        if (del_indexs[i] < s) {
            if (ret != hm_arr_ret_suc) {
                /* normal del but return wrong */
                fail_normal++;
            }
            del_p[del_cnt++] = v;

        } else {
            if (ret != hm_arr_ret_none) {
                /* invalid index or empty arr     */
                fail_none++;
            }
        }
        test_integrity(&arr, &fail_cnt, tag++, capacity - del_cnt, false, capacity, free);
    }
    
    check_res(fail_none == 0, "del should return none when index is out of bound or arr is empty", &fail_cnt, tag++);
    check_res(fail_normal == 0, "del should return suc when index is valid", &fail_cnt, tag++);

    /* verify */
    int fail_existed = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < del_cnt; i++) {
        /* verify deleted pointer  */
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (v == del_p[i]) {
                fail_existed++;
            }
        }
    }
    check_res(fail_existed == 0, "the deleted val shouldn't be existed in arr", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | DEL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_dynamic_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | DEL | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* del */
    size_t del_indexs[] = {2, 0, 2, 87, 12, 0, 45, 2, 4 * start_capacity, 4, 10 * start_capacity, 4, 23, 200, 420, 520, 9, 1314};
    int num = sizeof(del_indexs) / sizeof(size_t);
    int* del_p[num];

    int del_cnt = 0;

    int fail_none = 0;
    int fail_normal = 0;
    for (int i = 0; i < num; i++) {
        size_t s = hm_arr_size(&arr);
        /* record pointer */
        int* v = hm_arr_get(&arr, del_indexs[i]);
        hm_arr_ret ret = hm_arr_del(&arr, del_indexs[i]);

        if (del_indexs[i] < s) {
            if (ret != hm_arr_ret_suc) {
                /* normal del but return wrong */
                fail_normal++;
            }
            del_p[del_cnt++] = v;

        } else {
            if (ret != hm_arr_ret_none) {
                /* invalid index or empty arr     */
                fail_none++;
            }
        }
        test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2 - del_cnt, true, start_capacity, free);
    }
    
    check_res(fail_none == 0, "del should return none when index is out of bound or arr is empty", &fail_cnt, tag++);
    check_res(fail_normal == 0, "del should return suc when index is valid", &fail_cnt, tag++);

    /* verify */
    int fail_existed = 0;
    int s = hm_arr_size(&arr);
    for (int i = 0; i < del_cnt; i++) {
        /* verify deleted pointer  */
        for (int j = 0; j < s; j++) {
            int* v = hm_arr_get(&arr, j);
            if (v == del_p[i]) {
                fail_existed++;
            }
        }
    }
    check_res(fail_existed == 0, "the deleted val shouldn't be existed in arr", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | DEL | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_fixed_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | SHRINK | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* shrink */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_arr_shrink(&arr) != hm_arr_ret_none) {
            fail++;
        }
        test_integrity(&arr, &fail_cnt, tag++, capacity - i, false, capacity, free);
        hm_arr_del_tail(&arr);
    }
    check_res(fail == 0, "shrink should return none when arr is fixed-size", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | SHRINK | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | SHRINK | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* shrink */
    int fail_not_shrink = 0;
    int fail_shrink = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        size_t s = hm_arr_size(&arr), c = hm_arr_capacity(&arr);
        hm_arr_ret ret = hm_arr_shrink(&arr);
        if (s >= c / 2 && ret != hm_arr_ret_none) {
            fail_not_shrink++;
        }

        if (s < c / 2 && ret != hm_arr_ret_suc) {
            fail_shrink++;
        }

        test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2 - i, true, start_capacity, free);
        hm_arr_del_tail(&arr);
    }
    check_res(fail_not_shrink == 0, "shrink function should return none when `s >= c / 2`", &fail_cnt, tag++);
    check_res(fail_shrink == 0, "shrink function should return suc when `s < c / 2`", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | SHRINK | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_fixed_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | SHRINK TO FIT| CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* shrink */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_arr_shrink_to_fit(&arr) != hm_arr_ret_none) {
            fail++;
        }
        test_integrity(&arr, &fail_cnt, tag++, capacity - i, false, capacity, free);
        hm_arr_del_tail(&arr);
    }
    check_res(fail == 0, "shrink should return none when arr is fixed-size", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | SHRINK TO FIT| CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | SHRINK TO FIT| CAPACITY: 64");
    
    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* shrink */
    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        if (hm_arr_shrink_to_fit(&arr) != hm_arr_ret_suc) {
            fail++;
        }
        check_res(arr.capacity == start_capacity * 2 - i, "the capacity should be equal to size when shrink to fit on a dynamic-grow arr", &fail_cnt, tag++);
        test_integrity(&arr, &fail_cnt, tag++, start_capacity * 2 - i, true, start_capacity * 2 - i, free);
        hm_arr_del_tail(&arr);
    }
    check_res(fail == 0, "shrink function should return suc when shrink to fit on a dynamic-grow arr", &fail_cnt, tag++);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | SHRINK TO FIT| CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER   
}

static void ft_fixed_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | CLEAR | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* clear */
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, free);

    /* double clear */
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, false, capacity, free);
    
    hm_arr_free(&arr);

    print_end("ARR(FIXED) | FUNC | CLEAR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | CLEAR | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* clear */
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, start_capacity, free);

    /* double clear */
    hm_arr_clear(&arr);
    test_integrity(&arr, &fail_cnt, tag++, 0, true, start_capacity, free);

    hm_arr_free(&arr);

    print_end("ARR(DYNAMIC) | FUNC | CLEAR | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(FIXED) | FUNC | FREE | CAPACITY: 64");

    int capacity = 64;
    hm_arr arr;
    hm_arr_init(&arr, capacity, free);

    /* insert */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* free */
    hm_arr_free(&arr);
    /* use valgrind to check leak memory */

    print_end("ARR(FIXED) | FUNC | FREE | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_dynamic_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("ARR(DYNAMIC) | FUNC | FREE | CAPACITY: 64");

    int start_capacity = 64;
    hm_arr arr;
    hm_arr_init_dynamic_grow(&arr, start_capacity, free);

    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_arr_insert_tail(&arr, v);
    }

    /* free */
    hm_arr_free(&arr);
    /* use valgrind to check leak memory */

    print_end("ARR(DYNAMIC) | FUNC | FREE | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


void function_test() {
    ft_fixed_init();           
    ft_dynamic_init();         
    
    ft_fixed_insert_head();    
    ft_dynamic_insert_head();

    ft_fixed_insert_tail();    
    ft_dynamic_insert_tail();  
    
    ft_fixed_insert();         
    ft_dynamic_insert();       
    
    ft_fixed_get();            
    ft_dynamic_get();          
    
    ft_fixed_get_pointer();    
    ft_dynamic_get_pointer();  
    
    ft_fixed_change();         
    ft_dynamic_change();       
    
    ft_fixed_pop();            
    ft_dynamic_pop();          
    
    ft_fixed_sort();           
    ft_dynamic_sort();         
    
    ft_fixed_del_head();       
    ft_dynamic_del_head();     
    
    ft_fixed_del_tail();       
    ft_dynamic_del_tail();     
    
    ft_fixed_del();            
    ft_dynamic_del();          
    
    ft_fixed_shrink();         
    ft_dynamic_shrink();       
    
    ft_fixed_shrink_to_fit();  
    ft_dynamic_shrink_to_fit();
    
    ft_fixed_clear();          
    ft_dynamic_clear();        
    
    ft_fixed_free();           
    ft_dynamic_free();         
}