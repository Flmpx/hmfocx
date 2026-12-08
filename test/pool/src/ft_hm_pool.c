/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_pool.h"


static void ft_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | INIT | BLOCK SIZE: sizeof(int) BLOCKS: 1024");

    hm_pool pool;
    int blocks_per_page = 1024;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    test_integrity(&pool, 0, &fail_cnt, tag++);
    check_res(pool.block_size == sizeof(void*), "the block size should is sizeof(void*)", &fail_cnt, tag++);
    check_res(pool.blocks_per_page == blocks_per_page, "the number of blocks per page should is 1024", &fail_cnt, tag++);
    check_res(pool.head_block == NULL, "head_block should be `NULL` after init", &fail_cnt, tag++);
    check_res(pool.head_page == NULL, "head_block should be `NULL` after init", &fail_cnt, tag++);

    
    print_end("POOL | FUNC | INIT | BLOCK SIZE: sizeof(int) BLOCKS: 1024", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_allocate() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | ALLOCATE | BLOCK SIZE: sizeof(int) BLOCKS: 2048");


    hm_pool pool;
    int blocks_per_page = 2048;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);

    int* val = hm_pool_block_allocate(&pool);
    test_integrity(&pool, 1, &fail_cnt, tag++);
    check_res(judge_memory_location(&pool, val) == used_block_in_pool, "the val should be the used block in memory pool", &fail_cnt, tag++);
    check_res(val != NULL, "the allocated block shouldn't be NULL when allocate one block", &fail_cnt, tag++);
    /* because this test exclude free test and `hm_pool_free` should destroy all the memory, so, cancel the free the block */

    int nums = blocks_per_page;
    int* pointers[nums];
    int flag[nums];
    /* allocate more than an page's blocks, **Tip: val still existed** */
    for (int i = 0; i < nums; i++) {
        int* v = hm_pool_block_allocate(&pool);
        *v = flag[i] = i * 10;
        pointers[i] = v;
    }
    test_integrity(&pool, nums + 1, &fail_cnt, tag++);

    /* verify the number of same pointer */
    int fail_same = 0;
    for (int i = 0; i < nums; i++) {
        for (int j = i + 1; j < nums; j++) {
            if (pointers[i] == pointers[j]) {
                fail_same++;
            }
        }
    }
    check_res(fail_same == 0, "the pointer should be different", &fail_cnt, tag++);

    /* verify the pointer got by `hm_pool_block_allocate` */
    int fail_NULL = 0;
    int fail_diff = 0;
    int fail_wrong_location = 0;
    for (int i = 0; i < nums; i++) {
        if (pointers[i] == NULL) {
            fail_NULL++;
        } else if (*(pointers[i]) != flag[i]) {
            fail_diff++;
        }
        if (judge_memory_location(&pool, pointers[i]) != used_block_in_pool) {
            fail_wrong_location++;
        }
    }
    check_res(fail_NULL == 0, "the pointer shoudn't have NULL", &fail_cnt, tag++);
    check_res(fail_diff == 0, "stored value should match the  value in `flag` array", &fail_cnt, tag++);
    check_res(fail_wrong_location == 0, "the val should be the used block in memory pool", &fail_cnt, tag++);

    
    /* verify the pages  */
    int pages = 0;
    hm_pool_page_node* node = pool.head_page;
    while (node) {
        node = node->next;
        pages++;
    }
    check_res(pages == 2, "the number of pages should be 2 when get over the number of blocks per page", &fail_cnt, tag++);

    hm_pool_free(&pool);


    print_end("POOL | FUNC | ALLOCATE | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_get_pages() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | GET PAGES | BLOCK SIZE: sizeof(int) BLOCKS: 2048");


    hm_pool pool;
    int blocks_per_page = 2048;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    int allocate_blocks = 10000;
    int expected_pages = (allocate_blocks + blocks_per_page - 1) / blocks_per_page;
    
    /* allocate */
    for (int i = 0; i < allocate_blocks; i++) {
        hm_pool_block_allocate(&pool);  // the work of free assgin to `hm_pool_free`
    }

    int real_pages = 0;
    hm_pool_page_node* node = pool.head_page;
    while (node) {
        node = node->next;
        real_pages++;
    }
    int get_pages = hm_pool_get_pages(&pool);
    test_integrity(&pool, allocate_blocks, &fail_cnt, tag++);
    check_res(get_pages == real_pages, "the number of page got by get_pages function should be the same the real pages", &fail_cnt, tag++);
    
    hm_pool_free(&pool);
    
    
    print_end("POOL | FUNC | GET PAGES | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_get_bytes() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | GET BYTES | BLOCK SIZE: sizeof(int) BLOCKS: 2048");


    hm_pool pool;
    int blocks_per_page = 2048;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    int allocate_blocks = 10000;
    size_t expected_bytes_per_page = sizeof(hm_pool_page_node) + pool.blocks_per_page * pool.block_size;
    
    /* start  */

    check_res(expected_bytes_per_page == hm_pool_get_bytes_per_page(&pool), "the bytes of every page got by `get_bytes_func` is wrong after init pool", &fail_cnt, tag++);
    
    /* after allocate */
    for (int i = 0; i < allocate_blocks; i++) {
        hm_pool_block_allocate(&pool);  // the work of free assgin to `hm_pool_free`
    }
    
    check_res(expected_bytes_per_page == hm_pool_get_bytes_per_page(&pool), "the bytes of every page got by `get_bytes_func` is wrong after allocate some memory from pool", &fail_cnt, tag++);

    hm_pool_free(&pool);


    print_end("POOL | FUNC | GET BYTES | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_block_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | FREE BLOCK | BLOCK SIZE: sizeof(int) BLOCKS: 2048");


    hm_pool pool;
    int blocks_per_page = 2048;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);

    
    /* the val should be same as the new_val because the pool is use the method of `head_insert list`  */
    int* val = hm_pool_block_allocate(&pool);
    hm_pool_block_free(&pool, val);
    
    /* 0 used */
    test_integrity(&pool, 0, &fail_cnt, tag++);
    int* new_val = hm_pool_block_allocate(&pool);
    check_res(val == new_val, "val should be same as the new_val after a allocate and a free", &fail_cnt, tag++);

    hm_pool_block_free(&pool, new_val);

    int nums = 100;
    int* pointers[nums];

    for (int i = 0; i < nums; i++) {
        pointers[i] = hm_pool_block_allocate(&pool);
    }

    /* free half */
    for (int i = 0; i < nums / 2; i++) {
        hm_pool_block_free(&pool, pointers[i]);
    }
    test_integrity(&pool, nums - nums / 2, &fail_cnt, tag++);

    
    /* verify */
    int fail_freed = 0;
    for (int i = 0; i < nums / 2; i++) {
        if (judge_memory_location(&pool, pointers[i]) != freed_block_in_pool) {
            fail_freed++;
        }
    }
    check_res(fail_freed == 0, "the freed block isn't in freed list of memory pool", &fail_cnt, tag++);
    
    int fail_used = 0;
    
    for (int i = nums / 2; i < nums; i++) {
        if (judge_memory_location(&pool, pointers[i]) != used_block_in_pool) {
            fail_used++;
        }
    }

    check_res(fail_used == 0, "the used block isn't in used area of memory pool", &fail_cnt, tag++);

    
    /* free all */
    for (int i = nums / 2; i < nums; i++) {
        hm_pool_block_free(&pool, pointers[i]);
    }
    test_integrity(&pool, 0, &fail_cnt, tag++);

    /* verify */

    fail_freed = 0;
    for (int i = 0; i < nums; i++) {
        if (judge_memory_location(&pool, pointers[i]) != freed_block_in_pool) {
            fail_freed++;
        }
    }
    check_res(fail_freed == 0, "the freed block isn't in freed list of memory pool", &fail_cnt, tag++);

    hm_pool_free(&pool);
    

    print_end("POOL | FUNC | FREE BLOCK | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | FUNC | FREE CONTAILER | BLOCK SIZE: sizeof(int) BLOCKS: 2048");


    hm_pool pool;
    int blocks_per_page = 2048;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    
    int nums = 1000;
    for (int i = 0; i < nums; i++) {
        hm_pool_block_allocate(&pool); // the work of free assgin to `hm_pool_free`
    }


    /*  **Use valgrind or other tool that can check `leak-memory` to check if there existed memory leak** */
    hm_pool_free(&pool);
    
    
    print_end("POOL | FUNC | FREE CONTAILER | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER   
}

void function_test() {
    ft_init();      
    ft_allocate();  
    ft_get_pages(); 
    ft_get_bytes(); 
    ft_block_free();
    ft_free();      
}
