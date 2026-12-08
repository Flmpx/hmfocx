/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_heap.h"

#include <stdlib.h>
#include <string.h>

static void ft_fixed_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | INIT | CAPAITY: 64");

    hm_heap heap;
    int capacity = 64;
    /* pass in `free` for heap */
    hm_heap_init(&heap, capacity, free, cmp_int_up);
    
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, free, cmp_int_up);
    check_res(heap.capacity == capacity, "the heap's capaity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(heap.cmp_val == cmp_int_up, "the heap's cmp function should be `cmp_int_up`", &fail_cnt, tag++);
    check_res(heap.dynamic_grow == false, "the heap dynamic signal should be false", &fail_cnt, tag++);
    check_res(heap.free_val == free, "the heap's free function should be free", &fail_cnt, tag++);
    check_res(heap.size == 0, "the heap's size should be 0", &fail_cnt, tag++);

    hm_heap_free(&heap);
    
    /* pass in NULL for heap */
    hm_heap_init(&heap, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, NULL, cmp_int_up);
    check_res(heap.free_val == NULL, "the heap's free function should be NULL", &fail_cnt, tag++);

    hm_heap_free(&heap);


    print_end("HEAP(FIXED) | FUNC | INIT | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | INIT | CAPAITY: 64");

    hm_heap heap;
    int capacity = 64;
    /* pass in `free` for heap */
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, free, cmp_int_up);
    check_res(heap.capacity == capacity, "the heap's capaity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(heap.cmp_val == cmp_int_up, "the heap's cmp function should be `cmp_int_up`", &fail_cnt, tag++);
    check_res(heap.dynamic_grow == true, "the heap dynamic signal should be false", &fail_cnt, tag++);
    check_res(heap.free_val == free, "the heap's free function should be free", &fail_cnt, tag++);
    check_res(heap.size == 0, "the heap's size should be 0", &fail_cnt, tag++);
    
    hm_heap_free(&heap);
    
    /* pass in NULL for heap */
    hm_heap_init_dynamic_grow(&heap, capacity, NULL, cmp_int_up);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, capacity, NULL, cmp_int_up);
    check_res(heap.free_val == NULL, "the heap's free function should be NULL", &fail_cnt, tag++);
    
    hm_heap_free(&heap);
    


    print_end("HEAP(DYNAMIC) | FUNC | INIT | CAPAITY: 64", fail_cnt);
    
}


static void ft_fixed_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | INSERT | CAPAITY: 64");
    
    
    hm_heap heap;
    int capacity = 64;
    
    int mod = 1000;     // mod shouldn't too big
    int arr_real[mod];
    int arr_tmp[mod];

    int seeds[] = {100, 200, 520};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init(&heap, capacity, free, cmp_int_up);

        srand(seeds[i]);
        memset(arr_real, 0, sizeof(arr_real));
        memset(arr_tmp, 0, sizeof(arr_tmp));
        
        /* insert | reasonable number */
        int fail = 0;
        for (int j = 0; j < capacity; j++) {
            int val = rand() % mod;
            arr_real[val]++;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            if (hm_heap_insert(&heap, v) != hm_heap_ret_suc) {
                fail++;
            }
        }
        /* verify */
        check_res(fail == 0, "the insert function should return full when insert with reasonable number", &fail_cnt, tag++);
        test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);
        void** vals = heap.vals;
        for (int j = 0; j < capacity; j++) {
            arr_tmp[*(int*)vals[j]]++;
        }
        int fail_diff = 0;
        for (int j = 0; j < mod; j++) {
            if (arr_tmp[j] != arr_real[j]) {
                fail_diff++;
            }
        }
        check_res(fail_diff == 0, "some vals doesn't exist in heap's vals array", &fail_cnt, tag++);


        /* insert | beyond the capacity */
        fail = 0;
        for (int i = 0; i < capacity; i++) {
            int val = rand() % mod;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            if (hm_heap_insert(&heap, v) != hm_heap_ret_full) {
                fail++;
            } else {
                free(v);
            }
        }
        check_res(fail == 0, "the insert function should return full when insert with beyong the capacity's number", &fail_cnt, tag++);
        
        hm_heap_free(&heap);
    }
    
    
    print_end("HEAP(FIXED) | FUNC | INSERT | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | INSERT | CAPAITY: 64");
    
    hm_heap heap;
    int start_capacity = 64;
    /* mod shouldn't too big */
    int mod = 1000;
    int arr_real[mod];
    int arr_tmp[mod];
    
    int seeds[] = {100, 200, 520};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);
    
        srand(seeds[i]);
        memset(arr_real, 0, sizeof(arr_real));
        memset(arr_tmp, 0, sizeof(arr_tmp));
        
        /* insert */
        int fail = 0;
        for (int j = 0; j < start_capacity * 2; j++) {
            int val = rand() % mod;
            arr_real[val]++;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            if (hm_heap_insert(&heap, v) != hm_heap_ret_suc) {
                fail++;
            }
        }
        /* verify */
        check_res(fail == 0, "the insert function should return full when insert with reasonable number", &fail_cnt, tag++);
        test_integrity(&heap, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free, cmp_int_up);
        void** vals = heap.vals;
        for (int j = 0; j < start_capacity * 2; j++) {
            arr_tmp[*(int*)vals[j]]++;
        }
        int fail_diff = 0;
        for (int j = 0; j < mod; j++) {
            if (arr_tmp[j] != arr_real[j]) {
                fail_diff++;
            }
        }
        check_res(fail_diff == 0, "some vals doesn't exist in heap's vals array", &fail_cnt, tag++);
        hm_heap_free(&heap);
    }
    
    print_end("HEAP(DYNAMIC) | FUNC | INSERT | CAPAITY: 64", fail_cnt);
    
}

