/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_set.h"

#include <stdlib.h>

static void st_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | INSERT RANDOM | TYPE: [INT]");



    /* type : int */
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        int* k = (int*)malloc(nums[i] * sizeof(int));
        for (size_t j = 0; j < nums[i]; j++) {
            k[j] = j;
        }

        size_t same = 0, suc = 0, fail = 0;

        hm_set set;
        hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            hm_set_ret ret = hm_set_insert(&set, &k[j]);
            
            switch (ret) {
                case hm_set_ret_suc: suc++; break;
                case hm_set_ret_error: fail++; break;
                case hm_set_ret_existed: same++; break;
            }

        }
        clock_t end = clock();
        check_res(suc == set.size, "the successful counter is different from set.size", &fail_cnt, tag++);
        check_res(suc + fail + same == nums[i], "the all tag of reurn from set_insert is different from the size of this insert stressful test", &fail_cnt, tag++);
        test_integrity(&set, &fail_cnt, tag++, suc, hash_int_1, cmp_int_up, NULL);
        print_run_time("INSERT", start, end, nums[i], nums[i]);

        free(k);
        hm_set_free(&set);
    }



    print_end("SET | STRESS | INSERT RANDOM | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void st_insert_with_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | INSERT WITH RESERVE | TYPE K:[INT] V:[INT]");



    /* type : int */
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        int* k = (int*)malloc(nums[i] * sizeof(int));
        for (size_t j = 0; j < nums[i]; j++) {
            k[j] = j;
        }
    
        size_t same = 0, suc = 0, fail = 0;
    
        hm_set set;
        hm_set_init_reserve(&set, hash_int_1, cmp_int_up, NULL, nums[i]);
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            hm_set_ret ret = hm_set_insert(&set, &k[j]);
            
            switch (ret) {
                case hm_set_ret_suc: suc++; break;
                case hm_set_ret_error: fail++; break;
                case hm_set_ret_existed: same++; break;
            }
    
        }
        clock_t end = clock();
        check_res(suc == set.size, "the successful counter is different from set.size", &fail_cnt, tag++);
        check_res(suc + fail + same == nums[i], "the all tag of reurn from set_insert is different from the size of this insert stressful test", &fail_cnt, tag++);
        test_integrity(&set, &fail_cnt, tag++, suc, hash_int_1, cmp_int_up, NULL);
        print_run_time("INSERT WHIT RESERVE", start, end, nums[i], nums[i]);
    
        free(k);
        hm_set_free(&set);
    }



    print_end("SET | STRESS | INSERT WITH RESERVE | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void st_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | GET | TYPE: [INT]");




    /* the value of num cann't greater than 10^9 */
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(int);
    hm_set set;
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, free);

        /* insert */
        for (int j = 0; j < nums[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            *k = j;
            hm_set_insert(&set, k);
        }
                
        /* find existent */
        clock_t start = clock();
        int fail_existed = 0;
        for (int j = 0; j < nums[i]; j++) {
            hm_set_entry e = hm_set_get(&set, &j);
            if (e.key == NULL) {
                fail_existed++;
            }
        }
        clock_t end = clock();
        test_integrity(&set, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free);
        check_res(fail_existed == 0, "the get function get NULL when key is existent in set", &fail_cnt, tag++);
        print_run_time("GET EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        /* find non-existent */
        int fail_no_existed = 0;
        start = clock();
        for (int j = nums[i]; j < 2 * nums[i]; j++) {
            hm_set_entry e = hm_set_get(&set, &j);
            if (e.key) {
                fail_no_existed++;
            }
        }
        end = clock();
        test_integrity(&set, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free);
        check_res(fail_no_existed == 0, "the get function get entry when key is non-existent in set", &fail_cnt, tag++);
        print_run_time("GET NON-EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        hm_set_free(&set);

    }


    print_end("SET | STRESS | GET | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | DEL | TYPE: [INT]");



    /* the value of num cann't greater than 10^9 */
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(int);
    hm_set set;
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, free);

        /* insert */
        for (int j = 0; j < nums[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            *k = j;
            hm_set_insert(&set, k);
        }
                
        /* del non-existent */
        int fail_del_noexist = 0;
        clock_t start = clock();
        for (int j = nums[i]; j < 2 * nums[i]; j++) {
            hm_set_ret ret = hm_set_del(&set, &j);
            if (ret != hm_set_ret_none) {
                fail_del_noexist++;
            }
        }
        clock_t end = clock();
        test_integrity(&set, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free);
        check_res(fail_del_noexist == 0, "del non-existent entry should return none", &fail_cnt, tag++);
        print_run_time("DEL NON-EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        /* del existent */
        int fail_del_exist = 0;
        start = clock();
        for (int j = 0; j < nums[i]; j++) {
            hm_set_ret ret = hm_set_del(&set, &j);
            if (ret != hm_set_ret_suc) {
                fail_del_exist++;
            }
        }
        end = clock();
        test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
        check_res(fail_del_exist == 0, "del existent entry should return suc", &fail_cnt, tag++);
        print_run_time("DEL EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        hm_set_free(&set);

    }



    print_end("SET | STRESS | DEL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | CLEAR (hm_free: free) | TYPE: [INT]");



    /* the value of num cann't greater than 10^9 */
    int nums_free[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_free) / sizeof(int);
    hm_set set;

    /* clear the set including entry that have power to free the key */
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, free);

        /* insert */
        for (int j = 0; j < nums_free[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            *k = j;
            hm_set_insert(&set, k);
        }
        
        /* clear */
        clock_t start = clock();
        
        hm_set_clear(&set);
        
        clock_t end = clock();
        test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
        print_run_time("CLEAR", start, end, nums_free[i], nums_free[i]);
        
        hm_set_free(&set);
        
    }

    print_end("SET | STRESS | CLEAR (hm_free: free) | TYPE: [INT]\n", fail_cnt);

    



    
    print_run("SET | STRESS | CLEAR (hm_free: NULL) | TYPE: [INT]");

    fail_cnt = 0;
    /* the value of num cann't greater than 10^9 */
    int nums_null[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_null) / sizeof(int);
    /* clear the set including entry that don't have power to free the key */
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, NULL);

        /* insert */
        int* keys = (int*)malloc(nums_null[i] * sizeof(int));
        
        for (int j = 0; j < nums_null[i]; j++) {
            keys[j] = j;
            hm_set_insert(&set, &keys[j]);
        }
        
        /* clear */
        clock_t start = clock();

        hm_set_clear(&set);

        clock_t end = clock();
        test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
        print_run_time("CLEAR", start, end, nums_null[i], nums_null[i]);

        free(keys);
        hm_set_free(&set);

    }
    
    
    print_end("SET | STRESS | CLEAR (hm_free: NULL) | TYPE: [INT]\n", fail_cnt);
    HM_TEST_COUNTER

}


