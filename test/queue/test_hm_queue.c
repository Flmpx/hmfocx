/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_queue.h"

int all_failure_num = 0;


void test_integrity(hm_queue* queue, int* fail_cnt, int tag, size_t size, bool dynamic_grow, size_t capacity, hm_free free_val) {
    /* because the limitation of queue, the integrity test only test these */

    check_res(queue->size == size, "TEST OF INTEGRITY: the queue's size(queue.size) is wrong", fail_cnt, tag);
    size_t real_size;
    if (queue->front <= queue->rear && queue->capacity != queue->size) {
        real_size = queue->rear - queue->front;
    } else {
        real_size = queue->rear + queue->capacity - queue->front;
    }
    check_res(real_size == size, "TEST OF INTEGRITY: the queue.size(get by front and rear) is wrong", fail_cnt, tag);
    check_res(real_size <= queue->capacity, "TEST OF INTEGRITY: `capacity` should greater than `size`", fail_cnt, tag);

    check_res(queue->dynamic_grow == dynamic_grow, "TEST OF INTEGRITY: queue's dynamic signal is unexpected", fail_cnt, tag);
    if (!dynamic_grow) {
        check_res(queue->capacity == capacity, "TEST OF INTEGRITY: queue's capacity is wrong", fail_cnt, tag);
    }
    if (queue->capacity) {
        check_res(queue->front < queue->capacity, "TEST OF INTEGRITY: `capacity` should greater than `front`", fail_cnt, tag);
        check_res(queue->rear < queue->capacity, "TEST OF INTEGRITY: `capacity` should greater than `rear`", fail_cnt, tag);
    } else {
        check_res(queue->front == 0, "TEST OF INTEGRITY: `front` should be 0 when `capacity` is 0", fail_cnt, tag);
        check_res(queue->rear == 0, "TEST OF INTEGRITY: `rear` should be 0 when `capacity` is 0", fail_cnt, tag);
    }

    check_res(!(queue->capacity == 0 && queue->vals != NULL), "TEST OF INTEGRITY: queue's capacity is 0, but vals isn't NULL", fail_cnt, tag);
    check_res(!(queue->capacity != 0 && queue->vals == NULL), "TEST OF INTEGRITY: queue's capacity isn't 0, but vals is NULL", fail_cnt, tag);

    check_res(queue->free_val == free_val, "TEST OF INTEGRITY: queue's free function is wrong", fail_cnt, tag);
}

int main()
{
    function_test();
    boundary_test();
    
    return all_failure_num;
}