static void ft_fixed_extract() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | EXTRACT | CAPAITY: 64");
    
    hm_heap heap;
    int capacity = 64;
    int arr[capacity];
    
    int seeds[] = {100, 200, 520, 23333333};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init(&heap, capacity, free, cmp_int_up);
    
        srand(seeds[i]);
        /* insert */
        int fail = 0;
        for (int j = 0; j < capacity; j++) {
            int val = rand();
            arr[j] = val;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            hm_heap_insert(&heap, v);
        }
        qsort(arr, capacity, sizeof(int), cmp_int_up);
        int fail_null = 0;
        int fail_diff = 0;
        for (int j = 0; j < capacity; j++) {
            int* v = hm_heap_extract(&heap);
            if (v == NULL) {
                fail_null++;
            } else if (*v != arr[j]) {
                fail_diff++;
            }
            free(v);
        }
        test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, free, cmp_int_up);
        check_res(fail_diff == 0, "the extract val is wrong", &fail_cnt, tag++);
        check_res(fail_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);

        hm_heap_free(&heap);
    }
    
    print_end("HEAP(FIXED) | FUNC | EXTRACT | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_extract() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | EXTRACT | CAPAITY: 64");

    hm_heap heap;
    int start_capacity = 64;
    int arr[start_capacity * 2];
    
    int seeds[] = {100, 200, 520, 1000000, 5201314};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);
    
        srand(seeds[i]);
        /* insert */
        int fail = 0;
        for (int j = 0; j < start_capacity * 2; j++) {
            int val = rand();
            arr[j] = val;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            hm_heap_insert(&heap, v);
        }
        qsort(arr, start_capacity * 2, sizeof(int), cmp_int_up);
        int fail_null = 0;
        int fail_diff = 0;
        for (int j = 0; j < start_capacity * 2; j++) {
            int* v = hm_heap_extract(&heap);
            if (v == NULL) {
                fail_null++;
            } else if (*v != arr[j]) {
                fail_diff++;
            }
            free(v);
        }
        test_integrity(&heap, &fail_cnt, tag++, 0, true, start_capacity, free, cmp_int_up);
        check_res(fail_diff == 0, "the extract val is wrong", &fail_cnt, tag++);
        check_res(fail_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);
    
        hm_heap_free(&heap);
    }
    
    print_end("HEAP(DYNAMIC) | FUNC | EXTRACT | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | PEEK | CAPAITY: 64");

    hm_heap heap;
    int capacity = 64;
    int arr[capacity];
    
    int seeds[] = {100, 200, 520, 23333333, 7777};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init(&heap, capacity, free, cmp_int_up);
    
        srand(seeds[i]);
        /* insert */
        int fail = 0;
        for (int j = 0; j < capacity; j++) {
            int val = rand();
            arr[j] = val;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            hm_heap_insert(&heap, v);
        }

        qsort(arr, capacity, sizeof(int), cmp_int_up);
        int* v = hm_heap_peek(&heap);

        check_res(*v == arr[0], "the peek val is wrong", &fail_cnt, tag++);
        test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);

        hm_heap_free(&heap);
    }

    print_end("HEAP(FIXED) | FUNC | PEEK | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | PEEK | CAPAITY: 64");
    
    hm_heap heap;
    int start_capacity = 64;
    int arr[start_capacity * 2];
    
    int seeds[] = {100, 200, 520, 23333333, 9420};
    int cnt = sizeof(seeds) / sizeof(int);
    for (int i = 0; i < cnt; i++) {
        hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);
    
        srand(seeds[i]);
        /* insert */
        int fail = 0;
        for (int j = 0; j < start_capacity * 2; j++) {
            int val = rand();
            arr[j] = val;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            hm_heap_insert(&heap, v);
        }
    
        qsort(arr, start_capacity * 2, sizeof(int), cmp_int_up);
        int* v = hm_heap_peek(&heap);
    
        check_res(*v == arr[0], "the peek val is wrong", &fail_cnt, tag++);
        test_integrity(&heap, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free, cmp_int_up);
    
        hm_heap_free(&heap);
    }
    
    print_end("HEAP(DYNAMIC) | FUNC | PEEK | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_fixed_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | CLEAR | CAPAITY: 64");
    
    hm_heap heap;
    int capacity = 64;
    
    
    hm_heap_init(&heap, capacity, free, cmp_int_up);
    /* insert */
    for (int i = 0; i < capacity; i++) {
        int val = rand();
        int* v = (int*)malloc(sizeof(int));
        *v = val;
        hm_heap_insert(&heap, v);
    }

    /* clear */
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, free, cmp_int_up);

    /* double clear */
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, false, capacity, free, cmp_int_up);

    hm_heap_free(&heap);
    /* use valgrind to check leak memory */
        
    print_end("HEAP(FIXED) | FUNC | CLEAR | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | CLEAR | CAPAITY: 64");
    
    hm_heap heap;
    int start_capacity = 64;
    
    
    hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);
    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int val = rand();
        int* v = (int*)malloc(sizeof(int));
        *v = val;
        hm_heap_insert(&heap, v);
    }
    
    /* clear */
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, start_capacity, free, cmp_int_up);

    /* double clear */
    hm_heap_clear(&heap);
    test_integrity(&heap, &fail_cnt, tag++, 0, true, start_capacity, free, cmp_int_up);
    
    hm_heap_free(&heap);
    /* use valgrind to check leak memory */
    
    print_end("HEAP(DYNAMIC) | FUNC | CLEAR | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | FREE | CAPAITY: 64");
    
    hm_heap heap;
    int capacity = 64;
    
    
    hm_heap_init(&heap, capacity, free, cmp_int_up);
    /* insert */
    for (int i = 0; i < capacity; i++) {
        int val = rand();
        int* v = (int*)malloc(sizeof(int));
        *v = val;
        hm_heap_insert(&heap, v);
    }

    /* free */
    hm_heap_free(&heap);
    /* use valgrind to check leak memory */

        
    print_end("HEAP(FIXED) | FUNC | FREE | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_dynamic_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | FREE | CAPAITY: 64");
    
    hm_heap heap;
    int start_capacity = 64;
    
    
    hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);
    /* insert */
    for (int i = 0; i < start_capacity * 2; i++) {
        int val = rand();
        int* v = (int*)malloc(sizeof(int));
        *v = val;
        hm_heap_insert(&heap, v);
    }
    
    /* free */
    hm_heap_free(&heap);
    /* use valgrind to check leak memory */
    
    
    print_end("HEAP(DYNAMIC) | FUNC | FREE | CAPAITY: 64", fail_cnt);
    HM_TEST_COUNTER
}




