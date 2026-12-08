/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_queue.h"

#include <stdlib.h>
#include <stdint.h>

static void bt_oper_empty_fixed_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | BOUNDARY | OPER EMPTY QUEUE | CAPACITY: 64 TYPE: [INT]");

    hm_queue queue;
    int val = 10;

    int capacity = 64;
    
    /* peek */
    hm_queue_init(&queue, capacity, NULL);
    void* pointer = hm_queue_peek(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(pointer == NULL, "the peek front should be NULL when queue is emtpy", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    /* shrink */
    hm_queue_init(&queue, capacity, NULL);
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_none, "shrink function should return none when queue is fixed-size", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_queue_free(&queue);
    
    /* shrink to fit */
    hm_queue_init(&queue, capacity, NULL);
    check_res(hm_queue_shrink_to_fit(&queue) == hm_queue_ret_none, "shrink to fit function should return none when queue is fixed-size", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_queue_free(&queue);
    
    /* dequeue */
    hm_queue_init(&queue, capacity, NULL);
    pointer = hm_queue_deq(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    check_res(pointer == NULL, "the dequeue front should be NULL when queue is emtpy", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    /* clear */
    hm_queue_init(&queue, capacity, NULL);
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    /* double clear */
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    hm_queue_free(&queue);
    
    /* enqueue */
    hm_queue_init(&queue, capacity, NULL);
    hm_queue_enq(&queue, &val);
    test_integrity(&queue, &fail_cnt, tag++, 1, false, capacity, NULL);
    check_res(*(int*)(queue.vals[queue.front]) == val, "the val in queue is wrong when dequeue  a val in a empty queue", &fail_cnt, tag++);
    hm_queue_free(&queue);

    /* free */
    hm_queue_free(&queue);


    print_end("QUEUE(FIXED) | BOUNDARY | OPER EMPTY QUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}


static void bt_oper_empty_dynamic_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | BOUNDARY | OPER EMPTY QUEUE | CAPACITY: 64 TYPE: [INT]");
    


    hm_queue queue;
    int val = 10;

    int capacity = 64;
    
    
    /* peek */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    void* pointer = hm_queue_peek(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(pointer == NULL, "the peek front should be NULL when queue is emtpy", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    /* dequeue */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    pointer = hm_queue_deq(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, NULL);
    check_res(pointer == NULL, "the dequeue front should be NULL when queue is emtpy", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    /* clear */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, NULL);
    /* double clear */
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_queue_free(&queue);
    
    
    /* enqueue */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    hm_queue_enq(&queue, &val);
    test_integrity(&queue, &fail_cnt, tag++, 1, true, capacity, NULL);
    check_res(*(int*)(queue.vals[queue.front]) == val, "the val in queue is wrong when dequeue  a val in a empty queue", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    
    /* free */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    hm_queue_free(&queue);


    /* shrink */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_suc, "shrink should return suc when queue is empty", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, NULL);
    hm_queue_free(&queue);
    
    /* shrink to fit */
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    check_res(hm_queue_shrink_to_fit(&queue) == hm_queue_ret_suc, "shrink to fit should return suc when queue is empty and dynamic-grow", &fail_cnt, tag++);
    check_res(queue.capacity == 0, "the capapcity of queue should be 0 when shrink to fit on empty and dynamic-grow queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, 0, NULL);
    hm_queue_free(&queue);


    print_end("QUEUE(DYNAMIC) | BOUNDARY | OPER EMPTY QUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void bt_oper_full_fixed_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | BOUNDARY | OPER FULL QUEUE | CAPACITY: 64 TYPE: [INT]");
    hm_queue queue;
    int capacity = 64;
    hm_queue_init(&queue, capacity, free);

    /* dequeue to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_queue_enq(&queue, v);
    }

    /* dequeue a val */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_queue_ret ret = hm_queue_enq(&queue, val);
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);
    check_res(ret == hm_queue_ret_full, "dequeue function should return full when deq a val in a fixed-size and full queue", &fail_cnt, tag++);

    int* front = hm_queue_peek(&queue);
    check_res(*front != -1, "the peek val is wrong after dequeue a val in a fixed-size and full queue", &fail_cnt, tag++);

    if (ret == hm_queue_ret_full) {
        free(val);
    }

    /* shrink */
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_none, "shrink function should return none when when queue is full", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);

    hm_queue_free(&queue);



    print_end("QUEUE(FIXED) | BOUNDARY | OPER FULL QUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_oper_full_dynamic_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | BOUNDARY | OPER FULL QUEUE | CAPACITY: 64 TYPE: [INT]");
    


    hm_queue queue;
    int capacity = 64;
    hm_queue_init_dynamic_grow(&queue, capacity, free);

    /* dequeue to full */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_queue_enq(&queue, v);
    }

    /* shrink */
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_none, "shrink function should return none when when queue is full", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, capacity, true, capacity, free);    

    /* dequeue a val */
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_queue_ret ret = hm_queue_enq(&queue, val);
    test_integrity(&queue, &fail_cnt, tag++, capacity + 1, true, capacity, free);
    check_res(ret == hm_queue_ret_suc, "dequeue function should return suc when deq a val in a dynamic and full queue", &fail_cnt, tag++);

    int* front = hm_queue_peek(&queue);
    check_res(*front != -1, "the peek val is wrong after dequeue a val in a dynamic and full queue", &fail_cnt, tag++);


    hm_queue_free(&queue);
    


    print_end("QUEUE(DYNAMIC) | BOUNDARY | OPER FULL QUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_oper_no_capacity_fixed_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | BOUNDARY | NO CAPACITY QUEUE OPER | CAPACITY: 0 TYPE: [INT]");
    hm_queue queue;
    int capacity = 0;
    
    /* enqueue */
    hm_queue_init(&queue, capacity, free);
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_queue_ret ret = hm_queue_enq(&queue, val);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    check_res(ret == hm_queue_ret_full, "it dequeue function should return full when dequeue a val in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    if (ret == hm_queue_ret_full) {
        free(val);
    }
    hm_queue_free(&queue);
    
    
    /* peek */
    hm_queue_init(&queue, capacity, free);
    check_res(hm_queue_peek(&queue) == NULL, "the peek val should be NULL in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    hm_queue_free(&queue);
    
    /* dequeue */
    hm_queue_init(&queue, capacity, free);
    check_res(hm_queue_deq(&queue) == NULL, "the dequeue val should be NULL in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    hm_queue_free(&queue);
    
    /* clear */
    hm_queue_init(&queue, capacity, free);
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    hm_queue_free(&queue);
    
    /* free */
    hm_queue_init(&queue, capacity, free);
    hm_queue_free(&queue);
    
    
    /* shrink */
    hm_queue_init(&queue, capacity, free);
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_none, "shrink function should return none in a 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    hm_queue_free(&queue);
    
    /* shrink to fit */
    hm_queue_init(&queue, capacity, free);
    check_res(hm_queue_shrink_to_fit(&queue) == hm_queue_ret_none, "shrink to fit function should return none in a 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    hm_queue_free(&queue);


    print_end("QUEUE(FIXED) | BOUNDARY | NO CAPACITY QUEUE OPER | CAPACITY: 0 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_oper_no_capacity_dynamic_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | BOUNDARY | NO CAPACITY QUEUE OPER | CAPACITY: 0 TYPE: [INT]");
    

    hm_queue queue;
    int capacity = 0;
    
    /* enqueue */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    int* val = (int*)malloc(sizeof(int));
    *val = -1;
    hm_queue_ret ret = hm_queue_enq(&queue, val);
    test_integrity(&queue, &fail_cnt, tag++, 1, true, capacity, free);
    check_res(ret == hm_queue_ret_suc, "it dequeue function should return suc when dequeue a val in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    hm_queue_free(&queue);
    
    /* peek */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    check_res(hm_queue_peek(&queue) == NULL, "the peek val should be NULL in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, free);
    hm_queue_free(&queue);
    
    /* dequeue */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    int* pointer = hm_queue_deq(&queue);
    check_res(pointer == NULL, "the dequeue val should be NULL in 0-capacity and fixed-size queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, free);
    hm_queue_free(&queue);
    
    /* clear */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    hm_queue_clear(&queue);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, free);
    hm_queue_free(&queue);
    
    /* free */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    hm_queue_free(&queue);
    
    /* shrink */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    check_res(hm_queue_shrink(&queue) == hm_queue_ret_none, "shrink function should return none in a 0-capacity and dynamic-grow queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, free);
    hm_queue_free(&queue);
    
    /* shrink to fit */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    check_res(hm_queue_shrink_to_fit(&queue) == hm_queue_ret_suc, "shrink function should return suc in a 0-capacity and dynamic-grow queue", &fail_cnt, tag++);
    check_res(queue.capacity == 0, "the capacity should be 0 when shrink to fit on 0-capacity and dynamic-grow queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, capacity, free);
    hm_queue_free(&queue);

    print_end("QUEUE(DYNAMIC) | BOUNDARY | NO CAPACITY QUEUE OPER | CAPACITY: 0 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_init_big_capacity_fixed_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | BOUNDARY | INIT BIG CAPACITY QUEUE | TYPE: [INT]");
    


    hm_queue queue;
    hm_queue_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity staack should return error", capacity);
        ret = hm_queue_init(&queue, capacity, free);
        check_res(ret == hm_queue_ret_error, info, &fail_cnt, tag++);
    } 


    print_end("QUEUE(FIXED) | BOUNDARY | INIT BIG CAPACITY QUEUE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void bt_init_big_capacity_dynamic_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY QUEUE | TYPE: [INT]");
    


    hm_queue queue;
    hm_queue_ret ret;
    
    int cnt = 10;
    char info[1001];
    for (size_t i = 1; i <= cnt; i++) {
        size_t capacity = SIZE_MAX / i;
        sprintf(info, "init %zu-capacity queue should return error", capacity);
        ret = hm_queue_init_dynamic_grow(&queue, capacity, free);
        check_res(ret == hm_queue_ret_error, info, &fail_cnt, tag++);
    }



    print_end("QUEUE(DYNAMIC) | BOUNDARY | INIT BIG CAPACITY QUEUE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void bt_enq_and_deq_some_in_fixed_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | BOUNDARY | ENQ AND DEQ SOME | TYPE: [INT]");
    
    int capacity = 64;
    int v = 666;
    hm_queue queue;
    
    hm_queue_init(&queue, capacity, NULL);

    int step_num = 3;
    int repeat_cnt = capacity * 5;

    int fail_enq = 0;
    int fail_deq = 0;
    for (int i = 0; i < repeat_cnt; i++) {

        /* enq */
        for (int j = 0; j < step_num; j++) {
            if (hm_queue_enq(&queue, &v) != hm_queue_ret_suc) {
                fail_enq++;
            }
        }

        /* deq */
        for (int j = 0; j < step_num; j++) {
            if (hm_queue_deq(&queue) != &v) {
                fail_deq++;
            }
        }

    }
    check_res(fail_enq == 0, "enqueue should return suc", &fail_cnt, tag++);
    check_res(fail_deq == 0, "the enq val is wrong", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);
    
    hm_queue_free(&queue);

    print_end("QUEUE(FIXED) | BOUNDARY | ENQ AND DEQ SOME | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_enq_and_deq_some_in_dynamic_queue() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | BOUNDARY | ENQ AND DEQ SOME | TYPE: [INT]");
    
    int capacity = 64;
    int v = 666;
    hm_queue queue;
    
    hm_queue_init_dynamic_grow(&queue, capacity, NULL);
    
    int enq_step_num = 3;
    int deq_step_num = 2;
    int repeat_cnt = capacity * 5;
    
    int fail_enq = 0;
    int fail_deq = 0;
    for (int i = 0; i < repeat_cnt; i++) {
    
        /* enq */
        for (int j = 0; j < enq_step_num; j++) {
            if (hm_queue_enq(&queue, &v) != hm_queue_ret_suc) {
                fail_enq++;
            }
        }
    
        /* deq */
        for (int j = 0; j < deq_step_num; j++) {
            if (hm_queue_deq(&queue) != &v) {
                fail_deq++;
            }
        }
    
    }
    check_res(fail_enq == 0, "enqueue should return suc", &fail_cnt, tag++);
    check_res(fail_deq == 0, "the enq val is wrong", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, repeat_cnt * (enq_step_num - deq_step_num), true, capacity, NULL);
    
    hm_queue_free(&queue);
    
    print_end("QUEUE(DYNAMIC) | BOUNDARY | ENQ AND DEQ SOME | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

void boundary_test() {
    bt_oper_empty_fixed_queue();           
    bt_oper_empty_dynamic_queue();         
    
    bt_oper_full_fixed_queue();            
    bt_oper_full_dynamic_queue();          
    
    bt_oper_no_capacity_fixed_queue();     
    bt_oper_no_capacity_dynamic_queue();   
    
    bt_init_big_capacity_fixed_queue();    
    bt_init_big_capacity_dynamic_queue();  
    
    bt_enq_and_deq_some_in_fixed_queue();  
    bt_enq_and_deq_some_in_dynamic_queue();
}