/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef TEST_HM_QUEUE_H
#define TEST_HM_QUEUE_H

#include "../hm_test_tool.h"

#include <hm_queue.h>

/* This variable can record the total number of failures and it can be used as a return value to check whether the test passed */
extern int all_failure_num;

/* use a macro to replace the repetitive code  */
#define HM_TEST_COUNTER \
    all_failure_num += fail_cnt;

extern void test_integrity(hm_queue* queue, int* fail_cnt, int tag, size_t size, bool dynamic_grow, size_t capacity, hm_free free_val);

extern void function_test();
extern void boundary_test();

#endif
