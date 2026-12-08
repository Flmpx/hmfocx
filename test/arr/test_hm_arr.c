/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */


#include "test_hm_arr.h"

int all_failure_num = 0;

void test_integrity(hm_arr* arr, int* fail_cnt, int tag, size_t size, bool dynamic_grow, size_t capacity, hm_free free_val) {
    check_res(arr->size == size, "TEST OF INTEGRITY: arr's size isn't the expected size", fail_cnt, tag);
    check_res(arr->dynamic_grow == dynamic_grow, "TEST OF INTEGRITY: arr's dynamic signal is unexpected", fail_cnt, tag);
    check_res(arr->free_val == free_val, "TEST OF INTEGRITY: arr's free_val is unexpected", fail_cnt, tag);
    if (!dynamic_grow) {
        check_res(arr->capacity == capacity, "TEST OF INTEGRITY: arr's capacity isn't the expected size", fail_cnt, tag);
    }
    check_res(arr->capacity >= arr->size, "TEST OF INTEGRITY: `capacity` should greater than `size`", fail_cnt, tag);
    check_res(!(arr->capacity == 0 && arr->vals != NULL), "TEST OF INTEGRITY: arr's capacity is 0, but vals isn't NULL", fail_cnt, tag);
    check_res(!(arr->capacity != 0 && arr->vals == NULL), "TEST OF INTEGRITY: arr's capacity isn't 0, but vals is NULL", fail_cnt, tag);
    
}


int main()
{
    function_test();
    boundary_test();
    
    return all_failure_num;
}

