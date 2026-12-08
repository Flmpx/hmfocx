/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef TEST_HM_STR_H
#define TEST_HM_STR_H

#include "../hm_test_tool.h"

#include <hm_str.h>

/* This variable can record the total number of failures and it can be used as a return value to check whether the test passed */
extern int all_failure_num;

/* use a macro to replace the repetitive code  */
#define HM_TEST_COUNTER \
    all_failure_num += fail_cnt;

extern void test_integrity(hm_str* str, int* fail_cnt, int tag, size_t len);


extern void function_test();
extern void boundary_test();
extern void stress_test();

#endif
