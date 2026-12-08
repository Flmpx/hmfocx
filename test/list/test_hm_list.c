/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */
#include "test_hm_list.h"

#include <time.h>
#include <stdio.h>
#include <stdlib.h>

int all_failure_num = 0;


void test_integrity(hm_list* list, int* fail_cnt, int tag, size_t size, hm_free free_val) {
    check_res(size == list->size, "TEST OF INTEGRITY: list's size isn't the expected size", fail_cnt, tag);
    check_res(list->free_val == free_val, "TEST OF INTEGRITY: list's free_val is unexpected", fail_cnt, tag);
    check_res(!(list->size == 0 && list->head != NULL), "TEST OF INTEGRITY: list's size is 0, but list's head isn't NULL", fail_cnt, tag);
    check_res(!(list->size == 0 && list->tail != NULL), "TEST OF INTEGRITY: list's size is 0, but list's tail isn't NULL", fail_cnt, tag);
    check_res(!(list->size != 0 && list->head == NULL), "TEST OF INTEGRITY: list's size isn't 0, but list's head is NULL", fail_cnt, tag);
    check_res(!(list->size != 0 && list->tail == NULL), "TEST OF INTEGRITY: list's size isn't 0, but list's tail is NULL", fail_cnt, tag);
    
    /* --> */
    hm_list_node* cur = list->head;
    for (int i = 0; i < list->size; i++) {
        cur = cur->next;
    }
    check_res(cur == NULL, "TEST OF INTEGRITY: the next of listnode is wrong", fail_cnt, tag);
    /* <-- */
    cur = list->tail;
    for (int i = 0; i < list->size; i++) {
        cur = cur->prev;
    }
    check_res(cur == NULL, "TEST OF INTEGRITY: the prev of listnode is wrong", fail_cnt, tag);
}



int main()
{
    function_test();
    boundary_test();
    stress_test();
    
    return all_failure_num;
}