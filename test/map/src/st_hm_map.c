/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_map.h"

#include <stdlib.h>

static void st_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | INSERT | TYPE K:[INT] V:[INT]");


    /* type : int */
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        int* k = (int*)malloc(nums[i] * sizeof(int));
        int* v = (int*)malloc(nums[i] * sizeof(int));
        for (size_t j = 0; j < nums[i]; j++) {
            k[j] = j;
            v[j] = j;
        }

        size_t same = 0, suc = 0, fail = 0;

        hm_map map;
        hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            hm_map_ret ret = hm_map_insert(&map, &k[j], &v[j]);
            
            switch (ret) {
                case hm_map_ret_suc: suc++; break;
                case hm_map_ret_error: fail++; break;
                case hm_map_ret_existed: same++; break;
            }

        }
        clock_t end = clock();
        check_res(suc == map.size, "the successful counter is different from map.size", &fail_cnt, tag++);
        check_res(suc + fail + same == nums[i], "the all tag of reurn from map_insert is different from the size of this insert stressful test", &fail_cnt, tag++);
        test_integrity(&map, &fail_cnt, tag++, suc, hash_int_1, cmp_int_up, NULL, NULL);
        print_run_time("INSERT", start, end, nums[i], nums[i]);

        free(k);
        free(v);
        hm_map_free(&map);
    }


    print_end("MAP | STRESS | INSERT | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void st_insert_with_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | INSERT WITH RESERVE | TYPE K:[INT] V:[INT]");


    /* type : int */
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        int* k = (int*)malloc(nums[i] * sizeof(int));
        int* v = (int*)malloc(nums[i] * sizeof(int));
        for (size_t j = 0; j < nums[i]; j++) {
            k[j] = j;
            v[j] = j;
        }
    
        size_t same = 0, suc = 0, fail = 0;
    
        hm_map map;
        hm_map_init_reserve(&map, hash_int_1, cmp_int_up, NULL, NULL, nums[i]);
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            hm_map_ret ret = hm_map_insert(&map, &k[j], &v[j]);
            
            switch (ret) {
                case hm_map_ret_suc: suc++; break;
                case hm_map_ret_error: fail++; break;
                case hm_map_ret_existed: same++; break;
            }
    
        }
        clock_t end = clock();
        check_res(suc == map.size, "the successful counter is different from map.size", &fail_cnt, tag++);
        check_res(suc + fail + same == nums[i], "the all tag of reurn from map_insert is different from the size of this insert stressful test", &fail_cnt, tag++);
        test_integrity(&map, &fail_cnt, tag++, suc, hash_int_1, cmp_int_up, NULL, NULL);
        print_run_time("INSERT WHIT RESERVE", start, end, nums[i], nums[i]);
    
        free(k);
        free(v);
        hm_map_free(&map);
    }


    print_end("MAP | STRESS | INSERT WITH RESERVE | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER
    
}



static void st_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | GET | TYPE K:[INT] V:[INT]");



    /* the value of num cann't greater than 10^9 */
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(int);
    hm_map map;
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

        /* insert */
        for (int j = 0; j < nums[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = j;
            *v = j;
            hm_map_insert(&map, k, v);
        }
                
        /* find existent */
        clock_t start = clock();
        int fail_existed = 0;
        for (int j = 0; j < nums[i]; j++) {
            hm_map_entry* e = hm_map_get_entry(&map, &j);
            if (e == NULL) {
                fail_existed++;
            }
        }
        clock_t end = clock();
        test_integrity(&map, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free, free);
        check_res(fail_existed == 0, "the get function get NULL when key is existent in map", &fail_cnt, tag++);
        print_run_time("GET EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        /* find non-existent */
        int fail_no_existed = 0;
        start = clock();
        for (int j = nums[i]; j < 2 * nums[i]; j++) {
            hm_map_entry* e = hm_map_get_entry(&map, &j);
            if (e) {
                fail_no_existed++;
            }
        }
        end = clock();
        test_integrity(&map, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free, free);
        check_res(fail_no_existed == 0, "the get function get entry when key is non-existent in map", &fail_cnt, tag++);
        print_run_time("GET NON-EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        hm_map_free(&map);

    }


    print_end("MAP | STRESS | GET | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | DEL | TYPE K:[INT] V:[INT]");


    /* the value of num cann't greater than 10^9 */
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(int);
    hm_map map;
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

        /* insert */
        for (int j = 0; j < nums[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = j;
            *v = j;
            hm_map_insert(&map, k, v);
        }
        

        /* del non-existent */
        int fail_del_noexist = 0;
        clock_t start = clock();
        for (int j = nums[i]; j < 2 * nums[i]; j++) {
            hm_map_ret ret = hm_map_del(&map, &j);
            if (ret != hm_map_ret_none) {
                fail_del_noexist++;
            }
        }
        clock_t end = clock();
        test_integrity(&map, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free, free);
        check_res(fail_del_noexist == 0, "del non-existent entry should return none", &fail_cnt, tag++);
        print_run_time("DEL NON-EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        
        /* del existent */
        int fail_del_exist = 0;
        start = clock();
        for (int j = 0; j < nums[i]; j++) {
            hm_map_ret ret = hm_map_del(&map, &j);
            if (ret != hm_map_ret_suc) {
                fail_del_exist++;
            }
        }
        end = clock();
        test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
        check_res(fail_del_exist == 0, "del existent entry should return suc", &fail_cnt, tag++);
        print_run_time("DEL EXISTENT ENTRY", start, end, nums[i], nums[i]);
        
        hm_map_free(&map);

    }
    
    
    print_end("MAP | STRESS | DEL | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | CLEAR (hm_free: free) | TYPE K:[INT] V:[INT]");


    /* the value of num cann't greater than 10^9 */
    int nums_free[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_free) / sizeof(int);
    hm_map map;

    /* clear the map including entry that have power to free the key and value */
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

        /* insert */
        for (int j = 0; j < nums_free[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = j;
            *v = j;
            hm_map_insert(&map, k, v);
        }
        
        /* clear */
        clock_t start = clock();
        
        hm_map_clear(&map);
        
        clock_t end = clock();
        test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
        print_run_time("CLEAR", start, end, nums_free[i], nums_free[i]);
        
        hm_map_free(&map);
        
    }

    print_end("MAP | STRESS | CLEAR (hm_free: free) | TYPE K:[INT] V:[INT]\n", fail_cnt);
    
    



    print_run("MAP | STRESS | CLEAR (hm_free: NULL) | TYPE K:[INT] V:[INT]");

    fail_cnt = 0;
    /* the value of num cann't greater than 10^9 */
    int nums_null[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_null) / sizeof(int);
    /* clear the map including entry that don't have power to free the key and value */
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);

        /* insert */
        int* keys = (int*)malloc(nums_null[i] * sizeof(int));
        int* vals = (int*)malloc(nums_null[i] * sizeof(int));
        
        for (int j = 0; j < nums_null[i]; j++) {
            keys[j] = j;
            vals[j] = j;
            hm_map_insert(&map, &keys[j], &vals[j]);
        }
        
        /* clear */
        clock_t start = clock();

        hm_map_clear(&map);

        clock_t end = clock();
        test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);
        print_run_time("CLEAR", start, end, nums_null[i], nums_null[i]);

        free(keys);
        free(vals);
        hm_map_free(&map);

    }


    print_end("MAP | STRESS | CLEAR (hm_free: NULL) | TYPE K:[INT] V:[INT]\n", fail_cnt);
    HM_TEST_COUNTER

}


