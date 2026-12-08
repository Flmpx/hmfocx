/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef TEST_HM_POOL_H
#define TEST_HM_POOL_H

#include "../hm_test_tool.h"

#include <hm_pool.h>

/* This variable can record the total number of failures and it can be used as a return value to check whether the test passed */
extern int all_failure_num;

/* use a macro to replace the repetitive code  */
#define HM_TEST_COUNTER \
    all_failure_num += fail_cnt;

extern void test_integrity(hm_pool* pool, size_t used_block_num, int* fail_cnt, int tag);

/* The Location of block */
enum location_block {
    other_block_in_pool,
    freed_block_in_pool,
    used_block_in_pool,
};

extern enum location_block judge_memory_location(hm_pool* pool, void* block);

extern void function_test();
extern void boundary_test();
extern void stress_test();

#endif
