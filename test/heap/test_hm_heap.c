/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_heap.h"

int all_failure_num = 0;


void test_integrity(hm_heap* heap, int* fail_cnt, int tag, size_t size, bool dynamic_grow, size_t capacity, hm_free free_val, hm_cmp cmp_val) {

    check_res(heap->size == size, "TEST OF INTEGRITY: the heap's size(heap.size) is wrong", fail_cnt, tag);
    check_res(heap->dynamic_grow == dynamic_grow, "TEST OF INTEGRITY: heap's dynamic signal is unexpected", fail_cnt, tag);
    if (!dynamic_grow) {
        check_res(heap->capacity == capacity, "TEST OF INTEGRITY: the heap's capacity is wrrong", fail_cnt, tag);
    }
    check_res(heap->size <= heap->capacity, "TEST OF INTEGRITY: `capacity` should greater than `size`", fail_cnt, tag);

    check_res(!(heap->capacity == 0 && heap->vals != NULL), "TEST OF INTEGRITY: heap's capacity is 0, but vals isn't NULL", fail_cnt, tag);
    check_res(!(heap->capacity != 0 && heap->vals == NULL), "TEST OF INTEGRITY: heap's capacity isn't 0, but vals is NULL", fail_cnt, tag);

    check_res(heap->free_val == free_val, "TEST OF INTEGRITY: heap's free function is wrong", fail_cnt, tag);
    check_res(heap->cmp_val == cmp_val, "TEST OF INTEGRITY: heap's cmp function is wrong", fail_cnt, tag);

    /* verify logic of heap */

    int fail = 0;
    if (heap->size > 1) {
        for (size_t i = 0; i <= ((heap->size - 1) - 1) / 2; i++) {
            size_t parent = ((heap->size - 1) - 1) / 2 - i;
            size_t l = 2 * parent + 1;
            size_t r = l + 1;
            size_t min;
            if (r < heap->size) {
                min = heap->cmp_val(heap->vals[l], heap->vals[r]) < 0 ? l : r;
            } else {
                min = l;
            }
            if (heap->cmp_val(heap->vals[parent], heap->vals[min]) > 0) {
                fail++;
            }
    
        }
    }

    check_res(fail == 0, "TEST OF INTEGRITY: the structure logic of heap is wrong", fail_cnt, tag);


}







int main()
{
    function_test();
    boundary_test();
    
    return all_failure_num;
}

