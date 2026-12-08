/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_pool.h"

#include <stdint.h>

static void bt_oper_minmax_pageblock_pool() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | BOUNDARY | MIN_MAX__PAGE_BLOCK");


    hm_pool pool;
    size_t blocks_per_page;
    size_t block_size;

    /* blocks_per_page = 0; block_size = sizeof(int) */
    blocks_per_page = 0;
    block_size = sizeof(int);

    hm_pool_init(&pool, block_size, blocks_per_page);

    void* v = hm_pool_block_allocate(&pool);
    check_res(v == NULL, "the v should be NULL when `block_per_page == 0`", &fail_cnt, tag++);
    test_integrity(&pool, 0, &fail_cnt, tag++);
    hm_pool_free(&pool);

    /* block_size = 0; blocks_per_page = 1024; */
    block_size = 0;
    blocks_per_page = 1024;
    hm_pool_init(&pool, block_size, blocks_per_page);
    v = hm_pool_block_allocate(&pool);

    check_res(v == NULL, "the v shouldn be NULL when `block_size == 0`", &fail_cnt, tag++);
    hm_pool_free(&pool);


    /* block_size = SIZE_MAX / 2, blocks_per_page = 1; */
    blocks_per_page = 1;
    block_size = SIZE_MAX / 2;
    hm_pool_init(&pool, block_size, blocks_per_page);

    v = hm_pool_block_allocate(&pool);
    check_res(v == NULL, "the v should be NULL when `block_size` is too big", &fail_cnt, tag++);
    hm_pool_free(&pool);
    
    /* block_size = sizeof(int), blocks_per_page = SIZE_MAX / 2; */

    blocks_per_page = SIZE_MAX / 2;
    block_size = sizeof(int);
    hm_pool_init(&pool, block_size, blocks_per_page);

    v = hm_pool_block_allocate(&pool);
    check_res(v == NULL, "the v should be NULL when `blocks_per_page` is too big", &fail_cnt, tag++);
    hm_pool_free(&pool);


    print_end("POOL | BOUNDARY | MIN_MAX__PAGE_BLOCK", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_free_NULL() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("POOL | BOUNDARY | FREE NULLPTR | BLOCK SIZE: sizeof(int) BLOCKS: 2048");



    /* free a nullptr */
    hm_pool pool;
    hm_pool_init(&pool, sizeof(int), 2048);

    void* v = NULL;
    hm_pool_block_free(&pool, v);


    print_end("POOL | BOUNDARY | FREE NULLPTR | BLOCK SIZE: sizeof(int) BLOCKS: 2048", fail_cnt);
    HM_TEST_COUNTER
}


void boundary_test() {
    bt_oper_minmax_pageblock_pool();
    bt_free_NULL();
}
