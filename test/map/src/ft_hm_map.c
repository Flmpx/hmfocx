/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_map.h"

#include <stdlib.h>
#include <string.h>

static void ft_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | INIT");


    hm_map map_1;
    hm_map_init(&map_1, hash_int_1, cmp_int_up, free, free);

    check_res(map_1.buckets == NULL, "the buckets isn't NULL", &fail_cnt, tag++);
    check_res(map_1.buckets_status == NULL, "the buckets_status isn't NULL", &fail_cnt, tag++);
    check_res(map_1.cmp_key == cmp_int_up, "pass `cmp_int_up` but map.cmp isn't `cmp_int_up`", &fail_cnt, tag++);
    check_res(map_1.hash_key == hash_int_1, "pass `hash_int_1` but map.hash isn't `hash_int_1`", &fail_cnt, tag++);
    check_res(map_1.free_key == free, "pass `free` for map.free_key but map.free_key isn't `free`", &fail_cnt, tag++);   
    check_res(map_1.free_val == free, "pass `free` for map.free_val but map.free_val isn't `free`", &fail_cnt, tag++);   
    check_res(map_1.len == 0, "map.len isn't 0", &fail_cnt, tag++);
    check_res(map_1.size == 0, "map.size isn't 0", &fail_cnt, tag++);
    test_integrity(&map_1, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    
    hm_map map_2;
    hm_map_init(&map_2, hash_int_1, cmp_int_up, NULL, NULL);
    
    check_res(map_2.free_key == NULL, "pass `NULL` but map.free_key isn't `NULL`", &fail_cnt, tag++);
    check_res(map_2.free_val == NULL, "pass `NULL` but map.free_val isn't `NULL`", &fail_cnt, tag++);
    test_integrity(&map_2, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);
    
    
    print_end("MAP | FUNC | INIT", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_init_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | INIT RESERVE");


    hm_map map;
    int len = 64;
    
    hm_map_init_reserve(&map, hash_int_1, cmp_int_up, free, free, len);
    check_res(map.buckets, "the buckets shouldn't be NULL", &fail_cnt, tag++);
    check_res(map.buckets_status, "the buckets_status shouldn't be NULL", &fail_cnt, tag++);
    check_res(map.cmp_key == cmp_int_up, "pass `cmp_int_up` but map.cmp isn't `cmp_int_up`", &fail_cnt, tag++);
    check_res(map.hash_key == hash_int_1, "pass `hash_int_1` but map.hash isn't `hash_int_1`", &fail_cnt, tag++);
    check_res(map.free_key == free, "pass `free` for map.free_key but map.free_key isn't `free`", &fail_cnt, tag++);   
    check_res(map.free_val == free, "pass `free` for map.free_val but map.free_val isn't `free`", &fail_cnt, tag++);   
    check_res(map.len == len, "map.len should be len", &fail_cnt, tag++);
    check_res(map.size == 0, "map.size isn't 0", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);


    hm_map_init_reserve(&map, hash_int_1, cmp_int_up, NULL, NULL, len);
    check_res(map.free_key == NULL, "pass `NULL` but map.free_key isn't `NULL`", &fail_cnt, tag++);
    check_res(map.free_val == NULL, "pass `NULL` but map.free_val isn't `NULL`", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);    
    hm_map_free(&map);
    
    int s_len = 0;
    int min_len = 17;
    hm_map_init_reserve(&map, hash_int_1, cmp_int_up, NULL, NULL, s_len);
    check_res(map.len == 17, "the map.len should be 17 when pass-in len < min_len", &fail_cnt, tag++);
    check_res(map.size == 0, "the map.size should be 0", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_free(&map);
    

    print_end("MAP | FUNC | INIT RESERVE", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | INSERT | TYPE K:[INT] V:[INT]");


    int num = 100;
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    int fail = 0;
    int flag[num];
    
    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        /* only return `hm_map_ret_suc` if the function runing correctly */
        if (hm_map_insert(&map, k, v) != hm_map_ret_suc) {
            fail++;
        }
    }
    check_res(num == map.size, "the size of map is wrong", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);

    /* verify */
    int fail_invalid_k = 0;
    int fail_diff_v = 0;
    for (int i = 0; i < map.len; i++) {
        if (map.buckets_status[i] == hm_exist_in_map) {
            int k = *(int*)(map.buckets[i].key);
            int v = *(int*)(map.buckets[i].val);
            if (k < 0 || k >= num) {
                fail_invalid_k++;
            } else {
                if (v != flag[k]) {
                    fail_diff_v++;
                }
            }
        }
    }
    check_res(fail_diff_v == 0, "value in map is wrong", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "key in map is wrong", &fail_cnt, tag++);
    hm_map_free(&map);

    
    print_end("MAP | FUNC | INSERT | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_iter() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | ITERATOR | TYPE K:[INT] V:[INT]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }

    int fail_invalid_k = 0;
    int fail_diff_v = 0;

    hm_map_iter iter;
    hm_map_iter_init(&iter, &map);
    while (hm_map_iter_has_cur(&iter)) {
        hm_map_entry e = hm_map_iter_cur(&iter);
        int* k = e.key;
        int* v = e.val;
        if (*k >= num || *k < 0) {
            fail_invalid_k++;
        } else {
            if (*v != flag[*k]) {
                fail_diff_v++;
            }
        }
        hm_map_iter_move_next(&iter);
    }

    check_res(fail_invalid_k == 0, "the k got by iter_map is invalid ", &fail_cnt, tag++);
    check_res(fail_diff_v == 0, "the v of k is wrong got by iter_map", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);

    hm_map_free(&map);

    
    print_end("MAP | FUNC | ITERATOR | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | GET | TYPE K:[INT] V:[INT]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }


    /* verify valid k */
    int fail_no_existed = 0;
    int fail_diff_v = 0;
    int fail_invalid_k = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        int* k = e.key;
        int* v = e.val;
        if (k && v) {
            
            if (*k != i) {
                fail_invalid_k++;
            } else {
                if (*v != flag[i]) {
                    fail_diff_v++;
                }
            }
        } else {
            fail_no_existed++;
        }

    }
    check_res(fail_no_existed == 0, "the function of `hm_map_get` return NULL when get entry of valid key", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "the key of entry got by `hm_map_get` is different from key that needs to be request", &fail_cnt, tag++);
    check_res(fail_diff_v == 0, "val got by `hm_map_get` is wrong", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    
    /* verify invalid key */
    int fail_exist = 0;
    for (int i = num; i < 2 * num; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        if (e.key || e.val) {
            fail_exist++;
        }
    }
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    check_res(fail_exist == 0, "the entry return by `hm_map_get` is NULL when key is invalid, but is not", &fail_cnt, tag++);

    hm_map_free(&map);

    
    
    print_end("MAP | FUNC | GET | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_get_entry() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | GET ENTRY | TYPE K:[INT] V:[INT]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }
    
    /* verify valid k */
    int fail_no_existed = 0;
    int fail_diff_v = 0;
    int fail_invalid_k = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        if (e) {
            int* k = e->key;
            int* v = e->val;
            
            if (*k != i) {
                fail_invalid_k++;
            } else {
                if (*v != flag[i]) {
                    fail_diff_v++;
                }
            }
        } else {
            fail_no_existed++;
        }

    }
    check_res(fail_no_existed == 0, "the function of `hm_map_get` return NULL when get entry of valid key", &fail_cnt, tag++);
    check_res(fail_invalid_k == 0, "the key of entry got by `hm_map_get` is different from key that needs to be request", &fail_cnt, tag++);
    check_res(fail_diff_v == 0, "val got by `hm_map_get` is wrong", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    
    /* verify invalid key */
    int fail_exist = 0;
    for (int i = num; i < 2 * num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        if (e) {
            fail_exist++;
        }
    }
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    check_res(fail_exist == 0, "the entry return by `hm_map_get` is NULL when key is invalid, but is not", &fail_cnt, tag++);
    
    hm_map_free(&map);

    
    print_end("MAP | FUNC | GET ENTRY| TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_change() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | CHANGE | TYPE K:[INT] V:[INT] / K:[INT] V:[STR]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* change with get */

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }

    /* change */
    int diff = 99;
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        flag[i] += diff;
        *(int*)(e.val) += diff;
    }
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);

    /* verify  */
    int fail_diff = 0;
    int fail_no_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        int* k = e.key;
        int* v = e.val;
        if (k && v) {
            if (*v != flag[i]) {
                fail_diff++;
            }
        } else {
            fail_no_exist++;
        }
    }
    check_res(fail_diff == 0, "the val is wrong after change all vals with `get`", &fail_cnt, tag++);
    check_res(fail_no_exist == 0, "the entry is not found after change with `get`", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);


    /* change with get_entry */
    
    char* start_str[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg", "hhhhhhhh"};
    char* end_str[] = {"hahahahaha", "lalalalala", "mamamamama", "mimimimimi", "xixixixixi", "sososososo", "fufufufufu", "kikikikiki"};

    hm_map_init(&map, hash_int_1, cmp_int_up, free, NULL);
    num = sizeof(end_str) / sizeof(end_str);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_map_insert(&map, k, start_str[i]);
    }

    /* change  */
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        e->val = end_str[i];
    }
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, NULL);

    /* verify */
    fail_diff = fail_no_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        if (e == NULL) {
            fail_no_exist++;
        } else if (strcmp(e->val, end_str[i])) {
            fail_diff++;
        }
    }
    check_res(fail_diff == 0, "the val is wrong after change all vals with `get_pointer`", &fail_cnt, tag++);
    check_res(fail_no_exist == 0, "the entry is not found after change with `get_pointer`", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, NULL);
    
    hm_map_free(&map);

    
    print_end("MAP | FUNC | CHANGE | TYPE K:[INT] V:[INT] / K:[INT] V:[STR]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | DEL | TYPE K:[INT] V:[INT]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }
    
    /* del half of map */
    int fail_del = 0;
    for (int i = 0; i < num / 2; i++) {
        if (hm_map_del(&map, &i) != hm_map_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "the function should return `hm_map_ret_suc`, but it is not", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num - num / 2, hash_int_1, cmp_int_up, free, free);

    
    /* verify */
    int fail_no_exist = 0;
    for (int i = 0; i < num / 2; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        if (e.key || e.val) {
            fail_no_exist++;
        }
    }
    check_res(fail_no_exist == 0, "the del entry is still existed in map after del", &fail_cnt, tag++);

    /* verify existed entry */
    int fail_exist = 0;
    int fail_diff_v = 0;
    for (int i = num / 2; i < num; i++) {
        hm_map_entry e = hm_map_get(&map, &i);
        if (e.key && e.val) {
            int* v = e.val;
            if (*v != flag[i]) {
                fail_diff_v++;
            }
        } else {
            fail_exist++;
        }
    }
    check_res(fail_diff_v == 0, "the existed entry's val is wrong after del half of map", &fail_cnt, tag++);
    check_res(fail_exist == 0, "the existed entry become NULL in map after del half of map", &fail_cnt, tag++);
    
    /* del all  */
    for (int i = num / 2; i < num; i++) {
        hm_map_del(&map, &i);
    }
    check_res(map.size == 0, "map.size isn't 0 after del all entrys", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    
    
    /* del empty map */
    int k[] = {2, 3, 2, 100};
    int cnt = sizeof(k) / sizeof(int);
    int fail_del_invalid_k = 0;

    for (int i = 0; i < cnt; i++) {
        if (hm_map_del(&map, &i) != hm_map_ret_none) {
            fail_del_invalid_k++;
        }
    }
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    check_res(fail_del_invalid_k == 0, "the tag of return isn't `hm_map_ret_none` when del some invlaid key in empty map", &fail_cnt, tag++);

    hm_map_free(&map);
    
    
    print_end("MAP | FUNC | DEL | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | SHRINK | TYPE K:[INT] V:[INT]");


    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }

    /* del some vals */
    for (int i = 0; i < num; i += 2) {
        hm_map_del(&map, &i);
    }

    /* shrink and verify */
    int cnt = 10;
    int fail_shrink = 0;
    int fail_no_shrink = 0;
    int start_s = map.size;

    for (int i = 0; i < cnt; i++) {
        size_t l = map.len, s = map.size;
        hm_map_ret ret = hm_map_shrink(&map);
        if (l < 34 || ((double)s / l) > 0.25) {
            if (ret != hm_map_ret_none) {
                fail_shrink++;
            }
        } else {
            if (ret != hm_map_ret_suc) {
                fail_no_shrink++;
            }
        }
    }
    check_res(map.size == start_s, "the size fo entrys in map is wrong after shrink map", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num / 2, hash_int_1, cmp_int_up, free, free);
    check_res(fail_shrink == 0, "it shouldn't to shrink map but it do", &fail_cnt, tag++);
    check_res(fail_no_shrink == 0, "it should to shrink map but it not do", &fail_cnt, tag++);

    hm_map_free(&map);

    
    print_end("MAP | FUNC | SHRINK | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | CLEAR | TYPE K:[INT] V:[INT]");



    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }

    /* clear */
    hm_map_clear(&map);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);


    /* verfiy */
    int fail_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        if (e) {
            fail_exist++;
        }
    }
    check_res(fail_exist == 0, "some entry still existed in map after clear this map", &fail_cnt, tag++);
    
    
    /* double clear */
    hm_map_clear(&map);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    
    /* verfiy */
    fail_exist = 0;
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(&map, &i);
        if (e) {
            fail_exist++;
        }
    }
    check_res(fail_exist == 0, "some entry still existed in map after double clear this map", &fail_cnt, tag++);
    
    hm_map_free(&map);
    
    
    print_end("MAP | FUNC | CLEAR | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | FREE | TYPE K:[INT] V:[INT]");



    int num = 100;
    int flag[num];
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; *v = flag[i];
        hm_map_insert(&map, k, v);
    }

    /* free */
    hm_map_free(&map);
    /* use valgrind to check memory leak */
    
    

    print_end("MAP | FUNC | FREE | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | POP | TYPE K:[INT] V:[INT]");

    
    srand(666);
    int num = 64;
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i; 
        *v = rand();
        hm_map_insert(&map, k, v);
    }


    int flag[num];  // record some key has poped
    memset(flag, 0, sizeof(flag));

    int pop_keys[] = {2, 3, -1, 9, 4 * num, 2 * num, 98, 34, 5201314, 77};
    int cnt = sizeof(pop_keys) / sizeof(int);
    int* pop_k[cnt];    // store poped pointer of key
    int* pop_v[cnt];    // store poped pointer of val

    int pop_cnt = 0;
    int fail_valid_key = 0;
    int fail_invalid_key = 0;
    
    for (int i = 0; i < cnt; i++) {

        hm_map_entry e = hm_map_pop(&map, &pop_keys[i]);

        int* k = e.key;
        int* v = e.val;
        
        if (pop_keys[i] >= 0 && pop_keys[i] < num && flag[pop_keys[i]] == 0) {
            if (k && v) {
                pop_k[pop_cnt] = k;
                pop_v[pop_cnt] = v;
                pop_cnt++;
        
                flag[pop_keys[i]] = 1;
            } else {
                /* valid key but invald entry */
                fail_valid_key++;
            }
        } else {
            if (k || v) {
                /* invalid key but valid entry */
                fail_invalid_key++;
            }
        }
        test_integrity(&map, &fail_cnt, tag++, num - pop_cnt, hash_int_1, cmp_int_up, free, free);
    }
    check_res(fail_valid_key == 0, "pop with valid key should return valid entry", &fail_cnt, tag++);
    check_res(fail_invalid_key == 0, "pop with invalid key should return invalid entry", &fail_cnt, tag++);
    

    /* verify */
    int fail = 0;
    for (int i = 0; i < pop_cnt; i++) {
        hm_map_iter iter;
        hm_map_iter_init(&iter, &map);
        while (hm_map_iter_has_cur(&iter)) {
            hm_map_entry e = hm_map_iter_cur(&iter);
            if (e.key == pop_k[i] || e.val == pop_v[i]) {
                fail++;
            }
            hm_map_iter_move_next(&iter);
        }
    }
    check_res(fail == 0, "the pop entry shouldn't be existed in map", &fail_cnt, tag++);

    hm_map_free(&map);
    for (int i = 0; i < pop_cnt; i++) {
        free(pop_k[i]);
        free(pop_v[i]);
    }

    
    print_end("MAP | FUNC | POP | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_rehash() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | FUNC | REHASH | TYPE K:[INT] V:[INT]");
    
    srand(666);
    int num = 256;
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);

    /* insert */
    int flag[num];
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        int* v = (int*)malloc(sizeof(int));
        *k = i;
        *v = rand();
        flag[i] = *v;
        hm_map_insert(&map, k, v);
    }

    /* del half */
    for (int i = 0; i < num / 2; i++) {
        hm_map_del(&map, &i);
    }

    /* Rehash */
    check_res(hm_map_rehash(&map) == hm_map_ret_suc, "rehash function should return suc after del hald of entry", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num - num / 2, hash_int_1, cmp_int_up, free, free);

    /* verify entry status */
    int fail = 0;
    for (int i = 0; i < hm_map_len(&map); i++) {
        hm_map_entry_status s = map.buckets_status[i];
        if (s != hm_exist_in_map && s != hm_none_in_map) {
            fail++;
        }
    }
    check_res(fail == 0, "the staus of entry only to be exist or none in map after rehash", &fail_cnt, tag++);

    /* verify the entry */
    int fail_no_exist = 0;
    int fail_wrong = 0;
    for (int i = num / 2; i < num; i++) {
        hm_map_entry* ep = hm_map_get_entry(&map, &i);
        if (ep == NULL) {
            fail_no_exist++;
        } else if (*(int*)ep->val != flag[i]) {
            fail_wrong++;
        }
    }
    check_res(fail_no_exist == 0, "the entry is lost after rehash the map", &fail_cnt, tag++);
    check_res(fail_wrong == 0, "the val of key is wrong after rehash", &fail_cnt, tag++);

    hm_map_free(&map);
    
    print_end("MAP | FUNC | REHASH | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_init();        
    ft_init_reserve();
    ft_insert();      
    ft_iter();        
    ft_get();        
    ft_get_entry();   
    ft_pop();         
    ft_change();      
    ft_del();         
    ft_shrink();      
    ft_rehash();      
    ft_clear();       
    ft_free();  
}