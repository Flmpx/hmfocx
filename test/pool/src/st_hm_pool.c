/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_pool.h"

#include <stdlib.h>

static void st_allocate() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | STRESS | ALLOCATE | *BLOCK SIZE: sizeof(int) BLOCKS: 2048* VS *MALLOC*");


    hm_pool pool;
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000, 50000000};
    int cnt = sizeof(nums) / sizeof(int);
    
    for (int i = 0; i < cnt; i++) {
        
        int** pointers = (int**)malloc(nums[i] * sizeof(int*));
        
        hm_pool_init(&pool, sizeof(int), 2048);

        clock_t start_a = clock();
        for (int j = 0; j < nums[i]; j++) {
            pointers[j] = hm_pool_block_allocate(&pool);
            *pointers[j] = 10 + j;
        }
        clock_t end_a = clock();
        test_integrity(&pool, nums[i], &fail_cnt, tag++);

        hm_pool_free(&pool);

        clock_t start_b = clock();
        for (int j = 0; j < nums[i]; j++) {
            pointers[j] = (int*)malloc(sizeof(int));
            *pointers[j] = 10 + j;
        }
        clock_t end_b = clock();

        /* free */
        for (int j = 0; j < nums[i]; j++) {
            free(pointers[j]);
        }
        free(pointers);
        print_speed_vs("Pool", start_a, end_a, "Malloc", start_b, end_b, nums[i], nums[i]);
    }


    print_end("POOL | STRESS | ALLOCATE | *BLOCK SIZE: sizeof(int) BLOCKS: 2048* VS *MALLOC*", fail_cnt);
    HM_TEST_COUNTER

}


static void st_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | STRESS | FREE | *BLOCK SIZE: sizeof(int) BLOCKS: 2048* VS *FREE*");



    hm_pool pool;
    int nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000, 50000000};
    int cnt = sizeof(nums) / sizeof(int);
    
    for (int i = 0; i < cnt; i++) {
        
        int** pointers = (int**)malloc(nums[i] * sizeof(int*));
        
        hm_pool_init(&pool, sizeof(int), 2048);
        
        for (int j = 0; j < nums[i]; j++) {
            pointers[j] = hm_pool_block_allocate(&pool);
            *pointers[j] = 10 + j;
        }
        test_integrity(&pool, nums[i], &fail_cnt, tag++);

        /* pool free */
        clock_t start_a = clock();
        for (int j = 0; j < nums[i]; j++) {
            hm_pool_block_free(&pool, pointers[j]);
        }
        clock_t end_a = clock();
        test_integrity(&pool, 0, &fail_cnt, tag++);


        hm_pool_free(&pool);

        for (int j = 0; j < nums[i]; j++) {
            pointers[j] = (int*)malloc(sizeof(int));
            *pointers[j] = 10 + j;
        }
        
        clock_t start_b = clock();
        /* free */
        for (int j = 0; j < nums[i]; j++) {
            free(pointers[j]);
        }
        clock_t end_b = clock();

        free(pointers);
        print_speed_vs("Pool", start_a, end_a, "Free", start_b, end_b, nums[i], nums[i]);
    }
    

    print_end("POOL | STRESS | FREE | *BLOCK SIZE: sizeof(int) BLOCKS: 2048* VS *FREE*", fail_cnt);
    HM_TEST_COUNTER

}


void stress_test() {
    st_allocate();
    st_free();    
}
