/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_map.h"

#include <stdlib.h>

static void bt_insert_same() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | BOUNDARY | INSRET SAME ENTRY | TYPE K:[INT] V:[INT]");



    int cnt = 1000;
    /* the key is different from every element of keys */
    int keys[] = {100, 200};
    int vals[] = {200, 300};
    int num = sizeof(keys) / sizeof(int);
    hm_map map;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    for (int i = 0; i < num; i++) {

        for (int j = 0; j < cnt; j++) {
            int* k = (int*)malloc(sizeof(int));
            int* v = (int*)malloc(sizeof(int));
            *k = keys[i];
            *v = vals[i];
            hm_map_ret ret = hm_map_insert(&map, k, v);
            if (ret == hm_map_ret_existed) {
                free(k);
                free(v);
            }
        }
    }
    check_res(map.size == num, "insert many some key in map, but map.size is wrong", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, num, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    
    
    print_end("MAP | BOUNDARY | INSRET SAME ENTRY | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_empty_map() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | BOUNDARY | OPER EMPTY MAP | TYPE K:[INT] V:[INT]");


    hm_map map;
    int k = 0;


    /* get */
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    hm_map_entry e = hm_map_get(&map, &k);
    check_res(e.key == NULL && e.val == NULL, "get on empty map should return invalid entry", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    
    /* get entry */
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    check_res(hm_map_get_entry(&map, &k) == NULL, "get_entry on empty map should return `NULL`", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    
    /* pop */
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    e = hm_map_pop(&map, &k);
    check_res(e.key == NULL && e.val == NULL, "pop on empty map should return invalid entry", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    
    /* del */
    k = 10;
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    check_res(hm_map_del(&map, &k) == hm_map_ret_none, "del on empty map should return `NULL`", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    
    /* iter */
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    hm_map_iter iter;
    hm_map_iter_init(&iter, &map);
    int loop_cnt = 0;
    while (hm_map_iter_has_cur(&iter)) {
        hm_map_iter_cur(&iter);
        loop_cnt++;
        hm_map_iter_move_next(&iter);
    }
    check_res(loop_cnt == 0, "iterator over empty map should yield zero entrys", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);

    /* rehash */
    hm_map_init(&map, hash_int_1, cmp_int_up, free, free);
    check_res(hm_map_rehash(&map) == hm_map_ret_suc, "rehash function should return suc when rehash a empty map", &fail_cnt, tag++);
    check_res(hm_map_len(&map) == 0, "the len of map should be 0 after rehash a empty map", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, free, free);
    hm_map_free(&map);
    

    print_end("MAP | BOUNDARY | OPER EMPTY MAP | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_single_entry_map() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("MAP | BOUNDARY | OPER SINGLE ENTRY'S MAP | TYPE K:[INT] V:[INT]");



    hm_map map;
    int k = 1, v = 10;
    
    
    /* insert single entry and get */
    hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_insert(&map, &k, &v);
    hm_map_entry e = hm_map_get(&map, &k);
    test_integrity(&map, &fail_cnt, tag++, 1, hash_int_1, cmp_int_up, NULL, NULL);
    check_res(*(int*)(e.key) == k, "the key is wrong when run `map_get` on single entry's map", &fail_cnt, tag++);
    check_res(*(int*)(e.val) == v, "the val is wrong when run `map_get` on single entry's map", &fail_cnt, tag++);
    hm_map_free(&map);
    
    /* insert single entry and get entry */
    hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_insert(&map, &k, &v);
    hm_map_entry* e_p = hm_map_get_entry(&map, &k);
    test_integrity(&map, &fail_cnt, tag++, 1, hash_int_1, cmp_int_up, NULL, NULL);
    check_res(*(int*)(e_p->key) == k, "the key is wrong when run `map_get_entry` on single entry's map", &fail_cnt, tag++);
    check_res(*(int*)(e_p->val) == v, "the val is wrong when run `map_get_entry` on single entry's map", &fail_cnt, tag++);
    hm_map_free(&map);
    
    /* insert single entry and pop */
    hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_insert(&map, &k, &v);
    e = hm_map_pop(&map, &k);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);
    check_res(*(int*)(e.key) == k, "the key is wrong when run `map_pop` on single entry's map", &fail_cnt, tag++);
    check_res(*(int*)(e.val) == v, "the val is wrong when run `map_pop` on single entry's map", &fail_cnt, tag++);
    hm_map_free(&map);
    
    /* insert single entry and delete it  */
    hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_insert(&map, &k, &v);
    check_res(hm_map_del(&map, &k) == hm_map_ret_suc, "del on single entry's map should return suc", &fail_cnt, tag++);
    check_res(map.size == 0, "map.size should be `zero` after del on single entry's map", &fail_cnt, tag++);
    test_integrity(&map, &fail_cnt, tag++, 0, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_free(&map);
    
    /* insert two indetical keys */
    hm_map_init(&map, hash_int_1, cmp_int_up, NULL, NULL);
    hm_map_insert(&map, &k, &v);
    int new_v = 100;
    hm_map_insert(&map, &k, &new_v);
    test_integrity(&map, &fail_cnt, tag++, 1, hash_int_1, cmp_int_up, NULL, NULL);
    e_p = hm_map_get_entry(&map, &k);
    check_res(*(int*)(e_p->key) == k, "the key is wrong when insert two indetical keys", &fail_cnt, tag++);
    check_res(*(int*)(e_p->val) == v, "the val isn't old val when insert two indetical keys", &fail_cnt, tag++);
    check_res(map.size == 1, "the map.size should be 1 when insert two indetical keys", &fail_cnt, tag++);
    hm_map_free(&map);
    
    
    print_end("MAP | BOUNDARY | OPER SINGLE ENTRY'S MAP | TYPE K:[INT] V:[INT]", fail_cnt);
    HM_TEST_COUNTER

}

void boundary_test() {
    bt_insert_same();  
    bt_oper_empty_map();   
    bt_oper_single_entry_map();
}