static void ft_fixed_build() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | BUILD | CAPACITY: 64");

    int capacity = 64;
    int mod = 1000;
    int seeds[] = {20, 1000890, 10086};
    int cnt = sizeof(seeds) / sizeof(int);
    
    for (int i = 0; i < cnt; i++) {
        srand(seeds[i]);
        void** vals = (void**)malloc(sizeof(void*) * capacity);
        int vals_real[capacity];
        
        int arr_real[mod];
        int arr_now[mod];
        
        memset(arr_now, 0, sizeof(arr_now));
        memset(arr_real, 0, sizeof(arr_real));

        for (int j = 0; j < capacity; j++) {
            int val = rand() % mod;
            arr_real[val]++;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            vals[j] = v;

            vals_real[j] = val;
        }

        hm_heap heap;

        hm_heap_build(&heap, vals, capacity, capacity, free, cmp_int_up);

        /* verify */
        test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);
        
        vals = heap.vals;

        for (int j = 0; j < capacity; j++) {
            arr_now[*(int*)vals[j]]++;
        }
        int fail_diff = 0;
        for (int j = 0; j < mod; j++) {
            if (arr_now[j] != arr_real[j]) {
                fail_diff++;
            }
        }
        check_res(fail_diff == 0, "some vals doesn't exist in the built heap's vals array", &fail_cnt, tag++);
        
        int fail_p_null = 0, fail_p_diff = 0;
        int fail_e_null = 0, fail_e_diff = 0;
        qsort(vals_real, capacity, sizeof(int), cmp_int_up);
        for (int j = 0; j < capacity; j++) {
            int* peek_v = hm_heap_peek(&heap);
            if (peek_v == NULL) {
                fail_p_null++;
            } else if (*peek_v != vals_real[j]) {
                fail_p_diff++;
            }
            
            int* extract_v = hm_heap_extract(&heap);

            if (extract_v == NULL) {
                fail_e_null++;
            } else if (*extract_v != vals_real[j]) {
                fail_e_diff++;
            }
            free(extract_v);
        }
        check_res(fail_p_null == 0, "the peek val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_p_diff == 0, "the peek val is wrong", &fail_cnt, tag++);

        check_res(fail_e_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_e_diff == 0, "the extract val is wrong", &fail_cnt, tag++);

        hm_heap_free(&heap);
    }

    print_end("HEAP(FIXED) | FUNC | BUILD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_build() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | BUILD | CAPACITY: 64");
    
    int capacity = 64;
    int mod = 1000;
    int seeds[] = {20, 1000890, 10086, 1001};
    int cnt = sizeof(seeds) / sizeof(int);
    
    for (int i = 0; i < cnt; i++) {
        srand(seeds[i]);
        void** vals = (void**)malloc(sizeof(void*) * capacity);
        int vals_real[capacity];
        
        int arr_real[mod];
        int arr_now[mod];
        
        memset(arr_now, 0, sizeof(arr_now));
        memset(arr_real, 0, sizeof(arr_real));
    
        for (int j = 0; j < capacity; j++) {
            int val = rand() % mod;
            arr_real[val]++;
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            vals[j] = v;
    
            vals_real[j] = val;
        }
    
        hm_heap heap;
    
        hm_heap_build_dynamic_grow(&heap, vals, capacity, capacity, free, cmp_int_up);
    
        /* verify */
        test_integrity(&heap, &fail_cnt, tag++, capacity, true, capacity, free, cmp_int_up);
        
        vals = heap.vals;
    
        for (int j = 0; j < capacity; j++) {
            arr_now[*(int*)vals[j]]++;
        }
        int fail_diff = 0;
        for (int j = 0; j < mod; j++) {
            if (arr_now[j] != arr_real[j]) {
                fail_diff++;
            }
        }
        check_res(fail_diff == 0, "some vals doesn't exist in the built heap's vals array", &fail_cnt, tag++);
        
        int fail_p_null = 0, fail_p_diff = 0;
        int fail_e_null = 0, fail_e_diff = 0;
        qsort(vals_real, capacity, sizeof(int), cmp_int_up);
        for (int j = 0; j < capacity; j++) {
            int* peek_v = hm_heap_peek(&heap);
            if (peek_v == NULL) {
                fail_p_null++;
            } else if (*peek_v != vals_real[j]) {
                fail_p_diff++;
            }
            
            int* extract_v = hm_heap_extract(&heap);
    
            if (extract_v == NULL) {
                fail_e_null++;
            } else if (*extract_v != vals_real[j]) {
                fail_e_diff++;
            }
            free(extract_v);
        }
        check_res(fail_p_null == 0, "the peek val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_p_diff == 0, "the peek val is wrong", &fail_cnt, tag++);
    
        check_res(fail_e_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_e_diff == 0, "the extract val is wrong", &fail_cnt, tag++);
    
        hm_heap_free(&heap);
    }
    
    print_end("HEAP(DYNAMIC) | FUNC | BUILD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_fixed_rebuild() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | REBUILD | CAPACITY: 64");

    int capacity = 64;
    int seeds[] = {20, 1000890, 10086, 1001};
    int cnt = sizeof(seeds) / sizeof(int);
    int arr[capacity];
    for (int i = 0; i < cnt; i++) {
        srand(seeds[i]);
        hm_heap heap;
        /* init | down */
        hm_heap_init(&heap, capacity, free, cmp_int_down);
        /* insert */
        for (int j = 0; j < capacity; j++) {
            int val = rand();
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            arr[j] = val;
            hm_heap_insert(&heap, v);
        }
        /* rebuild | up */
        hm_heap_rebuild(&heap, cmp_int_up);
        qsort(arr, capacity, sizeof(int), cmp_int_up);
        test_integrity(&heap, &fail_cnt, tag++, capacity, false, capacity, free, cmp_int_up);

        int fail_p_null = 0, fail_p_diff = 0;
        int fail_e_null = 0, fail_e_diff = 0;
        for (int j = 0; j < capacity; j++) {
            int* peek_v = hm_heap_peek(&heap);
            if (peek_v == NULL) {
                fail_p_null++;
            } else if (*peek_v != arr[j]) {
                fail_p_diff++;
            }
            
            int* extract_v = hm_heap_extract(&heap);
    
            if (extract_v == NULL) {
                fail_e_null++;
            } else if (*extract_v != arr[j]) {
                fail_e_diff++;
            }
            free(extract_v);
        }

        check_res(fail_p_null == 0, "the peek val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_p_diff == 0, "the peek val is wrong", &fail_cnt, tag++);
    
        check_res(fail_e_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_e_diff == 0, "the extract val is wrong", &fail_cnt, tag++);
    
        hm_heap_free(&heap);
    }
    

    print_end("HEAP(FIXED) | FUNC | REBUILD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_rebuild() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | REBUILD | CAPACITY: 64");
    
    
    int capacity = 64;
    int seeds[] = {20, 1000890, 10086, 1001};
    int cnt = sizeof(seeds) / sizeof(int);
    int arr[capacity];
    for (int i = 0; i < cnt; i++) {
        srand(seeds[i]);
        hm_heap heap;
        /* init | down */
        hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_down);
        /* insert */
        for (int j = 0; j < capacity; j++) {
            int val = rand();
            int* v = (int*)malloc(sizeof(int));
            *v = val;
            arr[j] = val;
            hm_heap_insert(&heap, v);
        }
        /* rebuild | up */
        hm_heap_rebuild(&heap, cmp_int_up);
        qsort(arr, capacity, sizeof(int), cmp_int_up);
        test_integrity(&heap, &fail_cnt, tag++, capacity, true, capacity, free, cmp_int_up);

        int fail_p_null = 0, fail_p_diff = 0;
        int fail_e_null = 0, fail_e_diff = 0;
        for (int j = 0; j < capacity; j++) {
            int* peek_v = hm_heap_peek(&heap);
            if (peek_v == NULL) {
                fail_p_null++;
            } else if (*peek_v != arr[j]) {
                fail_p_diff++;
            }
            
            int* extract_v = hm_heap_extract(&heap);
    
            if (extract_v == NULL) {
                fail_e_null++;
            } else if (*extract_v != arr[j]) {
                fail_e_diff++;
            }
            free(extract_v);
        }
        
        check_res(fail_p_null == 0, "the peek val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_p_diff == 0, "the peek val is wrong", &fail_cnt, tag++);
    
        check_res(fail_e_null == 0, "the extract val shouldn't be NULL", &fail_cnt, tag++);
        check_res(fail_e_diff == 0, "the extract val is wrong", &fail_cnt, tag++);
    
        hm_heap_free(&heap);
    }

    print_end("HEAP(DYNAMIC) | FUNC | REBUILD | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | JUDGE | TYPE: [INT]");

    int capacity = 64;
    hm_heap heap;
    
    hm_heap_init(&heap, capacity, free, cmp_int_up);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity + 1; i++) {
        if (i == 0 && hm_heap_is_empty(&heap) == false) {
            fail_empty++;
        }
        if (i == capacity && hm_heap_is_full(&heap) == false) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        if (hm_heap_insert(&heap, v) == hm_heap_ret_full) {
            /* it will become full */
            free(v);
        }
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_heap_free(&heap);

    print_end("HEAP(FIXED) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]");

    int capacity = 64;
    hm_heap heap;
    
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity * 2; i++) {
        if (i == 0 && hm_heap_is_empty(&heap) == false) {
            fail_empty++;
        }
        /* dynamic grow heap shoudn't be full */
        if (hm_heap_is_full(&heap) == true) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_heap_insert(&heap, v);
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_heap_free(&heap);

    print_end("HEAP(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | SHRINK | TYPE: [INT]");
    
    int capacity = 64;
    hm_heap heap;
    hm_heap_init(&heap, capacity, free, cmp_int_up);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_heap_insert(&heap, v);
    }

    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_heap_shrink(&heap) != hm_heap_ret_none) {
            fail++;
        }
        test_integrity(&heap, &fail_cnt, tag++, capacity - i, false, capacity, free, cmp_int_up);
        int* v = hm_heap_extract(&heap);
        free(v);
    }
    check_res(fail == 0, "shrink function shouldn return `none` when shrink fixed-size heap", &fail_cnt, tag++);
    
    hm_heap_free(&heap);

    print_end("HEAP(FIXED) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]");
    
    int capacity = 64;
    hm_heap heap;
    hm_heap_init_dynamic_grow(&heap, capacity, free, cmp_int_up);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_heap_insert(&heap, v);
    }

    int fail_not_shrink = 0, fail_shrink = 0;
    for (int i = 0; i < capacity; i++) {
        size_t s = hm_heap_size(&heap), c = hm_heap_capacity(&heap);

        hm_heap_ret ret = hm_heap_shrink(&heap);
        if (s >= c / 2 && ret != hm_heap_ret_none) {
            fail_not_shrink++;
        } else if (s < c / 2 && ret != hm_heap_ret_suc) {
            fail_shrink++;
        }
        test_integrity(&heap, &fail_cnt, tag++, capacity - i, true, capacity, free, cmp_int_up);

        int* v = hm_heap_extract(&heap);
        free(v);
    }
    check_res(fail_not_shrink == 0, "shrink function should return none when `s >= c / 2`", &fail_cnt, tag++);
    check_res(fail_shrink == 0, "shrink function should return suc when `s < c / 2`", &fail_cnt, tag++);
    
    hm_heap_free(&heap);

    print_end("HEAP(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    
    int capacity = 64;
    hm_heap heap;
    hm_heap_init(&heap, capacity, free, cmp_int_up);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_heap_insert(&heap, v);
    }

    /* shrink */
    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_heap_shrink_to_fit(&heap) != hm_heap_ret_none) {
            fail++;
        }
        test_integrity(&heap, &fail_cnt, tag++, capacity - i, false, capacity, free, cmp_int_up);
        int* v = hm_heap_extract(&heap);
        free(v);
    }
    check_res(fail == 0, "shrink function shouldn return `none` when shrink fixed-size heap", &fail_cnt, tag++);
    
    hm_heap_free(&heap);

    print_end("HEAP(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("HEAP(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    
    int start_capacity = 64;
    hm_heap heap;
    hm_heap_init_dynamic_grow(&heap, start_capacity, free, cmp_int_up);

    /* push */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_heap_insert(&heap, v);
    }

    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        if (hm_heap_shrink_to_fit(&heap) != hm_heap_ret_suc) {
            fail++;
        }
        check_res(heap.capacity == start_capacity * 2 - i, "the capacity should be equal to size when shrink to fit on a dynamic-grow heap", &fail_cnt, tag++);
        test_integrity(&heap, &fail_cnt, tag++, start_capacity * 2 - i, true, start_capacity * 2 - i, free, cmp_int_up);
        int* v = hm_heap_extract(&heap);
        free(v);
    }
    check_res(fail == 0, "shrink function should return suc when shrink to fit on a dynamic-grow heap", &fail_cnt, tag++);
    
    hm_heap_free(&heap);

    print_end("HEAP(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_fixed_init();               
    ft_dynamic_init();         
    
    ft_fixed_insert();         
    ft_dynamic_insert();       
    
    ft_fixed_peek();           
    ft_dynamic_peek();         
    
    ft_fixed_extract();        
    ft_dynamic_extract();      
    
    ft_fixed_clear();          
    ft_dynamic_clear();        
    
    ft_fixed_free();           
    ft_dynamic_free();        
    
    ft_fixed_build();          
    ft_dynamic_build();        
    
    ft_fixed_rebuild();        
    ft_dynamic_rebuild();      
    
    ft_fixed_judge();          
    ft_dynamic_judge();        
    
    ft_fixed_shrink();         
    ft_dynamic_shrink();       
    
    ft_fixed_shrink_to_fit();  
    ft_dynamic_shrink_to_fit();
}