static void st_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | FREE (hm_free: free) | TYPE K:[INT] V:[INT]");


    /* the value of num cann't greater than 10^9 */
    int nums_free[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_free) / sizeof(int);
    hm_map map;
    
    /* free the map including entry that have power to free the key and value */
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

        /* insert */
        for (int j = 0; j < nums_free[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = j;
            *v = j;
            hm_map_insert(&map, k, v);
        }
        
        /* free */
        clock_t start = clock();
        
        hm_map_free(&map);
        
        clock_t end = clock();

        print_run_time("FREE", start, end, nums_free[i], nums_free[i]);
        
        
    }
    
    print_end("MAP | STRESS | FREE (hm_free: free) | TYPE K:[INT] V:[INT]\n", fail_cnt);
    



    
    print_run("MAP | STRESS | FREE (hm_free: NULL) | TYPE K:[INT] V:[INT]");
    
    fail_cnt = 0;
    /* the value of num cann't greater than 10^9 */
    int nums_null[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_null) / sizeof(int);
    /* free the map including entry that don't have power to free the key and value */
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    
        /* insert */
        int* keys = (int*)malloc(nums_null[i] * sizeof(int));
        int* vals = (int*)malloc(nums_null[i] * sizeof(int));
        
        for (int j = 0; j < nums_null[i]; j++) {
            keys[j] = j;
            vals[j] = j;
            hm_map_insert(&map, &keys[j], &vals[j]);
        }
        
        /* free */
        clock_t start = clock();
    
        hm_map_free(&map);        
    
        clock_t end = clock();
        
        print_run_time("FREE", start, end, nums_null[i], nums_null[i]);
    
        free(keys);
        free(vals);
    }
    
    
    print_end("MAP | STRESS | FREE (hm_free: NULL) | TYPE K:[INT] V:[INT]\n", fail_cnt);
    HM_TEST_COUNTER

}


static void st_iter() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | STRESS | ITERATOR | TYPE K:[INT] V:[INT]");


    /* the value of num cann't greater than 10^9 */
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(int);
    hm_map map;
    
    for (int i = 0; i < cnt; i++) {
        hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

        /* insert */
        for (int j = 0; j < nums[i]; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = j;
            *v = j * 2;
            hm_map_insert(&map, k, v);
        }
    
        /* itering map */
        hm_map_iter iter;
        hm_map_iter_init(&iter, &map);

        int fail_iter = 0;
        clock_t start = clock();
        while (hm_map_iter_has_cur(&iter)) {
            hm_map_entry e = hm_map_iter_cur(&iter);
            int k = *(int*)(e.key);
            int v = *(int*)(e.val);
            if (v != 2 * k) {
                fail_iter++;
            }
            hm_map_iter_move_next(&iter);
        }
        clock_t end = clock();
        check_res(fail_iter == 0, "the value shoule be twice key", &fail_cnt, tag++);
        test_integrity(&map, &fail_cnt, tag++, nums[i], hash_int_1, cmp_int_up, free, free);
        print_run_time("ITER", start, end, nums[i], nums[i]);
        hm_map_free(&map);

    }
    

    print_end("MAP | STRESS | ITERATOR | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

void stress_test() {
    st_insert();
    st_insert_with_reserve();
    st_get();                
    st_del();                
    st_clear();              
    st_free();               
    st_iter();
}