static void st_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | STRESS | FREE (hm_free: free) | TYPE: [INT]");



    /* the value of num cann't greater than 10^9 */
    int nums_free[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_free) / sizeof(int);
    hm_set set;
    
    /* free the set including entry that have power to free the key */
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, free);

        /* insert */
        for (int j = 0; j < nums_free[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            *k = j;
            hm_set_insert(&set, k);
        }
        
        /* free */
        clock_t start = clock();
        
        hm_set_free(&set);
        
        clock_t end = clock();
        
        print_run_time("FREE", start, end, nums_free[i], nums_free[i]);
        
        
    }
    
    print_end("SET | STRESS | FREE (hm_free: free) | TYPE: [INT]\n", fail_cnt);

    




    print_run("SET | STRESS | FREE (hm_free: NULL) | TYPE: [INT]");
    
    fail_cnt = 0;
    /* the value of num cann't greater than 10^9 */
    int nums_null[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_null) / sizeof(int);
    /* free the set including entry that don't have power to free the key */
    
    for (int i = 0; i < cnt; i++) {
        hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
    
        /* insert */
        int* keys = (int*)malloc(nums_null[i] * sizeof(int));
        
        for (int j = 0; j < nums_null[i]; j++) {
            keys[j] = j;
            hm_set_insert(&set, &keys[j]);
        }
        
        /* free */
        clock_t start = clock();
    
        hm_set_free(&set);        
    
        clock_t end = clock();
        
        print_run_time("FREE", start, end, nums_null[i], nums_null[i]);
    
        free(keys);
    }



    print_end("SET | STRESS | FREE (hm_free: NULL) | TYPE: [INT]\n", fail_cnt);
    HM_TEST_COUNTER

}

void stress_test() {
    st_insert();             
    st_insert_with_reserve();
    st_get();                
    st_del();                
    st_clear();              
    st_free();
}