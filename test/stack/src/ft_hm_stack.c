/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_stack.h"

#include <stdlib.h>

static void ft_fixed_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | INIT | CAPACITY: 64");


    /* fixed-size */
    hm_stack stack;
    size_t capacity = 64;
    /* pass in `free` for stack */
    hm_stack_init(&stack, capacity, free);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);

    check_res(stack.capacity == capacity, "the stack's capacity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(stack.dynamic_grow == false, "the stack's dynamic-grow should is `false`", &fail_cnt, tag++);
    check_res(stack.free_val == free, "the stack's free should be `free` when pass in `free` to stack", &fail_cnt, tag++);
    check_res(stack.top == 0, "the stack's top should be 0", &fail_cnt, tag++);
    check_res(stack.vals != NULL, "the stack's vals shouldn't be NULL with a small capacity", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    
    /* pass in NULL for stack */
    
    hm_stack_init(&stack, capacity, NULL);
    check_res(stack.free_val == NULL, "the stack's free should be `NULL` when pass in `NULL` to stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, NULL);

    hm_stack_free(&stack);

    
    print_end("STACK(FIXED) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | INIT | CAPACITY: 64");

    
    /* dynamic-grow */
    hm_stack stack;
    size_t capacity = 64;
    /* pass in `free` for stack */
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, free);

    check_res(stack.capacity == capacity, "the stack's capacity isn't equal to expected capacity", &fail_cnt, tag++);
    check_res(stack.dynamic_grow == true, "the stack's dynamic-grow should is `true`", &fail_cnt, tag++);
    check_res(stack.free_val == free, "the stack's free should be `free` when pass in `free` to stack", &fail_cnt, tag++);
    check_res(stack.top == 0, "the stack's top should be 0", &fail_cnt, tag++);
    check_res(stack.vals != NULL, "the stack's vals shouldn't be NULL with a small capacity", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    
    /* pass in NULL for stack */
    
    hm_stack_init_dynamic_grow(&stack, capacity, NULL);
    check_res(stack.free_val == NULL, "the stack's free should be `NULL` when pass in `NULL` to stack", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, 0, true, capacity, NULL);

    hm_stack_free(&stack);


    print_end("STACK(DYNAMIC) | FUNC | INIT | CAPACITY: 64", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_fixed_push() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | PUSH | CAPACITY: 64 TYPE: [INT]");


    int capacity = 64;
    hm_stack stack;
    hm_stack_init(&stack, capacity, free);
    
    int fail = 0;

    /* push vals, the amount is same as capacity */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) != hm_stack_ret_suc) {
            fail++;
            free(v);
        }
    }
    check_res(fail == 0, "push vals should return suc with a reasonable amount", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);
    /* verify */

    fail = 0;
    int** vals = (int**)stack.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the stack", &fail_cnt, tag++);

    /* push more vals, let it return `full` */
    fail = 0;
    for (int i = capacity; i < 2 * capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) != hm_stack_ret_full) {
            fail++;
        } else {
            free(v);
        }
    }
    check_res(fail == 0, "the push function should reuturn full when push vals beyond the capacity", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);


    fail = 0;
    vals = (int**)stack.vals;
    for (int i = 0; i < capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the stack after push vals beyond the capacity", &fail_cnt, tag++);

    hm_stack_free(&stack);



    print_end("STACK(FIXED) | FUNC | PUSH | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_push() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | PUSH | CAPACITY: 64 TYPE: [INT]");

    
    hm_stack stack;
    int start_capacity = 64;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);

    int fail = 0;
    /* push vals, the amount is same as start_capacity */
    for (int i = 0; i < start_capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) != hm_stack_ret_suc) {
            fail++;
            free(v);
        }
    }
    check_res(fail == 0, "push vals should return suc with a reasonable amount", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, start_capacity, true, start_capacity, free);


    /* verify */
    fail = 0;
    int** vals = (int**)stack.vals;
    for (int i = 0; i < start_capacity; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }
    check_res(fail == 0, "the vals is wrong in the stack", &fail_cnt, tag++);

    /* push more vals */
    fail = 0;
    for (int i = start_capacity; i < 2 * start_capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) != hm_stack_ret_suc) {
            fail++;
            free(v);
        }
    }
    
    check_res(fail == 0, "push function should return suc when push vals beyond the capacity", &fail_cnt, tag++);
    test_integrity(&stack, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);


    /* verify */

    fail = 0;
    vals = (int**)stack.vals;
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = vals[i];
        if (*v != i * 10) {
            fail++;
        }
    }

    check_res(fail == 0, "the vals is wrong in the stack after push vals beyond the capacity", &fail_cnt, tag++);

    hm_stack_free(&stack);


    print_end("STACK(DYNAMIC) | FUNC | PUSH | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_fixed_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | PEEK | CAPACITY: 32 TYPE: [INT]");


    int capacity = 32;
    int num = 0;        // This variable record the real number of stack
    hm_stack stack;
    hm_stack_init(&stack, capacity, free);

    int fail_wrong = 0, fail_null = 0;
    /* push reasonable number of vals */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);

        /* verify */
        num++;

        int* p = hm_stack_peek(&stack);
        test_integrity(&stack, &fail_cnt, tag++, num, false, capacity, free);
        if (p == NULL) {
            fail_null++;
        } else if (*p != (num - 1) * 10) {
            fail_wrong++;
        }
    }
    check_res(fail_null == 0, "the val peeked by the peek function shouldn't be NULL after push some vals to stack", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the val peeked by the peek function is wrong", &fail_cnt, tag++);
    
    /* push beyond the capacity */
    fail_null = fail_wrong = 0;
    for (int i = capacity; i < capacity * 2; i++) {
        int v = i * 10;
        hm_stack_push(&stack, &v);

        /* according the logic, the val shouldn't push to fixed-size and full stack */
        int* p = hm_stack_peek(&stack);
        test_integrity(&stack, &fail_cnt, tag++, num, false, capacity, free);
        if (p == NULL) {
            fail_null++;
        } else if (*p != (num - 1) * 10) {
            fail_wrong++;
        }
    }
    check_res(fail_null == 0, "the val peeked by the peek function shouldn't be NULL after push more vals than the capacity of stack", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the val peeked by the peek function is wrong after push more vals than the capacity of stack", &fail_cnt, tag++);
    hm_stack_free(&stack);


    print_end("STACK(FIXED) | FUNC | PEEK | CAPACITY: 32 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_peek() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | PEEK | CAPACITY: 32 TYPE: [INT]");



    int start_capacity = 32;
    int num = 0;        // This variable record the real number of stack
    hm_stack stack;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);

    
    int fail_wrong = 0, fail_null = 0;
    /* push vals(include beyond the capacity) */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);

        /* verify */
        num++;

        int* p = hm_stack_peek(&stack);
        test_integrity(&stack, &fail_cnt, tag++, num, true, start_capacity, free);
        if (p == NULL) {
            fail_null++;
        } else if (*p != (num - 1) * 10) {
            fail_wrong++;
        }
    }
    check_res(fail_null == 0, "the val peeked by the peek function shouldn't be NULL after push some vals to stack", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the val peeked by the peek function is wrong", &fail_cnt, tag++);


    hm_stack_free(&stack);


    print_end("STACK(DYNAMIC) | FUNC | PEEK | CAPACITY: 32 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_fixed_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | POP | CAPACITY: 8 TYPE: [INT]");


    hm_stack stack;
    int capacity = 8;
    hm_stack_init(&stack, capacity, free);
    /* push reasonable number of vals */
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < capacity; i++) {
        /* push */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            hm_stack_push(&stack, v);
        }

        /* pop and verify */
        int fail = 0;
        for (int j = i; j >= 0; j--) {
            test_integrity(&stack, &fail_cnt, tag++, j + 1, false, capacity, free);
            int* v = hm_stack_pop(&stack);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
    }
    
    check_res(fail_null == 0, "the pop val shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the pop val is wrong when run pop function", &fail_cnt, tag++);

    /* push beyond the capacity of stack */
    fail_null = fail_wrong = 0;
    for (int i = capacity; i < capacity * 2; i++) {
        /* push */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            if (hm_stack_push(&stack, v) == hm_stack_ret_full) {
                free(v);
            }
        }

        /* pop and verify */

        for (int j = capacity - 1; j >= 0; j--) {
            test_integrity(&stack, &fail_cnt, tag++, j + 1, false, capacity, free);
            int* v = hm_stack_pop(&stack);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
    }
    check_res(fail_null == 0, "the pop val shouldn't be NULL after push more vals than the capacity of stack", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the pop val is wrong when run pop function after push more vals than the capacity of stack", &fail_cnt, tag++);
    hm_stack_free(&stack);
    

    print_end("STACK(FIXED) | FUNC | POP | CAPACITY: 8 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | POP | CAPACITY: 8 TYPE: [INT]");


    hm_stack stack;
    int start_capacity = 8;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);
    /* push reasonable number of vals */
    int fail_null = 0, fail_wrong = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        /* push */
        for (int j = 0; j <= i; j++) {
            int* v = (int*)malloc(sizeof(int));
            *v = j * 10;
            hm_stack_push(&stack, v);
        }

        /* pop and verify */
        int fail = 0;
        for (int j = i; j >= 0; j--) {
            test_integrity(&stack, &fail_cnt, tag++, j + 1, true, start_capacity, free);
            int* v = hm_stack_pop(&stack);
            if (v == NULL) {
                fail_null++;
            } else if (*v != j * 10) {
                fail_wrong++;
            }
            free(v);
        }
    }
    check_res(fail_null == 0, "the pop val shouldn't be NULL", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the pop val is wrong when run pop function", &fail_cnt, tag++);

    hm_stack_free(&stack);

    
    print_end("STACK(DYNAMIC) | FUNC | POP | CAPACITY: 8 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_fixed_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]");


    hm_stack stack;
    int capacity = 64;
    hm_stack_init(&stack, capacity, free);

    /* push */
    for (int i = 0; i < capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) == hm_stack_ret_full) {
            free(v);
        }
    }

    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);

    /* clear */
    hm_stack_clear(&stack);

    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);

    int* val = hm_stack_peek(&stack);
    check_res(val == NULL, "the peek top should be NULL after clear the stack", &fail_cnt, tag++);
    
    val = hm_stack_pop(&stack);
    check_res(val == NULL, "the pop top should be NULL after clear the stack", &fail_cnt, tag++);
    
    /* double clear */
    hm_stack_clear(&stack);

    test_integrity(&stack, &fail_cnt, tag++, 0, false, capacity, free);

    val = hm_stack_peek(&stack);
    check_res(val == NULL, "the peek top should be NULL after double clear the stack", &fail_cnt, tag++);
    
    val = hm_stack_pop(&stack);
    check_res(val == NULL, "the pop top should be NULL after double clear the stack", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    

    print_end("STACK(FIXED) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]");


    hm_stack stack;
    int start_capacity = 64;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);

    /* push */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);
    }

    test_integrity(&stack, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    /* clear */
    hm_stack_clear(&stack);

    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, free);

    int* val = hm_stack_peek(&stack);
    check_res(val == NULL, "the peek top should be NULL after clear the stack", &fail_cnt, tag++);
    
    val = hm_stack_pop(&stack);
    check_res(val == NULL, "the pop top should be NULL after clear the stack", &fail_cnt, tag++);

    /* double clear */
    hm_stack_clear(&stack);

    test_integrity(&stack, &fail_cnt, tag++, 0, true, start_capacity, free);

    val = hm_stack_peek(&stack);
    check_res(val == NULL, "the peek top should be NULL after double clear the stack", &fail_cnt, tag++);
    
    val = hm_stack_pop(&stack);
    check_res(val == NULL, "the pop top should be NULL after double clear the stack", &fail_cnt, tag++);

    hm_stack_free(&stack);
    
    
    print_end("STACK(DYNAMIC) | FUNC | CLEAR | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_fixed_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]");


    hm_stack stack;
    int capacity = 64;
    hm_stack_init(&stack, capacity, free);

    /* push */
    for (int i = 0; i < capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        if (hm_stack_push(&stack, v) == hm_stack_ret_full) {
            free(v);
        }
    }
    test_integrity(&stack, &fail_cnt, tag++, capacity, false, capacity, free);

    /* free */
    hm_stack_free(&stack);
    /* use valgrind to check memory leak */
    
    print_end("STACK(FIXED) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_dynamic_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]");


    hm_stack stack;
    int start_capacity = 64;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);

    /* push */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 10;
        hm_stack_push(&stack, v);
    }

    test_integrity(&stack, &fail_cnt, tag++, start_capacity * 2, true, start_capacity, free);

    /* free */
    hm_stack_free(&stack);
    /* use valgrind to check memory leak */

    
    print_end("STACK(DYNAMIC) | FUNC | FREE | CAPACITY: 64 TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_fixed_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | JUDGE | TYPE: [INT]");

    
    int capacity = 64;
    hm_stack stack;
    
    hm_stack_init(&stack, capacity, free);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity + 1; i++) {
        if (i == 0 && hm_stack_is_empty(&stack) == false) {
            fail_empty++;
        }
        if (i == capacity && hm_stack_is_full(&stack) == false) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        if (hm_stack_push(&stack, v) == hm_stack_ret_full) {
            /* it will become full */
            free(v);
        }
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_stack_free(&stack);
    
    print_end("STACK(FIXED) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_dynamic_judge() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]");


    int capacity = 64;
    hm_stack stack;
    
    hm_stack_init_dynamic_grow(&stack, capacity, free);
    int seed = 101;
    srand(seed);

    int fail_full = 0, fail_empty = 0;
    for (int i = 0; i < capacity * 2; i++) {
        if (i == 0 && hm_stack_is_empty(&stack) == false) {
            fail_empty++;
        }
        /* dynamic grow stack shoudn't be full */
        if (hm_stack_is_full(&stack) == true) {
            fail_full++;
        }
        int* v = (int*)malloc(sizeof(int));
        *v = rand();
        hm_stack_push(&stack, v);
    }
    check_res(fail_empty == 0, "the judge empty function is wrong", &fail_cnt, tag++);
    check_res(fail_full == 0, "the judge full function is wrong", &fail_cnt, tag++);

    hm_stack_free(&stack);


    print_end("STACK(DYNAMIC) | FUNC | JUDGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_fixed_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | SHRINK | TYPE: [INT]");
    

    int capacity = 64;
    hm_stack stack;
    hm_stack_init(&stack, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_stack_push(&stack, v);
    }

    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_stack_shrink(&stack) != hm_stack_ret_none) {
            fail++;
        }
        test_integrity(&stack, &fail_cnt, tag++, capacity - i, false, capacity, free);
        int* v = hm_stack_pop(&stack);
        free(v);
    }
    check_res(fail == 0, "shrink function shouldn return `none` when shrink fixed-size stack", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    
    
    print_end("STACK(FIXED) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_dynamic_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]");
    

    int capacity = 64;
    hm_stack stack;
    hm_stack_init_dynamic_grow(&stack, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_stack_push(&stack, v);
    }

    int fail_not_shrink = 0, fail_shrink = 0;
    for (int i = 0; i < capacity; i++) {
        size_t s = hm_stack_size(&stack), c = hm_stack_capacity(&stack);

        hm_stack_ret ret = hm_stack_shrink(&stack);
        if (s >= c / 2 && ret != hm_stack_ret_none) {
            fail_not_shrink++;
        } else if (s < c / 2 && ret != hm_stack_ret_suc) {
            fail_shrink++;
        }
        test_integrity(&stack, &fail_cnt, tag++, capacity - i, true, capacity, free);

        int* v = hm_stack_pop(&stack);
        free(v);
    }
    check_res(fail_not_shrink == 0, "shrink function should return none when `s >= c / 2`", &fail_cnt, tag++);
    check_res(fail_shrink == 0, "shrink function should return suc when `s < c / 2`", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    
    
    print_end("STACK(DYNAMIC) | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_fixed_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    

    int capacity = 64;
    hm_stack stack;
    hm_stack_init(&stack, capacity, free);

    /* push */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_stack_push(&stack, v);
    }

    int fail = 0;
    for (int i = 0; i < capacity; i++) {
        if (hm_stack_shrink_to_fit(&stack) != hm_stack_ret_none) {
            fail++;
        }
        test_integrity(&stack, &fail_cnt, tag++, capacity - i, false, capacity, free);
        int* v = hm_stack_pop(&stack);
        free(v);
    }
    check_res(fail == 0, "shrink to fit function shouldn return `none` when shrink fixed-size stack", &fail_cnt, tag++);
    
    hm_stack_free(&stack);
    
    
    print_end("STACK(FIXED) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_dynamic_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STACK(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]");
    

    int start_capacity = 64;
    hm_stack stack;
    hm_stack_init_dynamic_grow(&stack, start_capacity, free);

    /* push */
    for (int i = 0; i < start_capacity * 2; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_stack_push(&stack, v);
    }

    int fail = 0;
    for (int i = 0; i < start_capacity * 2; i++) {
        if (hm_stack_shrink_to_fit(&stack) != hm_stack_ret_suc) {
            fail++;
        }
        check_res(stack.capacity == start_capacity * 2 - i, "the capacity should be equal to size when shrink to fit on a dynamic-grow stack", &fail, tag++);
        test_integrity(&stack, &fail_cnt, tag++, start_capacity * 2 - i, true, start_capacity * 2 - i, free);
        int* v = hm_stack_pop(&stack);
        free(v);
    }
    check_res(fail == 0, "shrink to fit function should return suc when shrink to fit on a dynamic-grow stack", &fail_cnt, tag++);
    
    hm_stack_free(&stack);

    
    print_end("STACK(DYNAMIC) | FUNC | SHRINK TO FIT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_fixed_init();           
    ft_dynamic_init();         
    
    ft_fixed_push();           
    ft_dynamic_push();         
    
    ft_fixed_peek();           
    ft_dynamic_peek();         
    
    ft_fixed_pop();            
    ft_dynamic_pop();          
    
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