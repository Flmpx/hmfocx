/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_set.h"

#include <stdlib.h>

static void bt_insert_same() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | BOUNDARY | INSRET SAME ENTRY | TYPE: [INT]");



    int cnt = 1000;
    /* the key is different from every element of keys */
    int keys[] = {100, 200};
    int num = sizeof(keys) / sizeof(int);
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    int fail_ret = 0;
    for (int i = 0; i < num; i++) {

        /* insert a key firstly */
        int* k = (int*)malloc(sizeof(int));
        *k = keys[i];
        hm_set_ret ret = hm_set_insert(&set, k);

        for (int j = 0; j < cnt; j++) {
            k = (int*)malloc(sizeof(int));
            *k = keys[i];
            hm_set_ret ret = hm_set_insert(&set, k);
            if (ret == hm_set_ret_existed) {
                free(k);
            } else {
                fail_ret++;
            }
        }
    }
    check_res(fail_ret == 0, "insert function should return existed when key is repetitive", &fail_cnt, tag++);
    check_res(set.size == num, "insert many some key in set, but set.size is wrong", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);
    
    
    
    print_end("SET | BOUNDARY | INSRET SAME ENTRY | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_empty_set() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | BOUNDARY | OPER EMPTY SET | TYPE: [INT]");



    hm_set set;
    int k = 0;


    /* get */
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    check_res(hm_set_get(&set, &k).key == NULL, "get on empty set should return invalid entry", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);
    
    /* pop */
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    check_res(hm_set_pop(&set, &k).key == NULL, "pop on empty set should return invalid entry", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);
    
    /* del */
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    k = 10;
    check_res(hm_set_del(&set, &k) == hm_set_ret_none, "del on empty set should return none", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);
    
    
    /* iter */
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    hm_set_iter iter;
    hm_set_iter_init(&iter, &set);
    int loop_cnt = 0;
    while (hm_set_iter_has_cur(&iter)) {
        hm_set_iter_cur(&iter);
        loop_cnt++;
        hm_set_iter_move_next(&iter);
    }
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    check_res(loop_cnt == 0, "iterator over empty set should yield zero entrys", &fail_cnt, tag++);
    hm_set_free(&set);

    /* rehash */
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    check_res(hm_set_rehash(&set) == hm_set_ret_suc, "rehash function should return suc when rehash a empty set", &fail_cnt, tag++);
    check_res(hm_set_len(&set) == 0, "the len of set should be 0 after rehash a empty set", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);


    print_end("SET | BOUNDARY | OPER EMPTY SET | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_single_entry_set() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | BOUNDARY | OPER SINGLE ENTRY'S SET | TYPE: [INT]");




    hm_set set;
    int k = 1;
    
    
    /* insert single entry and get */
    hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
    hm_set_insert(&set, &k);
    hm_set_entry e = hm_set_get(&set, &k);
    test_integrity(&set, &fail_cnt, tag++, 1, hash_int_1, cmp_int_up, NULL);
    check_res(*(int*)(e.key) == k, "the key is wrong when run `set_get` on single entry's set", &fail_cnt, tag++);
    hm_set_free(&set);
    
    
    /* insert single entry and pop */
    hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
    hm_set_insert(&set, &k);
    e = hm_set_pop(&set, &k);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
    check_res(*(int*)(e.key) == k, "the key is wrong when run `set_pop` on single entry's set", &fail_cnt, tag++);
    hm_set_free(&set);
    
    
    /* insert single entry and delete it  */
    hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
    hm_set_insert(&set, &k);
    check_res(hm_set_del(&set, &k) == hm_set_ret_suc, "del on single entry's set should return suc", &fail_cnt, tag++);
    check_res(set.size == 0, "set.size should be `zero` after del on single entry's set", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
    hm_set_free(&set);
    
    
    /* insert two indetical keys */
    hm_set_init(&set, hash_int_1, cmp_int_up, NULL);
    hm_set_insert(&set, &k);
    int new_k = k;
    hm_set_insert(&set, &new_k);
    e = hm_set_get(&set, &new_k);
    test_integrity(&set, &fail_cnt, tag++, 1, hash_int_1, cmp_int_up, NULL);
    check_res(e.key == &k, "the key should be old key when insert two indetical keys", &fail_cnt, tag++);
    check_res(set.size == 1, "the set.size should be 1 when insert two indetical keys", &fail_cnt, tag++);
    hm_set_free(&set);
    

    print_end("SET | BOUNDARY | OPER SINGLE ENTRY'S SET | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

void boundary_test() {
    bt_insert_same();  
    bt_oper_empty_set();   
    bt_oper_single_entry_set();
}