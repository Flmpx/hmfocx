/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_list.h"

#include <stdlib.h>

static void st_insert_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | STRESS | INSERT TAIL | TYPE: [INT]");

    int v = 666666;
    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            if (hm_list_insert_tail(&list, &v) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums[i], NULL);
        print_run_time("INSERT", start, end, nums[i], nums[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT TAIL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_insert_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | STRESS | INSERT HEAD | TYPE: [INT]");

    int v = 666666;
    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            if (hm_list_insert_head(&list, &v) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums[i], NULL);
        print_run_time("INSERT", start, end, nums[i], nums[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT HEAD | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void st_insert_index() {
    int fail_cnt = 0;
    int tag = 0;


    int v = 666666;
    hm_list list;





    /* insert head */
    print_run("LIST | STRESS | INSERT(HEAD) | TYPE: [INT]");
    
    size_t nums_head[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_head) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();
        for (size_t j = 0; j < nums_head[i]; j++) {
            if (hm_list_insert(&list, &v, 0) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_head[i], NULL);
        print_run_time("INSERT", start, end, nums_head[i], nums_head[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT(HEAD) | TYPE: [INT]\n", fail_cnt);





    /* insert tail */
    print_run("LIST | STRESS | INSERT(TAIL) | TYPE: [INT]");

    size_t nums_tail[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail) / sizeof(size_t);

    fail_cnt = 0;
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();
        for (size_t j = 0; j < nums_tail[i]; j++) {
            if (hm_list_insert(&list, &v, list.size) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_tail[i], NULL);
        print_run_time("INSERT", start, end, nums_tail[i], nums_tail[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT(TAIL) | TYPE: [INT]\n", fail_cnt);
    




    /* insert ++list.size - 1++ */
    print_run("LIST | STRESS | INSERT(TAIL - 1) | TYPE: [INT]");

    size_t nums_tail_sub_1[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail_sub_1) / sizeof(size_t);

    fail_cnt = 0;
    /* this can test the perf of `hm_list_insert` */

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();

        /* Ensure the list.size - 1 > 0 */
        hm_list_insert_tail(&list, &v);
        suc++;

        for (size_t j = 0; j < nums_tail_sub_1[i]; j++) {
            if (hm_list_insert(&list, &v, list.size - 1) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_tail_sub_1[i] + 1, NULL); // because inset a val before insert at tail - 1 with large scale
        print_run_time("INSERT", start, end, nums_tail_sub_1[i], nums_tail_sub_1[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT(TAIL - 1) | TYPE: [INT]\n", fail_cnt);



    
    


    /* insert half of list.size */
    print_run("LIST | STRESS | INSERT(MID) | TYPE: [INT]");

    size_t nums_mid[] = {10000, 50000, 100000};
    cnt = sizeof(nums_mid) / sizeof(size_t);

    fail_cnt = 0;
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        size_t suc = 0;
        clock_t start = clock();
        for (size_t j = 0; j < nums_mid[i]; j++) {
            if (hm_list_insert(&list, &v, list.size / 2) == hm_list_ret_suc) {
                suc++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_mid[i], NULL);
        print_run_time("INSERT", start, end, nums_mid[i], nums_mid[i]);
        check_res(suc == list.size, "the list.size is wrong when insert many vals", &fail_cnt, tag++);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | INSERT(MID) | TYPE: [INT]\n", fail_cnt);
    HM_TEST_COUNTER

}


static void st_get_node() {   
    int fail_cnt = 0;
    int tag = 0;



    int v = 666666;
    hm_list list;
    
    
    
    /* get head */
    print_run("LIST | STRESS | GET HEAD NODE | TYPE: [INT]");
    
    /* the numbers of list cann't too big */
    size_t nums_head[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_head) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_head[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }


        /* get */
        size_t oper_cnt = 10000000;
        int fail_get = 0;
        clock_t start = clock();
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get_node(&list, 0) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_head[i], NULL);
        check_res(fail_get == 0, "the Node that got by get_node function is NULL when get head stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_head[i], oper_cnt);
    }

    print_end("LIST | STRESS | GET HEAD NODE | TYPE: [INT]\n", fail_cnt);







    /* get tail */
    print_run("LIST | STRESS | GET TAIL NODE | TYPE: [INT]");

    size_t nums_tail[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_tail[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* get */
        size_t oper_cnt = 10000000;
        int fail_get = 0;
        clock_t start = clock();
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get_node(&list, list.size - 1) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_tail[i], NULL);
        check_res(fail_get == 0, "the Node that got by get_node function is NULL when get tail stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_tail[i], oper_cnt);
    }
   
    print_end("LIST | STRESS | GET TAIL NODE | TYPE: [INT]\n", fail_cnt);


    
    

    
    /* get mid */
    print_run("LIST | STRESS | GET MID NODE | TYPE: [INT]");

    /* the nums cann't to big because it's time complexity is O(n^2) */
    size_t nums_mid[] = {10000, 50000};
    cnt = sizeof(nums_mid) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_mid[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }
        
        /* get */
        int fail_get = 0;
        clock_t start = clock();
        size_t oper_cnt = 10000;
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get_node(&list, list.size / 2) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_mid[i], NULL);
        check_res(fail_get == 0, "the Node that got by get_node function is NULL when get mid stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_mid[i], oper_cnt);
    }
    
    print_end("LIST | STRESS | GET MID NODE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void st_get() {   
    int fail_cnt = 0;
    int tag = 0;



    int v = 666666;
    hm_list list;



    /* get head */
    print_run("LIST | STRESS | GET HEAD | TYPE: [INT]");

    /* the numbers of list cann't too big */
    size_t nums_head[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_head) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        /* insert */
        for (size_t j = 0; j < nums_head[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }


        /* get */
        size_t oper_cnt = 10000000;
        int fail_get = 0;
        clock_t start = clock();
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get(&list, 0) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_head[i], NULL);
        check_res(fail_get == 0, "the value that got by get function is NULL when get head stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_head[i], oper_cnt);
    }

    print_end("LIST | STRESS | GET HEAD | TYPE: [INT]\n", fail_cnt);







    /* get tail */
    print_run("LIST | STRESS | GET TAIL | TYPE: [INT]");

    size_t nums_tail[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_tail[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* get */
        size_t oper_cnt = 10000000;
        int fail_get = 0;
        clock_t start = clock();
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get(&list, list.size - 1) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_tail[i], NULL);
        check_res(fail_get == 0, "the value that got by get function is NULL when get tail stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_tail[i], oper_cnt);
    }

    print_end("LIST | STRESS | GET TAIL | TYPE: [INT]\n", fail_cnt);

    



    
    
    
    
    /* get mid */
    print_run("LIST | STRESS | GET MID | TYPE: [INT]");

    /* the nums cann't to big because it's time complexity is O(n^2) */
    size_t nums_mid[] = {10000, 50000};
    cnt = sizeof(nums_mid) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_mid[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }
        
        /* get */
        int fail_get = 0;
        clock_t start = clock();
        size_t oper_cnt = 10000;
        for (size_t j = 0; j < oper_cnt; j++) {
            if (hm_list_get(&list, list.size / 2) == NULL) {
                fail_get++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, nums_mid[i], NULL);
        check_res(fail_get == 0, "the value that got by get function is NULL when get mid stress test", &fail_cnt, tag++);
        hm_list_free(&list);
        print_run_time("GET", start, end, nums_mid[i], oper_cnt);
    }
    
    print_end("LIST | STRESS | GET MID | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void st_del_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | STRESS | DEL HEAD | TYPE: [INT]");

    int v = 666666;
    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* del */

        int fail_del = 0;
        
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            if (hm_list_del_head(&list) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 0, NULL);
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del head test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums[i], nums[i]);
        hm_list_free(&list);

    }
    
    print_end("LIST | STRESS | DEL HEAD | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_del_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | STRESS | DEL TAIL | TYPE: [INT]");

    int v = 666666;
    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        /* insert */
        for (size_t j = 0; j < nums[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* del */

        int fail_del = 0;
        
        clock_t start = clock();
        for (size_t j = 0; j < nums[i]; j++) {
            if (hm_list_del_tail(&list) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 0, NULL);
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del tail test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums[i], nums[i]);
        hm_list_free(&list);

    }
    
    print_end("LIST | STRESS | DEL TAIL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void st_del_index() {
    int fail_cnt = 0;
    int tag = 0;



    int v = 666666;
    hm_list list;





    /* del head */
    print_run("LIST | STRESS | DEL(HEAD) | TYPE: [INT]");

    size_t nums_head[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums_head) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_head[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* del */

        int fail_del = 0;
        
        clock_t start = clock();
        for (size_t j = 0; j < nums_head[i]; j++) {
            if (hm_list_del(&list, 0) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 0, NULL);
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del(head) test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums_head[i], nums_head[i]);
        hm_list_free(&list);

    }

    print_end("LIST | STRESS | DEL(HEAD) | TYPE: [INT]\n", fail_cnt);

    






    /* del tail */
    print_run("LIST | STRESS | DEL(TAIL) | TYPE: [INT]");

    size_t nums_tail[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_head[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* del */

        int fail_del = 0;
        
        clock_t start = clock();
        for (size_t j = 0; j < nums_head[i]; j++) {
            if (hm_list_del(&list, list.size - 1) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 0, NULL);
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del(tail) test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums_head[i], nums_head[i]);
        hm_list_free(&list);

    }

    print_end("LIST | STRESS | DEL(TAIL) | TYPE: [INT]\n", fail_cnt);




    
    
    /* del ++list.size - 2 == The one before the last one in list++ */
    print_run("LIST | STRESS | DEL(TAIL - 1) | TYPE: [INT]");
    
    size_t nums_tail_sub_1[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    cnt = sizeof(nums_tail_sub_1) / sizeof(size_t);
    /* this can test the perf of `hm_list_del` */

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);

        /* insert */
        for (size_t j = 0; j < nums_tail_sub_1[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }
    
        /* del */
    
        int fail_del = 0;
        
        clock_t start = clock();
        
        /* the loop count must be limited at `nums_tail_sub_1[i] - 1` because the `index` that pass in when `list.size == 1` */
        for (size_t j = 0; j < nums_tail_sub_1[i] - 1; j++) {
            if (hm_list_del(&list, list.size - 2) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 1, NULL);  // list will remain a Node
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del(tail - 1) test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums_tail_sub_1[i], nums_tail_sub_1[i] - 1);
        hm_list_free(&list);
    
    }

    print_end("LIST | STRESS | DEL(TAIL - 1) | TYPE: [INT]\n", fail_cnt);

    






    /* del at the middle of list */
    print_run("LIST | STRESS | DEL(MID) | TYPE: [INT]");

    size_t nums_mid[] = {10000, 50000, 100000};
    cnt = sizeof(nums_mid) / sizeof(size_t);

    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        
        /* insert */
        for (size_t j = 0; j < nums_mid[i]; j++) {
            hm_list_insert_tail(&list, &v);
        }

        /* del */

        int fail_del = 0;
        
        clock_t start = clock();
        for (size_t j = 0; j < nums_mid[i]; j++) {
            if (hm_list_del(&list, list.size / 2) != hm_list_ret_suc) {
                fail_del++;
            }
        }
        clock_t end = clock();
        test_integrity(&list, &fail_cnt, tag++, 0, NULL);
        check_res(fail_del == 0, "the tag of return isn't suc when run stressful del(middle) test", &fail_cnt, tag++);
        print_run_time("DEL", start, end, nums_mid[i], nums_mid[i]);
        hm_list_free(&list);

    }
    
    print_end("LIST | STRESS | DEL(MID) | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void st_free() {
    int fail_cnt = 0;
    int tag = 0;



    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    
    /* del node (value is located in stack memory of system) test */
    print_run("LIST | STRESS | FREE(ONLY NODE) | TYPE: [INT]");

    int stack_v = 888;
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, NULL);
        
        /* insert */

        for (size_t j = 0; j < nums[i]; j++) {
            hm_list_insert_tail(&list, &stack_v);
        }

        /* free */
        clock_t start = clock();

        hm_list_free(&list);

        clock_t end = clock();

        print_run_time("FREE", start, end, nums[i], nums[i]);

    }

    print_end("LIST | STRESS | FREE(ONLY NODE) | TYPE: [INT]\n", fail_cnt);

    





    
    /* del node and val(val is allocted) test */
    print_run("LIST | STRESS | FREE(NODE & VAL) | TYPE: [INT]");

    fail_cnt = 0;
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, free);
        
        /* insert */

        for (size_t j = 0; j < nums[i]; j++) {
            int* heap_v = (int*)malloc(sizeof(int));
            hm_list_insert_tail(&list, heap_v);
        }

        /* free */
        clock_t start = clock();

        hm_list_free(&list);

        clock_t end = clock();

        print_run_time("FREE", start, end, nums[i], nums[i]);

    }

    print_end("LIST | STRESS | FREE(NODE & VAL) | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}



static void st_sort() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | STRESS | SORT | TYPE: [INT]");


    srand(666);
    hm_list list;
    size_t nums[] = {10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    
    for (int i = 0; i < cnt; i++) {
        hm_list_init(&list, free);

        /* random generate and insert */

        int* vals = (int*)malloc(nums[i] * sizeof(int));

        for (size_t j = 0; j < nums[i]; j++) {
            vals[j] = rand();
            int* v = (int*)malloc(sizeof(int));
            *v = vals[j];
            hm_list_insert_tail(&list, v);
        }

        /* sort */

        qsort(vals, nums[i], sizeof(int), cmp_int_up);

        clock_t start = clock();
        hm_list_sort(&list, cmp_int_up);
        clock_t end = clock();


        /* verify */
        test_integrity(&list, &fail_cnt, tag++, nums[i], free);

        int fail_sort = 0;
        size_t n = 0;
        hm_list_iter iter;
        hm_list_iter_init_head(&iter, &list);

        while (hm_list_iter_has_cur(&iter)) {
            int* v = hm_list_iter_cur(&iter);
            if (*v != vals[n]) {
                fail_sort++;
            }
            n++;
            hm_list_iter_move_next(&iter);
        }
        check_res(fail_sort == 0, "the value is wrong after sort list with many vals", &fail_cnt, tag++);
        
        print_run_time("SORT", start, end, nums[i], nums[i]);

        free(vals);
        hm_list_free(&list);
    }

    print_end("LIST | STRESS | SORT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

void stress_test() {
    st_insert_tail();  
    st_insert_head();  
    st_insert_index(); 
    st_get();          
    st_get_node();     
    st_del_head();     
    st_del_tail();     
    st_del_index();    
    st_free();         
    st_sort();         
}