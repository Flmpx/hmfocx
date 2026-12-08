/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_queue.h"

#include <stdlib.h>

static void ft_fixed_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | INIT | CAPACITY: 64");

    hm_queue queue;
    int capacity = 64;    
    /* pass in `free` for queue */
    hm_queue_init(&queue, capacity, free);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);
    
    check_res(queue.capacity == capacity, "the queue's capacity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(queue.dynamic_grow == false, "the queue's dynamic-grow should is `false`", &fail_cnt, tag++);
    check_res(queue.free_val == free, "the queue's free should be `free` when pass in `free` to queue", &fail_cnt, tag++);
    check_res(queue.front == 0, "the queue's front should be 0", &fail_cnt, tag++);
    check_res(queue.rear == 0, "the queue's rear should be 0", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    
    /* pass in NULL for queue */
    hm_queue_init(&queue, capacity, NULL);
    check_res(queue.free_val == NULL, "the queue's free should be `NULL` when pass in `NULL` to queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, NULL);

    hm_queue_free(&queue);

    print_end("QUEUE(FIXED) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | INIT | CAPACITY: 64");

    hm_queue queue;
    int start_capacity = 64;    
    /* pass in `free` for queue */
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, start_capacity, free);
    
    check_res(queue.capacity == start_capacity, "the queue's capacity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(queue.dynamic_grow == true, "the queue's dynamic-grow should is `false`", &fail_cnt, tag++);
    check_res(queue.free_val == free, "the queue's free should be `free` when pass in `free` to queue", &fail_cnt, tag++);
    check_res(queue.front == 0, "the queue's front should be 0", &fail_cnt, tag++);
    check_res(queue.rear == 0, "the queue's rear should be 0", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    
    /* pass in NULL for queue */
    hm_queue_init_dynamic_grow(&queue, start_capacity, NULL);
    check_res(queue.free_val == NULL, "the queue's free should be `NULL` when pass in `NULL` to queue", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, 0, true, start_capacity, NULL);

    hm_queue_free(&queue);
    
    print_end("QUEUE(DYNAMIC) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_enq() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | ENQUEUE | CAPACITY: 64 TYPE: [INT]");


    hm_queue queue;
    int capacity = 64;    
    hm_queue_init(&queue, capacity, free);

    int fail = 0;
    /* enqueue vals , the amount is same as capacity */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) != hm_queue_ret_suc) {
            fail++;
            free(v);
        }
    }
    check_res(fail == 0, "enqueue vals should return suc with a reasonable amount", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);
    
    /* verify */
    
    fail = 0;
    int** vals = (int**)queue.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the queue", &fail_cnt, tag++);
    
    /* enqueue more vals , let it return `full` */
    fail = 0;
    for (int i = capacity; i < 2 * capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) != hm_queue_ret_full) {
            fail++;
        } else {
            free(v);
        }
    }
    check_res(fail == 0, "the enqueue function should reuturn full when enqueue vals beyond the capacity", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);
    

    fail = 0;
    vals = (int**)queue.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the queue after enqueue vals beyond the capacity", &fail_cnt, tag++);
    
    
    hm_queue_free(&queue);
    
    
    print_end("QUEUE(FIXED) | FUNC | ENQUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_dynamic_enq() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | ENQUEUE | CAPACITY: 64 TYPE: [INT]");
    

    hm_queue queue;
    int start_capacity = 64;    
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);

    int fail = 0;
    /* enqueue vals , the amount is same as capacity */
    for (int i = 0; i < start_capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) != hm_queue_ret_suc) {
            fail++;
            free(v);
        }
    }
    check_res(fail == 0, "enqueue vals should return suc with a reasonable amount", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, start_capacity, true, start_capacity, free);
    
    /* verify */
    
    fail = 0;
    int** vals = (int**)queue.vals;
    for (int i = 0; i < start_capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the queue", &fail_cnt, tag++);
    
    /* enqueue more vals , let it return `full` */
    fail = 0;
    for (int i = start_capacity; i < 2 * start_capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) != hm_queue_ret_suc) {
            fail++;
            free(v);
        }
    }
    check_res(fail == 0, "the enqueue function should reuturn suc when enqueue vals beyond the capacity", &fail_cnt, tag++);
    test_integrity(&queue, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    

    fail = 0;
    vals = (int**)queue.vals;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the queue after enqueue vals beyond the capacity", &fail_cnt, tag++);
    
    
    hm_queue_free(&queue);
    

    print_end("QUEUE(DYNAMIC) | FUNC | ENQUEUE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}



static void ft_fixed_deq() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | DEQUEUE | CAPACITY: 8 TYPE: [INT]");
    
    hm_queue queue;
    int capacity = 8;    
    hm_queue_init(&queue, capacity, free);
    /* push reasonable number of vals */
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < capacity; i++) {
        /* enqueue */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            hm_queue_enq(&queue, v);
        }

        /* enqueue and verify */
        for (int j = 0; j <= i; j++) {
            test_integrity(&queue, &fail_cnt, tag++, i + 1 - j, false, capacity, free);
            int* v = hm_queue_deq(&queue);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
        
    }
    check_res(fail_null == 0, "the dequeue val shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the dequeue val is wrong when run dequeue function", &fail_cnt, tag++);
    
    
    /* push beyond the capacity of queue */
    for (int i = capacity; i < capacity * 2; i++) {
        /* enqueue */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            if (hm_queue_enq(&queue, v) == hm_queue_ret_full) {
                free(v);
            }
        }
        
        /* enqueue and verify */
        for (int j = 0; j <= capacity - 1; j++) {
            test_integrity(&queue, &fail_cnt, tag++, capacity - j, false, capacity, free);
            int* v = hm_queue_deq(&queue);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
    }
    check_res(fail_null == 0, "the dequeue val shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the dequeue val is wrong when run dequeue function", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    

    print_end("QUEUE(FIXED) | FUNC | DEQUEUE | CAPACITY: 8 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_deq() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | DEQUEUE | CAPACITY: 8 TYPE: [INT]");
    
    hm_queue queue;
    int start_capacity = 8;    
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);
    /* push reasonable number of vals */
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        /* enqueue */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            hm_queue_enq(&queue, v);
        }

        /* enqueue and verify */
        for (int j = 0; j <= i; j++) {
            test_integrity(&queue, &fail_cnt, tag++, i + 1 - j, true, start_capacity, free);
            int* v = hm_queue_deq(&queue);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
        
    }
    check_res(fail_null == 0, "the dequeue val shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the dequeue val is wrong when run dequeue function", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    

    print_end("QUEUE(DYNAMIC) | FUNC | DEQUEUE | CAPACITY: 8 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}



static void ft_fixed_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | PEEK | CAPACITY: 64 TYPE: [INT]");

    hm_queue queue;
    int capacity = 64;    
    int diff = 10;
    hm_queue_init(&queue, capacity, free);
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < capacity * 2; i++) {
        /* enqueue and dequeue */
        for (int j = 0; j < diff; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = (j + i) * 10;
            if (hm_queue_enq(&queue, v) == hm_queue_ret_full) {
                free(v);
            }
        }
        int* pointer = hm_queue_peek(&queue);
        test_integrity(&queue, &fail_cnt, tag++, (diff > capacity ? capacity : diff), false, capacity, free);
        if (pointer == NULL) {
            fail_null == 0;
        } else if (*pointer != i * 10) {
            fail_wrong++;
        }
        for (int j = 0; j < diff; j++) {
            pointer = hm_queue_deq(&queue);
            free(pointer);
        }
    }

    check_res(fail_null == 0, "the peek value shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the peek value is wrong", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    

    print_end("QUEUE(FIXED) | FUNC | PEEK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | PEEK | CAPACITY: 64 TYPE: [INT]");
    
    hm_queue queue;
    int start_capacity = 64;    
    int diff = 10;
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        /* enqueue and dequeue */
        for (int j = 0; j < diff; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = (j + i) * 10;
            hm_queue_enq(&queue, v);
        }
        int* pointer = hm_queue_peek(&queue);
        test_integrity(&queue, &fail_cnt, tag++, diff, true, start_capacity, free);
        if (pointer == NULL) {
            fail_null == 0;
        } else if (*pointer != i * 10) {
            fail_wrong++;
        }
        for (int j = 0; j < diff; j++) {
            pointer = hm_queue_deq(&queue);
            free(pointer);
        }
    }

    check_res(fail_null == 0, "the peek value shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the peek value is wrong", &fail_cnt, tag++);
    
    hm_queue_free(&queue);
    

    print_end("QUEUE(DYNAMIC) | FUNC | PEEK | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}





static void ft_fixed_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]");

    
    hm_queue queue;
    int capacity = 64;    
    hm_queue_init(&queue, capacity, free);

    /* enqueue */
    for (int i = 0; i < capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) == hm_queue_ret_full) {
            free(v);
        }
    }
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);
    
    /* clear */
    hm_queue_clear(&queue);
    
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);

    int* val = hm_queue_deq(&queue);
    check_res(val == NULL, "the dequeue front val should be NULL after clear the queue", &fail_cnt, tag++);

    val = hm_queue_peek(&queue);
    check_res(val == NULL, "the peek front val should be NULL after clear the queue", &fail_cnt, tag++);

    /* double clear */
    hm_queue_clear(&queue);
    
    test_integrity(&queue, &fail_cnt, tag++, 0, false, capacity, free);

    val = hm_queue_deq(&queue);
    check_res(val == NULL, "the dequeue front val should be NULL after double clear the queue", &fail_cnt, tag++);

    val = hm_queue_peek(&queue);
    check_res(val == NULL, "the peek front val should be NULL after double clear the queue", &fail_cnt, tag++);

    hm_queue_free(&queue);


    print_end("QUEUE(FIXED) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]");

    
    hm_queue queue;
    int start_capacity = 64;    
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);

    /* enqueue */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_queue_enq(&queue, v);
    }

    test_integrity(&queue, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    
    /* clear */
    hm_queue_clear(&queue);
    
    test_integrity(&queue, &fail_cnt, tag++, 0, true, start_capacity, free);

    int* val = hm_queue_deq(&queue);
    check_res(val == NULL, "the dequeue front val should be NULL after clear the queue", &fail_cnt, tag++);

    val = hm_queue_peek(&queue);
    check_res(val == NULL, "the peek front val should be NULL after clear the queue", &fail_cnt, tag++);

    /* double clear */
    hm_queue_clear(&queue);
    
    test_integrity(&queue, &fail_cnt, tag++, 0, true, start_capacity, free);

    val = hm_queue_deq(&queue);
    check_res(val == NULL, "the dequeue front val should be NULL after double clear the queue", &fail_cnt, tag++);

    val = hm_queue_peek(&queue);
    check_res(val == NULL, "the peek front val should be NULL after double clear the queue", &fail_cnt, tag++);

    hm_queue_free(&queue);
    

    print_end("QUEUE(DYNAMIC) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]");
    

    hm_queue queue;
    int capacity = 64;    
    hm_queue_init(&queue, capacity, free);

    /* enqueue */
    for (int i = 0; i < capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_queue_enq(&queue, v) == hm_queue_ret_full) {
            free(v);
        }
    }
    test_integrity(&queue, &fail_cnt, tag++, capacity, false, capacity, free);
    
    /* free */
    hm_queue_free(&queue);
    /* use valgrind to check memory leak */


    print_end("QUEUE(FIXED) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_dynamic_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNMAIC) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]");
    


    hm_queue queue;
    int start_capacity = 64;    
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);

    /* enqueue */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_queue_enq(&queue, v);
    }

    test_integrity(&queue, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);
    
    /* free */
    hm_queue_free(&queue);
    /* use valgrind to check memory leak */


    print_end("QUEUE(DYNAMIC) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | JUDGE | TYPE: [INT]");



    int capacity = 64;
    hm_queue queue;
    
    hm_queue_init(&queue, capacity, free);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity + 1; i++) {
        if (i == 0 && hm_queue_is_empty(&queue) == false) {
            fail_empty++;
        }
        if (i == capacity && hm_queue_is_full(&queue) == false) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        if (hm_queue_enq(&queue, v) == hm_queue_ret_full) {
            /* it will become full */
            free(v);
        }
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_queue_free(&queue);



    print_end("QUEUE(FIXED) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_dynamic_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]");


    
    int capacity = 64;
    hm_queue queue;
    
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity * 2; i++) {
        if (i == 0 && hm_queue_is_empty(&queue) == false) {
            fail_empty++;
        }
        /* dynamic grow queue shoudn't be full */
        if (hm_queue_is_full(&queue) == true) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_queue_enq(&queue, v);
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_queue_free(&queue);



    print_end("QUEUE(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_fixed_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | SHRINK | TYPE: [INT]");
    


    int capacity = 64;
    hm_queue queue;
    hm_queue_init(&queue, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }

    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_queue_shrink(&queue) != hm_queue_ret_none) {
            fail++;
        }
        test_integrity(&queue, &fail_cnt, tag++, capacity - i, false, capacity, free);
        int* v = hm_queue_deq(&queue);
        free(v);
    }
    check_res(fail == 0, "shrink function shouldn return `none` when shrink fixed-size queue", &fail_cnt, tag++);
    
    hm_queue_free(&queue);


    print_end("QUEUE(FIXED) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]");
    


    int capacity = 64;
    hm_queue queue;
    hm_queue_init_dynamic_grow(&queue, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }

    int fail_not_shrink = 0, fail_shrink = 0;
    for (int i = 0; i < capacity; i++) {
        size_t s = hm_queue_size(&queue), c = hm_queue_capacity(&queue);

        hm_queue_ret ret = hm_queue_shrink(&queue);
        if (s >= c / 2 && ret != hm_queue_ret_none) {
            fail_not_shrink++;
        } else if (s < c / 2 && ret != hm_queue_ret_suc) {
            fail_shrink++;
        }
        test_integrity(&queue, &fail_cnt, tag++, capacity - i, true, capacity, free);

        int* v = hm_queue_deq(&queue);
        free(v);
    }
    check_res(fail_not_shrink == 0, "shrink function should return none when `s >= c / 2`", &fail_cnt, tag++);
    check_res(fail_shrink == 0, "shrink function should return suc when `s < c / 2`", &fail_cnt, tag++);
    
    hm_queue_free(&queue);



    print_end("QUEUE(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    


    int capacity = 64;
    hm_queue queue;
    hm_queue_init(&queue, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }

    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_queue_shrink_to_fit(&queue) != hm_queue_ret_none) {
            fail++;
        }
        test_integrity(&queue, &fail_cnt, tag++, capacity - i, false, capacity, free);
        int* v = hm_queue_deq(&queue);
        free(v);
    }
    check_res(fail == 0, "shrink to fit function shouldn return `none` when shrink fixed-size queue", &fail_cnt, tag++);
    
    hm_queue_free(&queue);


    print_end("QUEUE(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("QUEUE(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    


    int start_capacity = 64;
    hm_queue queue;
    hm_queue_init_dynamic_grow(&queue, start_capacity, free);

    /* push */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }

    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        if (hm_queue_shrink_to_fit(&queue) != hm_queue_ret_suc) {
            fail++;
        }
        check_res(queue.capacity == start_capacity * 2 - i, "the capacity should be equal to size when shrink to fit on a dynamic-grow queue", &fail_cnt, tag++);
        test_integrity(&queue, &fail_cnt, tag++, start_capacity * 2 - i, true, start_capacity * 2 - i, free);
        int* v = hm_queue_deq(&queue);
        free(v);
    }
    check_res(fail == 0, "shrink to fit function should return suc when shrink to fit on a dyanmic-grow queue", &fail_cnt, tag++);
    
    hm_queue_free(&queue);

    print_end("QUEUE(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_fixed_init();           
    ft_dynamic_init();         
    
    ft_fixed_enq();            
    ft_dynamic_enq();          
    
    ft_fixed_deq();            
    ft_dynamic_deq();          
    
    ft_fixed_peek();           
    ft_dynamic_peek();         
    
    ft_fixed_clear();          
    ft_dynamic_clear();        
    
    ft_fixed_free();           
    ft_dynamic_free();
    
    ft_fixed_judge();      
    ft_dynamic_judge();
    
    ft_fixed_shrink();         
    ft_dynamic_shrink();       
    
    ft_fixed_shrink_to_fit();  
    ft_dynamic_shrink_to_fit();
}