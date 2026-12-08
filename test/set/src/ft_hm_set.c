/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_set.h"

#include <stdlib.h>
#include <string.h>

static void ft_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | INIT");


    hm_set set_1;
    hm_set_init(&set_1, hash_int_1, cmp_int_up, free);

    check_res(set_1.buckets == NULL, "the buckets isn't NULL", &fail_cnt, tag++);
    check_res(set_1.buckets_status == NULL, "the buckets_status isn't NULL", &fail_cnt, tag++);
    check_res(set_1.cmp_key == cmp_int_up, "pass `cmp_int_up` but set.cmp isn't `cmp_int_up`", &fail_cnt, tag++);
    check_res(set_1.hash_key == hash_int_1, "pass `hash_int_1` but set.hash isn't `hash_int_1`", &fail_cnt, tag++);
    check_res(set_1.free_key == free, "pass `free` for set.free_key but set.free_key isn't `free`", &fail_cnt, tag++);     
    check_res(set_1.len == 0, "set.len isn't 0", &fail_cnt, tag++);
    check_res(set_1.size == 0, "set.size isn't 0", &fail_cnt, tag++);
    test_integrity(&set_1, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    
    hm_set set_2;
    hm_set_init(&set_2, hash_int_1, cmp_int_up, NULL);
    
    check_res(set_2.free_key == NULL, "pass `NULL` but set.free_key isn't `NULL`", &fail_cnt, tag++);
    test_integrity(&set_2, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
    
    
    print_end("SET | FUNC | INIT", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_init_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | INIT RESERVE");


    hm_set set;
    int len = 64;

    
    hm_set_init_reserve(&set, hash_int_1, cmp_int_up, free, len);
    check_res(set.buckets, "the buckets shouldn't be NULL", &fail_cnt, tag++);
    check_res(set.buckets_status, "the buckets_status shouldn't be NULL", &fail_cnt, tag++);
    check_res(set.cmp_key == cmp_int_up, "pass `cmp_int_up` but set.cmp isn't `cmp_int_up`", &fail_cnt, tag++);
    check_res(set.hash_key == hash_int_1, "pass `hash_int_1` but set.hash isn't `hash_int_1`", &fail_cnt, tag++);
    check_res(set.free_key == free, "pass `free` for set.free_key but set.free_key isn't `free`", &fail_cnt, tag++);   
    check_res(set.len == len, "set.len should be len", &fail_cnt, tag++);
    check_res(set.size == 0, "set.size isn't 0", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    hm_set_free(&set);



    
    hm_set_init_reserve(&set, hash_int_1, cmp_int_up, NULL, len);
    check_res(set.free_key == NULL, "pass `NULL` but set.free_key isn't `NULL`", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
    hm_set_free(&set);
    
    
    int s_len = 0;
    int min_len = 17;

    hm_set_init_reserve(&set, hash_int_1, cmp_int_up, NULL, s_len);
    check_res(set.len == 17, "the set.len should be 17 when pass-in len < min_len", &fail_cnt, tag++);
    check_res(set.size == 0, "the set.size should be 0", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL);
    hm_set_free(&set);
    

    print_end("SET | FUNC | INIT RESERVE", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | INSERT | TYPE: [INT]");



    int num = 100;
    int counters[num];
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);
    int fail = 0;
    
    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        /* only return `hm_set_ret_suc` if the function runing correctly */
        if (hm_set_insert(&set, k) != hm_set_ret_suc) {
            fail++;
        }
    }
    check_res(num == set.size, "the size of set is wrong", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free);

    /* verify */
    int fail_no_exist_k = 0;
    int fail_count_k = 0;
    int fail_invalid_k = 0;
    memset(counters, 0, sizeof(counters));

    for (int i = 0; i < set.len; i++) {
        if (set.buckets_status[i] == hm_exist_in_set) {
            int* k = (set.buckets[i].key);
            if (k == NULL) {
                fail_no_exist_k++;
            } else if (*k < 0 || *k >= num) {
                fail_invalid_k++;
            } else {
                if (counters[*k]) {
                    fail_count_k++;
                }
                counters[*k]++;
            }
            
        }
    }
    check_res(fail_count_k == 0, "key in set is repetitive", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "key in set is invalid(out of bound)", &fail_cnt, tag++);
    check_res(fail_no_exist_k == 0, "key in set is NULL", &fail_cnt, tag++);
    
    hm_set_free(&set);


    print_end("SET | FUNC | INSERT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_iter() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | ITERATOR | TYPE: [INT]");



    int num = 100;
    int counters[num];
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    int fail_no_exist_k = 0;
    int fail_count_k = 0;
    int fail_invalid_k = 0;
    int fail_no_exist_e = 0;
    memset(counters, 0, sizeof(counters));
    

    hm_set_iter iter;
    hm_set_iter_init(&iter, &set);
    while (hm_set_iter_has_cur(&iter)) {
        hm_set_entry e = hm_set_iter_cur(&iter);
        if (e.key) {
            int* k = e.key;
                if (k == NULL) {
                    fail_no_exist_k++;
                } else if (*k < 0 || *k >= num) {
                    fail_invalid_k++;
                } else {
                    if (counters[*k]) {
                        fail_count_k++;
                    }
                    counters[*k]++;
                }
        } else {
            fail_no_exist_e++;
        }
        hm_set_iter_move_next(&iter);
    }
    check_res(fail_no_exist_e == 0, "entry is NULL in iterating", &fail_cnt, tag++);
    check_res(fail_count_k == 0, "key in set is repetitive in iterating", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "key in set is invalid(out of bound) in iterating", &fail_cnt, tag++);
    check_res(fail_no_exist_k == 0, "key in set is NULL in iterating", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free);

    hm_set_free(&set);

    
    
    print_end("SET | FUNC | ITERATOR | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | GET | TYPE: [INT]");



    int num = 100;
    int counters[num];
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    
    /* verify valid k */
    int fail_no_exist_k = 0;
    int fail_count_k = 0;
    int fail_invalid_k = 0;
    int fail_no_exist_e = 0;
    memset(counters, 0, sizeof(counters));
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(&set, &i);
        if (e.key) {
            int* k = e.key;
                if (k == NULL) {
                    fail_no_exist_k++;
                } else if (*k < 0 || *k >= num) {
                    fail_invalid_k++;
                } else {
                    if (counters[*k]) {
                        fail_count_k++;
                    }
                    counters[*k]++;
                }
        } else {
            fail_no_exist_e++;
        }

    }
    test_integrity(&set, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free);
    check_res(fail_no_exist_e == 0, "entry is NULL when get valid key", &fail_cnt, tag++);
    check_res(fail_count_k == 0, "key in set is repetitive when get valid key", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "key in set is invalid(out of bound) when get valid key", &fail_cnt, tag++);
    check_res(fail_no_exist_k == 0, "key in set is NULL when get valid key", &fail_cnt, tag++);
    
    
    /* verify invalid key */
    int fail_exist = 0;
    for (int i = num; i < 2 * num; i++) {
        hm_set_entry e = hm_set_get(&set, &i);
        if (e.key) {
            fail_exist++;
        }
    }
    check_res(fail_exist == 0, "entry is valid when get invalid key", &fail_cnt, tag++);

    hm_set_free(&set);


    print_end("SET | FUNC | GET | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | DEL | TYPE: [INT]");



    int num = 100;
    int counters[num];
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    
    /* del half of set */
    int fail_del = 0;
    for (int i = 0; i < num / 2; i++) {
        if (hm_set_del(&set, &i) != hm_set_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "the function should return `hm_set_ret_suc`, but it is not", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num - num / 2, hash_int_1, cmp_int_up, free);

    
    /* verify */
    int fail_no_exist = 0;

    for (int i = 0; i < num / 2; i++) {
        hm_set_entry e = hm_set_get(&set, &i);
        if (e.key) {
            fail_no_exist++;
        }
    }
    check_res(fail_no_exist == 0, "the del entry is still existed in set after del", &fail_cnt, tag++);


    /* verify existed entry */
    int fail_no_exist_k = 0;
    int fail_count_k = 0;
    int fail_invalid_k = 0;
    int fail_no_exist_e = 0;
    memset(counters, 0, sizeof(counters));
    for (int i = num / 2; i < num; i++) {
        hm_set_entry e = hm_set_get(&set, &i);

        if (e.key) {
            int* k = e.key;
                if (k == NULL) {
                    fail_no_exist_k++;
                } else if (*k > num || *k < num / 2) {
                    fail_invalid_k++;
                } else {
                    if (counters[*k]) {
                        fail_count_k++;
                    }
                    counters[*k]++;
                }
        } else {
            fail_no_exist_e++;
        }

    }
    check_res(fail_no_exist_e == 0, "existed entry is NULL after del half of set", &fail_cnt, tag++);
    check_res(fail_count_k == 0, "existed key in set is repetitive after del half of set", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "existed key in set is invalid(out of bound) after del half of set", &fail_cnt, tag++);
    check_res(fail_no_exist_k == 0, "existed key in set is NULL after del half of set", &fail_cnt, tag++);
    
    
    /* del all  */
    for (int i = num / 2; i < num; i++) {
        hm_set_del(&set, &i);
    }
    check_res(set.size == 0, "set.size isn't 0 after del all entrys", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);

    
    /* del empty set */
    int k[] = {2, 3, 2, 100};
    int cnt = sizeof(k) / sizeof(int);

    int fail_del_invalid_k = 0;
    for (int i = 0; i < cnt; i++) {
        if (hm_set_del(&set, &i) != hm_set_ret_none) {
            fail_del_invalid_k++;
        }
    }
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    check_res(fail_del_invalid_k == 0, "the tag of return isn't `hm_set_ret_none` when del some invlaid key in empty set", &fail_cnt, tag++);

    hm_set_free(&set);
    
    
    
    print_end("SET | FUNC | DEL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | SHRINK | TYPE: [INT]");



    int num = 100;
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    /* del some */
    for (int i = 0; i < num; i += 2) {
        hm_set_del(&set, &i);
    }

    
    /* shrink and verify */
    int cnt = 10;
    int fail_shrink = 0;
    int fail_no_shrink = 0;
    int start_s = set.size;
    for (int i = 0; i < cnt; i++) {
        size_t l = set.len, s = set.size;
        hm_set_ret ret = hm_set_shrink(&set);
        if (l < 34 || ((double)s / l) > 0.25) {
            if (ret != hm_set_ret_none) {
                fail_shrink++;
            }
        } else {
            if (ret != hm_set_ret_suc) {
                fail_no_shrink++;
            }
        }
    }
    check_res(set.size == start_s, "the size fo entrys in set is wrong after shrink set", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num / 2, hash_int_1, cmp_int_up, free);
    check_res(fail_shrink == 0, "it shouldn't to shrink set but it do", &fail_cnt, tag++);
    check_res(fail_no_shrink == 0, "it should to shrink set but it not do", &fail_cnt, tag++);
    
    hm_set_free(&set);
    

    print_end("SET | FUNC | SHRINK | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | CLEAR | TYPE: [INT]");



    int num = 100;
    int counters[num];
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    
    /* clear */
    hm_set_clear(&set);

    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);

    
    /* verfiy */
    int fail_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(&set, &i);
        if (e.key) {
            fail_exist++;
        }
    }
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    check_res(fail_exist == 0, "some entry still existed in set after clear this set", &fail_cnt, tag++);


    /* double clear */
    hm_set_clear(&set);

    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);

    
    /* verfiy */
    fail_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(&set, &i);
        if (e.key) {
            fail_exist++;
        }
    }
    test_integrity(&set, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free);
    check_res(fail_exist == 0, "some entry still existed in set after double clear this set", &fail_cnt, tag++);

    hm_set_free(&set);


    print_end("SET | FUNC | CLEAR | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | FREE | TYPE: [INT]");



    int num = 100;
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }


    hm_set_free(&set);
    /* use valgrind to check memory leak */
    

    print_end("SET | FUNC | FREE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | POP | TYPE K:[INT]");
    
    
    srand(666);
    int num = 64;
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i; 
        hm_set_insert(&set, k);
    }


    int flag[num];  // record some key has poped
    memset(flag, 0, sizeof(flag));

    int pop_keys[] = {2, 3, -1, 9, 4 * num, 2 * num, 98, 34, 5201314, 77};
    int cnt = sizeof(pop_keys) / sizeof(int);
    int* pop_k[cnt];    // store poped pointer of key

    int pop_cnt = 0;
    int fail_valid_key = 0;
    int fail_invalid_key = 0;
    
    for (int i = 0; i < cnt; i++) {

        hm_set_entry e = hm_set_pop(&set, &pop_keys[i]);

        int* k = e.key;
        
        if (pop_keys[i] >= 0 && pop_keys[i] < num && flag[pop_keys[i]] == 0) {
            if (k) {
                pop_k[pop_cnt] = k;
                pop_cnt++;
        
                flag[pop_keys[i]] = 1;
            } else {
                /* valid key but invald entry */
                fail_valid_key++;
            }
        } else {
            if (k) {
                /* invalid key but valid entry */
                fail_invalid_key++;
            }
        }
        test_integrity(&set, &fail_cnt, tag++, num - pop_cnt, hash_int_1, cmp_int_up, free);
    }
    check_res(fail_valid_key == 0, "pop with valid key should return valid entry", &fail_cnt, tag++);
    check_res(fail_invalid_key == 0, "pop with invalid key should return invalid entry", &fail_cnt, tag++);
    

    /* verify */
    int fail = 0;
    for (int i = 0; i < pop_cnt; i++) {
        hm_set_iter iter;
        hm_set_iter_init(&iter, &set);
        while (hm_set_iter_has_cur(&iter)) {
            hm_set_entry e = hm_set_iter_cur(&iter);
            if (e.key == pop_k[i]) {
                fail++;
            }
            hm_set_iter_move_next(&iter);
        }
    }
    check_res(fail == 0, "the pop entry shouldn't be existed in set", &fail_cnt, tag++);

    hm_set_free(&set);
    for (int i = 0; i < pop_cnt; i++) {
        free(pop_k[i]);
    }

    print_end("SET | FUNC | POP | TYPE K:[INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_rehash() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("SET | FUNC | REHASH | TYPE K:[INT]");
    
    srand(666);
    int num = 256;
    hm_set set;
    hm_set_init(&set, hash_int_1, cmp_int_up, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }

    /* del half */
    for (int i = 0; i < num / 2; i++) {
        hm_set_del(&set, &i);
    }

    /* Rehash */
    check_res(hm_set_rehash(&set) == hm_set_ret_suc, "rehash function should return suc after del hald of entry", &fail_cnt, tag++);
    test_integrity(&set, &fail_cnt, tag++, num - num / 2, hash_int_1, cmp_int_up, free);

    /* verify entry status */
    int fail = 0;
    for (int i = 0; i < hm_set_len(&set); i++) {
        hm_set_entry_status s = set.buckets_status[i];
        if (s != hm_exist_in_set && s != hm_none_in_set) {
            fail++;
        }
    }
    check_res(fail == 0, "the staus of entry only to be exist or none in set after rehash", &fail_cnt, tag++);

    /* verify the entry */
    int fail_no_exist = 0;
    for (int i = num / 2; i < num; i++) {
        hm_set_entry ep = hm_set_get(&set, &i);
        if (ep.key == NULL) {
            fail_no_exist++;
        }
    }
    check_res(fail_no_exist == 0, "the entry is lost after rehash the set", &fail_cnt, tag++);

    hm_set_free(&set);
    
    print_end("SET | FUNC | REHASH | TYPE K:[INT]", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_init();        
    ft_init_reserve();
    ft_insert();      
    ft_iter();        
    ft_get();         
    ft_pop();         
    ft_del();         
    ft_shrink();      
    ft_rehash();      
    ft_clear();       
    ft_free();        
}