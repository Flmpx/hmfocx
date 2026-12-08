/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_stack.h"

int all_failure_num = 0;

void test_integrity(hm_stack* stack, int* fail_cnt, int tag, size_t top, bool dynamic_gorwth, size_t capacity, hm_free free_val) {
    /* because the limitation of stack, the integrity test only test these */
    check_res(stack->free_val == free_val, "TEST OF INTEGRITY: stack's free_val is unexpected", fail_cnt, tag);
    check_res(stack->top == top, "TEST OF INTEGRITY: stack's top isn't the expected size", fail_cnt, tag);
    check_res(stack->dynamic_grow == dynamic_gorwth, "TEST OF INTEGRITY: stack'dynamic signal is unexpected", fail_cnt, tag);
    if (!dynamic_gorwth) {
        check_res(stack->capacity == capacity, "TEST OF INTEGRITY: stack's capacity isn't the expected size", fail_cnt, tag);
    }
    check_res(stack->capacity >= stack->top, "TEST OF INTEGRITY: `capacity` should greater than `top`", fail_cnt, tag);
    check_res(!(stack->capacity == 0 && stack->vals != NULL), "stack's capacity is 0, but vals isn't NULL", fail_cnt, tag);
    check_res(!(stack->capacity != 0 && stack->vals == NULL), "stack's capacity isn't 0, but vals is NULL", fail_cnt, tag);
} 


int main()
{
    function_test();
    boundary_test();
    
    return all_failure_num;
}

