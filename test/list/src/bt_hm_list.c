/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_list.h"

#include <stdlib.h>

static void bt_oper_empty_list() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | BOUNDARY | OPER EMPTY LIST | TYPE: [INT]");

    hm_list list;
    
    
    /* get */
    hm_list_init(&list, free);
    check_res(hm_list_get(&list, 0) == NULL, "get on empty list should return NULL", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    check_res(hm_list_get(&list, 100) == NULL, "get with large index on empty list should return NULL", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);
    
    /* pop */
    hm_list_init(&list, free);
    check_res(hm_list_pop(&list, 0) == NULL, "pop on empty list should return NULL", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    check_res(hm_list_pop(&list, 100) == NULL, "pop with large index on empty list should return NULL", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);
    
    /* del */
    hm_list_init(&list, free);
    check_res(hm_list_del_head(&list) == hm_list_ret_none, "del_head on empty list should return none", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    check_res(hm_list_del_tail(&list) == hm_list_ret_none, "del_tail on empty list should return none", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    check_res(hm_list_del(&list, 0) == hm_list_ret_none, "del on empty list should return none", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);
    
    /* iter */
    hm_list_init(&list, free);
    hm_list_iter iter;
    hm_list_iter_init_head(&iter, &list);
    int loop_cnt = 0;
    while (hm_list_iter_has_cur(&iter)) {
        hm_list_iter_cur(&iter);       // the return value don't have any function for this test
        loop_cnt++;
        hm_list_iter_move_next(&iter);
    }
    check_res(loop_cnt == 0, "iterator over empty list should yield zero elements", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);
    
    /* new iterator(only test one) */
    hm_list_init(&list, free);
    hm_list_iter_init_head(&iter, &list);
    loop_cnt = 0;
    while (hm_list_iter_has_cur(&iter)) {
        hm_list_iter_cur(&iter);
        hm_list_iter_move_next(&iter);
        loop_cnt++;
    }
    check_res(loop_cnt == 0, "iterator from head over empty list should yield zero elements", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);

    /* sort */
    hm_list_init(&list, free);
    hm_list_sort(&list, cmp_int_up);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);


    print_end("LIST | BOUNDARY | OPER EMPTY LIST | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_single_listnode() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | BOUNDARY | OPER SINGLE LISTNODE'S LIST | TYPE: [INT]");

    hm_list list;
    int v = 666;

    /* del head */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    check_res(hm_list_del_head(&list) == hm_list_ret_suc, "del_head on single listnode's list should return suc", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, NULL);
    hm_list_free(&list);

    /* del tail */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    check_res(hm_list_del_head(&list) == hm_list_ret_suc, "del_tail on single listnode's list should return suc", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, NULL);
    hm_list_free(&list);

    /* del */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    check_res(hm_list_del(&list, 0) == hm_list_ret_suc, "del on single listnode's list should return suc", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, NULL);
    hm_list_free(&list);
    
    /* pop */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    check_res(hm_list_pop(&list, 0) == &v, "pop on single listnode list should return the pointer to val", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, NULL);
    hm_list_free(&list);
    
    /* insert new node at tail of now node */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    int v_new = 10;
    hm_list_insert_tail(&list, &v_new);
    test_integrity(&list, &fail_cnt, tag++, 2, NULL);
    int* res = hm_list_get(&list, 1);
    check_res(*res == v_new, "the new node's val isn't the new val when insert node in the tail of single listnode's list", &fail_cnt, tag++);
    hm_list_free(&list);
    
    /* insert new node at head of now node */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    v_new = 100;
    hm_list_insert_head(&list, &v_new);
    test_integrity(&list, &fail_cnt, tag++, 2, NULL);
    res = hm_list_get(&list, 0);
    check_res(*res == v_new, "the new node's val isn't the new val when insert node in the head of single listnode's list", &fail_cnt, tag++);
    hm_list_free(&list);

    /* sort */
    hm_list_init(&list, NULL);
    hm_list_insert_tail(&list, &v);
    hm_list_sort(&list, cmp_int_up);
    test_integrity(&list, &fail_cnt, tag++, 1, NULL);
    res = hm_list_get(&list, 0);
    check_res(*res == v, "the val is wrong after sort a single listnode's list", &fail_cnt, tag++);
    hm_list_free(&list);


    print_end("LIST | BOUNDARY | OPER SINGLE LISTNODE'S LIST | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

void boundary_test() {
    bt_oper_empty_list();      
    bt_oper_single_listnode(); 
}