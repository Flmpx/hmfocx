/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_str.h"

int all_failure_num = 0;

void test_integrity(hm_str* str, int* fail_cnt, int tag, size_t len) {
    check_res(str->len == len, "TEST OF INTEGRITY: str's len is unexpected", fail_cnt, tag);
    check_res(str->len <= str->capacity, "TEST OF INTEGRITY: str's `capacity` should be greater than `len`", fail_cnt, tag);

    check_res(str->val != NULL, "TEST OF INTEGRITY: str's val shouldn't be NULL", fail_cnt, tag);
    check_res(str->val[str->len] == '\0', "TEST OF INTEGRITY: str's character at the index of str's len isn't '\\0'", fail_cnt, tag);
}

int main()
{
    function_test();
    boundary_test();
    stress_test();

    return all_failure_num;
}

