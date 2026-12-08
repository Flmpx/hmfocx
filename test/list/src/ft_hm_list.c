/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_list.h"

#include <stdlib.h>


static void ft_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | INIT");
    
    hm_list list_1;
    hm_list_init(&list_1, free);
    
    check_res(list_1.free_val == free, "Pass `free` but list.free isn't `free`", &fail_cnt, tag++);
    check_res(list_1.head == NULL, "list.head isn't `NULL`", &fail_cnt, tag++);
    check_res(list_1.tail == NULL, "list.tail isn't `NULL`", &fail_cnt, tag++);
    check_res(list_1.size == 0, "list.size isn't 0", &fail_cnt, tag++);
    test_integrity(&list_1, &fail_cnt, tag++, 0, free);
    
    hm_list list_2;
    hm_list_init(&list_2, NULL);
    
    check_res(list_2.free_val == NULL, "Pass `NULL` but list.free isn't `NULL`", &fail_cnt, tag++);
    test_integrity(&list_2, &fail_cnt, tag++, 0, NULL);
    
    print_end("LIST | FUNC | INIT", fail_cnt);
    HM_TEST_COUNTER
    
}




static void ft_insert_head() {
    
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | INSERT HEAD | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);

    int num = 100;
    int flag[num];
    int fail;
    int cnt;
    hm_list_node* curr;
    
    fail = 0;
    /* insert head */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        if (hm_list_insert_head(&list, v) != hm_list_ret_suc) {
            fail++;
        }
    }
    
    check_res(fail == 0, "process of insert head is error", &fail_cnt, tag++);
    check_res(list.size == num, "list.size is wrong", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);

    /* verify  */
    fail = 0;
    cnt = num;
    curr = list.head;
    
    while (curr) {
        if (*(int*)(curr->val) != flag[--cnt]) {
            fail++;
        }
        curr = curr->next;
    }
    check_res(cnt == 0, "real size of list is wrong", &fail_cnt, tag++);
    check_res(fail == 0, "data in list is wrong", &fail_cnt, tag++);
    hm_list_free(&list);
    
    print_end("LIST | FUNC | INSERT HEAD | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}



static void ft_insert_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | INSERT TAIL | TYPE: [INT]");
    
    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];
    int fail;
    int cnt;
    hm_list_node* curr;
    fail = 0;

    /* insert tail */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        if (hm_list_insert_tail(&list, v) != hm_list_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "process of insert tail is error", &fail_cnt, tag++);
    check_res(list.size == num, "list.size is wrong", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    
    /* verify */
    fail = 0;
    curr = list.head;
    cnt = 0;
    while (curr) {
        if (*(int*)(curr->val) != flag[cnt++]) {
            fail++;
        }
        curr = curr->next;
    }
    check_res(cnt == num, "real size of list is wrong", &fail_cnt, tag++);
    check_res(fail == 0, "data in list is wrong", &fail_cnt, tag++);
    hm_list_free(&list);
    
    print_end("LIST | FUNC | INSERT TAIL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}



static void ft_insert() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | INSERT | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    hm_list_node* curr;
    
    /* insert */
    int fail_diff = 0;
    int fail_invalid_index = 0;
    
    size_t index[] = {1, 3, 1, 5, 3, 0, 1, 2, 3, 4, 29439, 88, 0, 8, 4, 9, 7};
    
    int size = sizeof(index) / sizeof(size_t);
    
    int real_size = 0;
    for (int i = 0; i < size; i++) {
        int* v = (int*)malloc(sizeof(int));
        
        /* this can guarantee the value of every insert is definitely different */
        *v = i;
        
        size_t prev_s = hm_list_size(&list);

        hm_list_ret ret = hm_list_insert(&list, v, index[i]);
        
        if (index[i] <= prev_s) {
            size_t loop_cnt = index[i];
            curr = list.head;
            int j;
            for (j = 0; j < loop_cnt && curr; j++) {
                curr = curr->next;
            }
            if (!curr || *(int*)(curr->val) != i) {
                fail_diff++;
            }
            real_size++;
        } else {
            if (ret != hm_list_ret_warn) {
                fail_invalid_index++;
            } else {
                free(v);
            }
        }
        
        test_integrity(&list, &fail_cnt, tag++, real_size, free);
    }
    check_res(fail_diff == 0, "data in list is wrong", &fail_cnt, tag++);
    check_res(fail_invalid_index == 0, "pass invalid index but the return of this function isn't `hm_list_ret_warn`", &fail_cnt, tag++);
    hm_list_free(&list);

    print_end("LIST | FUNC | INSERT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_iter_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | ITERATOR HEAD | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    /* iter from head */
    int cnt = 0;
    hm_list_iter iter;
    int fail_diff = 0;

    hm_list_iter_init_head(&iter, &list);

    while (hm_list_iter_has_cur(&iter)) {
        int* v = hm_list_iter_cur(&iter);

        if (*v != flag[cnt]) {
            fail_diff++;
        }
        cnt++;

        hm_list_iter_move_next(&iter);
    }

    check_res(cnt == list.size, "the loop count of list's iterator is wrong when itering from head", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the val got by iterator is wrong when itering from head", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    hm_list_free(&list);

    print_end("LIST | FUNC | ITERATOR HEAD | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}


static void ft_iter_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | ITERATOR TAIL | TYPE: [INT]");


    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    /* iter from tail */
    int cnt = 0;
    hm_list_iter iter;
    int fail_diff = 0;

    hm_list_iter_init_tail(&iter, &list);

    while (hm_list_iter_has_cur(&iter)) {
        int* v = hm_list_iter_cur(&iter);

        if (*v != flag[num - cnt - 1]) {
            fail_diff++;
        }
        cnt++;

        hm_list_iter_move_prev(&iter);
    }

    check_res(cnt == list.size, "the loop count of list's iterator is wrong when itering from tail", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the val got by iterator is wrong when itering from tail", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    hm_list_free(&list);

    print_end("LIST | FUNC | ITERATOR TAIL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_iter() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | ITERATOR | TYPE: [INT]");
    
    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 10;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    /* iter */
    hm_list_iter iter;
    int fail_diff_next = 0;
    int fail_diff_prev = 0;
    int fail_loop_cnt_prev = 0;
    int fail_loop_cnt_next = 0;
    size_t idxs[] = {10, 20, 1000, 0, 99, 100, 98, 101, 102};
    int n = sizeof(idxs) / sizeof(size_t);
    for (int i = 0; i < n; i++) {
        
        hm_list_iter iter;
        /* iter to next from specified index */
        hm_list_iter_init(&iter, &list, idxs[i]);
        int cnt_next = 0;
        
        while (hm_list_iter_has_cur(&iter)) {
            int* v = hm_list_iter_cur(&iter);
            
            if (*v != flag[idxs[i] + cnt_next]) {
                fail_diff_next++;
            }
            cnt_next++;
            
            hm_list_iter_move_next(&iter);
        }
        if (((idxs[i] >= num)  && (cnt_next != 0)) || 
            ((idxs[i] <  num)  && (cnt_next != num - idxs[i]))) {
                fail_loop_cnt_next++;
        }
        


        /* iter to prev from specified index */
        hm_list_iter_init(&iter, &list, idxs[i]);
        int cnt_prev = 0;
        
        while (hm_list_iter_has_cur(&iter)) {
            int* v = hm_list_iter_cur(&iter);
            
            if (*v != flag[idxs[i] - cnt_prev]) {
                fail_diff_prev++;
            }
            cnt_prev++;

            hm_list_iter_move_prev(&iter);
        }

        if (((idxs[i] >= num)  && (cnt_prev != 0)) || 
            ((idxs[i] <  num)  && (cnt_prev != idxs[i] + 1))) {
                fail_loop_cnt_prev++;
        }
        test_integrity(&list, &fail_cnt, tag++, num, free);
    }
    check_res(fail_loop_cnt_next == 0, "the loop count of list's iterator is wrong when itering from index to `next`", &fail_cnt, tag++);
    check_res(fail_diff_next == 0, "the val got by iterator is wrong when itering from index to `next`", &fail_cnt, tag++);
    check_res(fail_loop_cnt_prev == 0, "the loop count of list's iterator is wrong when itering from index to `prev`", &fail_cnt, tag++);
    check_res(fail_diff_prev == 0, "the val got by iterator is wrong when itering from index to `prev`", &fail_cnt, tag++);
    hm_list_free(&list);

    print_end("LIST | FUNC | ITERATOR | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | GET | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int fail_nullptr = 0;
    int fail_diff = 0;
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    /* get and verify[valid] */
    for (int i = 0; i < num; i++) {
        int* v = hm_list_get(&list, i);
        if (v == NULL) {
            fail_nullptr++;
        } else {
            if (*v != flag[i]) {
                fail_diff++;
            }
        }
    }
    check_res(fail_diff == 0, "data got by `get` is wrong", &fail_cnt, tag++);
    check_res(fail_nullptr == 0, "data is existed but `get` return nullptr", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    /* get and verify[invalid] */
    int fail_exist = 0;
    for (int i = num; i < num * 2; i++) {
        int* v = hm_list_get(&list, i);
        if (v) {
            fail_exist++;
        }
    }
    check_res(fail_exist == 0, "data isn't existed but `get` return not nullptr", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    hm_list_free(&list);

    print_end("LIST | FUNC | GET | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_get_node() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | GET NODE | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }
    
    int fail_node_nullptr = 0;
    int fail_val_nullptr = 0;
    int fial_val_diff = 0;
    /* get and verify[valid] */
    for (int i = 0; i < num; i++) {
        hm_list_node* n = hm_list_get_node(&list, i);
        if (n == NULL) {
            fail_node_nullptr++;
        } else {
            int* v = n->val;
            if (v == NULL) {
                fail_val_nullptr++;
            } else if (*v != flag[i]) {
                fial_val_diff++;
            }
        }
    }
    check_res(fail_node_nullptr == 0, "the get Node is NULL", &fail_cnt, tag++);
    check_res(fail_val_nullptr == 0, "the val in get Node is NULL", &fail_cnt, tag++);
    check_res(fial_val_diff == 0, "the val in get Node is NULL", &fail_cnt, tag++);

    test_integrity(&list, &fail_cnt, tag++, num, free);

    /* get and verify[invalid] */
    int fail_exist = 0;
    for (int i = num; i < num * 2; i++) {
        hm_list_node* n = hm_list_get_node(&list, i);
        if (n) {
            fail_exist++;
        }
    }
    check_res(fail_exist == 0, "Node should be NULL when index is out of bound", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    hm_list_free(&list);
    
    print_end("LIST | FUNC | GET NODE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}


static void ft_change() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | CHANGE | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int fail_diff = 0;
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    /* change [use `hm_list_get`] */
    int diff = 33;
    for (int i = 0; i < num; i++) {
        flag[i] += diff;
        int* v = hm_list_get(&list, i);
        *v += diff;
    }

    /* verify */
    for (int i = 0; i < num; i++) {
        int* v = hm_list_get(&list, i);
        if (*v != flag[i]) {
            fail_diff++;
        }
    }
    
    check_res(fail_diff == 0, "the val change by `get` is wrong", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, free);
    hm_list_free(&list);

    hm_list_init(&list, NULL);
    /* insert */
    for (int i = 0; i < num; i++) {
        hm_list_insert_tail(&list, NULL);
    }

    /* change pointer of node [use `hm_list_get_node`] */
    for (int i = 0; i < num; i++) {
        hm_list_node* n = hm_list_get_node(&list, i);
        n->val = &flag[i];
    }

    /* verify */

    int fail_val_null = 0;
    fail_diff = 0;
    for (int i = 0; i < num; i++) {
        int* v = hm_list_get(&list, i);
        if (v == NULL) {
            fail_val_null++;
        } else if (*v != flag[i]) {
            fail_diff++;
        }
    }
    check_res(fail_val_null == 0, "the val's pointer shouldn't be NULL after changed by `get_node` function", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the val change by `get_node` is wrong", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num, NULL);
    hm_list_free(&list);

    print_end("LIST | FUNC | CHANGE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | POP | TYPE: [INT]");

    int num = 64;
    hm_list list;
    hm_list_init(&list, free);
    /* insert */
    for (int i = 0; i < num; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_list_insert_tail(&list, v);
    }

    size_t pop_indexs[] = {2, 34, 3, 2, 4 * num, num, 78, 520, 1314, 87, 0, 1, 2, 3, 34, 99};
    int cnt = sizeof(pop_indexs) / sizeof(size_t);
    int* pop_v[cnt];

    int pop_cnt = 0;
    int fail_valid_index = 0;
    int fail_invalid_index = 0;
    for (int i = 0; i < cnt; i++) {
        size_t s = hm_list_size(&list);
        
        void* v = hm_list_pop(&list, pop_indexs[i]);
        if (pop_indexs[i] < s) {
            if (v == NULL) {
                /* valid index but invalid val */
                fail_valid_index++;
            } else {
                pop_v[pop_cnt++] = v;
            }
        } else {
            if (v != NULL) {
                /* invalid index but valid val */
                fail_invalid_index++;
            }
        }
        test_integrity(&list, &fail_cnt, tag++, num - pop_cnt, free);
    }
    check_res(fail_invalid_index == 0, "pop at invalid index should return NULL", &fail_cnt, tag++);
    check_res(fail_valid_index == 0, "pop at valid index shouldn't return NULL", &fail_cnt, tag++);

    /* verify */
    int fail = 0;
    for (int i = 0; i < pop_cnt; i++) {
        int s = hm_list_size(&list);
        hm_list_iter iter;
        hm_list_iter_init_head(&iter, &list);
        while (hm_list_iter_has_cur(&iter)) {
            int* v = hm_list_iter_cur(&iter);
            if (v == pop_v[i]) {
                fail++;
            }
            hm_list_iter_move_next(&iter);
        }
    }
    check_res(fail == 0, "the pop val should be not existed in list", &fail_cnt, tag++);

    hm_list_free(&list);
    for (int i = 0; i < pop_cnt; i++) {
        free(pop_v[i]);
    }

    print_end("LIST | FUNC | POP | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_del_head() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | DEL HEAD | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];

    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }


    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < num / 2; i++) {
        if (hm_list_del_head(&list) != hm_list_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "it should return suc but return others", &fail_cnt, tag++);
    check_res(list.size == (num - num /2), "list.size is wrong after del half of vals in list", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num - num / 2, free);


    /* verify */
    hm_list_iter iter;
    hm_list_iter_init_head(&iter, &list);
    int fail_diff = 0;
    int cur = num / 2;
    while (hm_list_iter_has_cur(&iter)) {
        int* v = hm_list_iter_cur(&iter);
        if (*v != flag[cur]) {
            fail_diff++;
        }
        cur++;
        hm_list_iter_move_next(&iter);
    }
    check_res(fail_diff == 0, "data in list is wrong after del half of vals in list", &fail_cnt, tag++);

    /* del all vals */
    fail_del = 0;
    for (int i = num / 2; i < num; i++) {
        if (hm_list_del_head(&list) != hm_list_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "it should return suc but return others", &fail_cnt, tag++);
    
    check_res(list.size == 0, "list.size isn't 0 after del all vals", &fail_cnt, tag++);
    check_res(list.head == NULL, "list.head isn't 0 after del all vals", &fail_cnt, tag++);
    check_res(list.tail == NULL, "list.tail isn't 0 after del all vals", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);

    /* del empty list */
    int fail_del_empty = 0;
    int test_cnt_del_empty = 10;
    for (int i = 0; i < test_cnt_del_empty; i++) {
        if (hm_list_del_head(&list) != hm_list_ret_none) {
            fail_del_empty++;
        }
    }

    check_res(fail_del_empty == 0, "it should return `hm_list_ret_none` when del empty list, but return others", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    hm_list_free(&list);

    print_end("LIST | FUNC | DEL HEAD | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_del_tail() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | DEL TAIL | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);
    int num = 100;
    int flag[num];
    
    /* insert */
    for (int i = 0; i < num; i++) {
        flag[i] = i * 100;
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }
    
    
    /* del some vals */
    int fail_del = 0;
    for (int i = 0; i < num / 2; i++) {
        if (hm_list_del_tail(&list) != hm_list_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "it should return suc but return others", &fail_cnt, tag++);
    check_res(list.size == (num - num /2), "list.size is wrong after del half of vals in list", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, num - num / 2, free);
    
    
    /* verify */
    hm_list_iter iter;
    hm_list_iter_init_head(&iter, &list);
    int fail_diff = 0;
    int cur = 0;
    while (hm_list_iter_has_cur(&iter)) {
        int* v = hm_list_iter_cur(&iter);
        if (*v != flag[cur]) {
            fail_diff++;
        }
        cur++;
        hm_list_iter_move_next(&iter);
    }
    check_res(fail_diff == 0, "data in list is wrong after del half of vals in list", &fail_cnt, tag++);
    
    /* del all vals */
    fail_del = 0;
    for (int i = num / 2; i < num; i++) {
        if (hm_list_del_tail(&list) != hm_list_ret_suc) {
            fail_del++;
        }
    }
    check_res(fail_del == 0, "it should return suc but return others", &fail_cnt, tag++);
    
    check_res(list.size == 0, "list.size isn't 0 after del all vals", &fail_cnt, tag++);
    check_res(list.head == NULL, "list.head isn't 0 after del all vals", &fail_cnt, tag++);
    check_res(list.tail == NULL, "list.tail isn't 0 after del all vals", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    
    /* del empty list */
    int fail_del_empty = 0;
    int test_cnt_del_empty = 10;
    for (int i = 0; i < test_cnt_del_empty; i++) {
        if (hm_list_del_tail(&list) != hm_list_ret_none) {
            fail_del_empty++;
        }
    }
    
    check_res(fail_del_empty == 0, "it should return `hm_list_ret_none` when del empty list, but return others", &fail_cnt, tag++);
    test_integrity(&list, &fail_cnt, tag++, 0, free);
    
    hm_list_free(&list);
     
    print_end("LIST | FUNC | DEL TAIL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_del() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | DEL | TYPE: [INT]");

    int num = 100;
    hm_list list;
    hm_list_init(&list, free);

    /* insert */
    for (int i = 0; i < 100; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        hm_list_insert_tail(&list, v);
    }

    
    /* del */
    size_t index[] = {2, 3, 10000, 2, 3, 1};


    int fail_del_empty = 0;     // del invalid index of val
    int fail_del_exist = 0;     // fail in del existed val
    int n = sizeof(index) / sizeof(size_t);
    int del_cnt = 0;
    for (int i = 0; i < n; i++) {
        int prev_size = hm_list_size(&list);
        int* del_v = hm_list_get(&list, index[i]);

        hm_list_ret ret = hm_list_del(&list, index[i]);

        if (index[i] >= prev_size) {
            if (ret != hm_list_ret_none) {
                fail_del_empty++;
            }
        } else {
            hm_list_iter iter;
            hm_list_iter_init_head(&iter, &list);
            while (hm_list_iter_has_cur(&iter)) {
                int* v = hm_list_iter_cur(&iter);
                if (v == del_v) {
                    fail_del_exist++;
                    break;
                }
                hm_list_iter_move_next(&iter);
            }
            del_cnt++;
        }

        test_integrity(&list, &fail_cnt, tag++, num - del_cnt, free);

    }

    check_res(fail_del_empty == 0, "the return tag of del function isn't `hm_list_ret_none` when del invalid index", &fail_cnt, tag++);
    check_res(fail_del_exist == 0, "the val still existed in list when del this val", &fail_cnt, tag++);
    hm_list_free(&list);

    print_end("LIST | FUNC | DEL | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | FREE | TYPE: [INT]");

    int num = 100;
    hm_list list;
    hm_list_init(&list, free);

    /* insert */
    for (int i = 0; i < 100; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i * 100;
        hm_list_insert_tail(&list, v);
    }


    hm_list_free(&list);
    /* use valgrind to check memory leak */


    print_end("LIST | FUNC | FREE | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}

static void ft_sort() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("LIST | FUNC | SORT | TYPE: [INT]");

    hm_list list;
    hm_list_init(&list, free);

    int flag[] = {2, 1, 3, 4, 5, 3, 2, 4};
    int cnt = sizeof(flag) / sizeof(int);

    for (int i = 0; i < cnt; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = flag[i];
        hm_list_insert_tail(&list, v);
    }

    qsort(flag, cnt, sizeof(int), cmp_int_up);

    hm_list_sort(&list, cmp_int_up);
    test_integrity(&list, &fail_cnt, tag++, cnt, free);

    int fail_sort = 0;
    for (int i = 0; i < cnt; i++) {
        int* v = hm_list_get(&list, i);
        if (*v != flag[i]) {
            fail_sort++;
        }
    }
    check_res(fail_sort == 0, "the value is wrong after sort list", &fail_cnt, tag++);
    hm_list_free(&list);
    
    print_end("LIST | FUNC | SORT | TYPE: [INT]", fail_cnt);
    HM_TEST_COUNTER

}



void function_test() {
    ft_init();       
    ft_insert_head();
    ft_insert_tail();
    ft_insert();     
    ft_get();        
    ft_get_node();   
    ft_change();     
    ft_pop();        
    ft_del_head();   
    ft_del_tail();   
    ft_del();        
    ft_free();       
    ft_sort();       
    ft_iter_head();  
    ft_iter_tail();  
    ft_iter();       
}