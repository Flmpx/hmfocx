/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_str.h"

#include <string.h>
#include <stdlib.h>


static void bt_append_empty_cstr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | BOUNDARY | APPEND EMPTY CSTR");

    hm_str str;
    hm_str_init(&str);

    const char* string = "";
    int cnt = 10000;

    int fail = 0;
    for (int i = 0; i < cnt; i++) {
        if (hm_str_append_cstr(&str, string, 0) != hm_str_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "append_cstr function should return suc when append many empty string", &fail_cnt, tag++);
    check_res(str.capacity <= 17, "the str's capacity shouldn't be big when append many empty string", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);

    const char* s = hm_str_get(&str, 0);
    check_res(strcmp(s, string) == 0, "the string should be empty string when append many empty string", &fail_cnt, tag++);

    hm_str_free(&str);
    

    print_end("STR | BOUNDARY | APPEND EMPTY CSTR", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_append_empty_ch() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | BOUNDARY | APPEND EMPTY CHARACTER");
    
    hm_str str;
    hm_str_init(&str);
    
    char ch = '\0';
    int cnt = 10000;
    
    int fail = 0;
    for (int i = 0; i < cnt; i++) {
        if (hm_str_append_ch(&str, ch) != hm_str_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "append function should return suc when append many empty characters", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, cnt);
    
    /* verify */
    fail = 0;
    const char* s = hm_str_get(&str, 0);
    for (int i = 0; i < cnt; i++) {
        if (s[i] != '\0') {
            fail++;
        }
    }
    check_res(fail == 0, "the val should include many empty characters", &fail_cnt, tag++);
    
    hm_str_free(&str);
    
    
    print_end("STR | BOUNDARY | APPEND EMPTY CHARACTER", fail_cnt);
    HM_TEST_COUNTER

}

static void bt_oper_empty_str() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | BOUNDARY | OPER EMTPY STR");
    
    hm_str str;
    int capacity = 520;
    
    /*  There are two situation: (len = 0 & capacity = 0) and (len = 0 & capacity != 0)   */

    /* get */
    hm_str_init(&str);
    check_res(strcmp(hm_str_get(&str, 0), "") == 0, "get on empty str should return empty string", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);
    check_res(strcmp(hm_str_get(&str, 0), "") == 0, "get on empty str but have many capacity should return empty string", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);

    
    /* shrink */
    hm_str_init(&str);
    check_res(hm_str_shrink(&str) == hm_str_ret_none, "shrink on a empty str should return none", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);
    check_res(hm_str_shrink(&str) == hm_str_ret_suc, "shrink on a empty str but have many capacity should return suc", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);

    
    /* shrink to fit */
    hm_str_init(&str);
    check_res(hm_str_shrink_to_fit(&str) == hm_str_ret_suc, "shrink to fit on a empty str should return suc", &fail_cnt, tag++);
    check_res(str.capacity == 0, "the capacity should be 0 when shrink to fit on a empty str", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);
    check_res(hm_str_shrink_to_fit(&str) == hm_str_ret_suc, "shrink to fit on a empty str but have many capacity should return suc", &fail_cnt, tag++);
    check_res(str.capacity == 0, "the capacity should be 0 when shrink to fit on a empty str but have many capacity", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);

    /* append */
    hm_str_init(&str);
    char* string = "abcdefg";
    hm_str_append_cstr(&str, string, strlen(string));
    check_res(strcmp(hm_str_get(&str, 0), string) == 0, "the string is wrong when append a string on a empty str", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, strlen(string));
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);
    string = "abcdefg";
    hm_str_append_cstr(&str, string, strlen(string));
    check_res(strcmp(hm_str_get(&str, 0), string) == 0, "the string is wrong when append a string on a empty str but have many capacity", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, strlen(string));
    hm_str_free(&str);

    /* append character */

    hm_str_init(&str);    // let it to empty, not no-capacity
    char ch = 'A';
    hm_str_append_ch(&str, ch);
    check_res(*hm_str_get(&str, 0) == ch, "the string is wrong when append a character on a empty str", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 1);
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);    // let it to empty, not no-capacity
    ch = 'A';
    hm_str_append_ch(&str, ch);
    check_res(*hm_str_get(&str, 0) == ch, "the string is wrong when append a character on a empty str but have many capacity", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 1);
    hm_str_free(&str);
    
    /* clear */
    hm_str_init(&str);
    hm_str_clear(&str);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);
    
    hm_str_init_reserve(&str, capacity);
    hm_str_clear(&str);
    check_res(str.capacity == capacity, "the capacity should be fixed after clear on a empty str but have many capacity", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);


    /* pop */
    hm_str_init(&str);
    char* s = hm_str_pop(&str);
    check_res(strcmp(s, "") == 0, "the pop on empty str should return empty string", &fail_cnt, tag++);
    /* can't use after pop */
    free(s);
    
    hm_str_init_reserve(&str, capacity);
    s = hm_str_pop(&str);
    check_res(strcmp(s, "") == 0, "the pop on empty str but have many capacity should return empty string", &fail_cnt, tag++);
    /* can't use after pop */
    free(s);
    
    print_end("STR | BOUNDARY | OPER EMPTY STR", fail_cnt);
    HM_TEST_COUNTER
    
}


static void bt_append_empty_str() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | BOUNDARY | APPEND EMPTY STRING");

    hm_str str;
    hm_str_init(&str);

    hm_str empty_str;
    hm_str_init(&empty_str);

    int cnt = 10000;

    int fail = 0;
    for (int i = 0; i < cnt; i++) {
        if (hm_str_append(&str, &empty_str) != hm_str_ret_suc) {
            fail++;
        }
    }
    check_res(fail == 0, "append function should return suc when append many empty string", &fail_cnt, tag++);
    check_res(str.capacity <= 17, "the str's capacity shouldn't be big when append many empty string", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);

    const char* s = hm_str_get(&str, 0);
    check_res(strcmp(s, "") == 0, "the string should be empty string when append many empty string", &fail_cnt, tag++);

    hm_str_free(&str);
    hm_str_free(&empty_str);

    print_end("STR | BOUNDARY | APPEND EMPTY STRING", fail_cnt);
    HM_TEST_COUNTER
}

static void bt_append_self() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | BOUNDARY | APPEND SELF");

    hm_str str;
    hm_str_init(&str);

    const char* strings = "abcdefghigklmnopqrstuvwxyz1234567890";
    hm_str_append_cstr(&str, strings, strlen(strings));

    size_t len = hm_str_len(&str);

    int cnt = 20;

    int fail = 0;
    /* append */
    for (int i = 0; i < cnt; i++) {
        if (hm_str_append(&str, &str) != hm_str_ret_suc) {
            fail++;
        }
    }
    test_integrity(&str, &fail_cnt, tag++, len * (0x1 << cnt));
    check_res(fail == 0, "append function should return suc when append itself", &fail_cnt, tag++);

    /* verify */
    fail = 0;
    for (int i = 0; i < (0x1 << cnt); i++) {
        if (strncmp(hm_str_get(&str, i * len), strings, len) != 0) {
            fail++;
        }
    }
    check_res(fail == 0, "the some string in str is wrong after append itself", &fail_cnt, tag++);

    hm_str_free(&str);

    print_end("STR | BOUNDARY | APPEND SELF", fail_cnt);
    HM_TEST_COUNTER
}


void boundary_test() {
    bt_append_empty_str();
    bt_append_empty_cstr();
    bt_append_empty_ch(); 
    bt_oper_empty_str();      
    bt_append_self();      
}