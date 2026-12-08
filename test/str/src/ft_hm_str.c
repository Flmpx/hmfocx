/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_str.h"

#include <string.h>
#include <stdlib.h>


static void ft_init() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | INIT");

    hm_str str;
    hm_str_init(&str);

    /* check */
    check_res(str.capacity == 0, "str's capacity should be 0", &fail_cnt, tag++);
    check_res(str.len == 0, "str's len should be 0", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);

    hm_str_free(&str);

    print_end("STR | FUNC | INIT", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_init_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | INIT RESERVE");
    
    int capacity = 64;
    hm_str str;
    hm_str_init_reserve(&str, capacity);
    
    /* check */
    check_res(str.capacity == capacity, "str's capacity is unexpected", &fail_cnt, tag++);
    check_res(str.len == 0, "str's len should be 0", &fail_cnt, tag++);
    check_res(str.val != NULL, "str's val shouldn't be NULL", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);

    int s_capacity = 0;
    hm_str_init_reserve(&str, s_capacity);

    /* check */
    check_res(str.capacity == s_capacity, "str's should be s_capacity", &fail_cnt, tag++);
    check_res(str.len == 0, "str's len should be 0", &fail_cnt, tag++);
    check_res(str.val != NULL, "str's val shouldn't be NULL", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    hm_str_free(&str);

    
    print_end("STR | FUNC | INIT RESERVE", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_append_cstr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | APPEND CSTR");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);

    int repeat_cnt = 64;
    int len_every_repeat = 0;
    /* get the length of every repeat append */
    for (int i = 0; i < num; i++) {
        len_every_repeat += strlen(strings[i]);
    }

    int fail = 0;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        
        for (int j = 0; j < num; j++) {
            if (hm_str_append_cstr(&str, strings[j], strlen(strings[j])) != hm_str_ret_suc) {
                fail++;
            }
        }

    }
    test_integrity(&str, &fail_cnt, tag++, repeat_cnt * len_every_repeat);
    check_res(fail == 0, "append_cstr function should return suc", &fail_cnt, tag++);

    /* verify */
    const char* s = str.val;
    size_t now_len = 0;
    fail = 0;
    for (int i = 0; i < repeat_cnt; i++) {

        for (int j = 0; j < num; j++) {
            int len = strlen(strings[j]);
            if (strncmp(s + now_len, strings[j], len)) {
                fail++;
            }
            now_len += len;
        }
    }
    check_res(fail == 0, "the some string in str is wrong", &fail_cnt, tag++);

    hm_str_free(&str);

    print_end("STR | FUNC | APPEND CSTR", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_get() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | GET");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);

    int repeat_cnt = 32;
    int len_every_repeat = 0;
    /* get the length of every repeat append */
    for (int i = 0; i < num; i++) {
        len_every_repeat += strlen(strings[i]);
    }
    char compare_str[repeat_cnt * len_every_repeat + 100];
    compare_str[0] = '\0';

    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
            strcat(compare_str, strings[j]);
        }
    }
    size_t capacity = hm_str_capacity(&str);

    /* get */
    size_t l = hm_str_len(&str);
    /* valid index */
    int fail_null = 0;
    int fail_diff = 0;
    for (int i = 0; i <= l; i++) {
        const char* index_s = hm_str_get(&str, i);
        if (index_s == NULL) {
            fail_null++;
        } else if (strcmp(index_s, compare_str + i)) {
            fail_diff++;
        }
    }
    check_res(str.capacity == capacity, "the capacity is wrong after get", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, repeat_cnt * len_every_repeat);
    check_res(fail_null == 0, "the string get by `get` should be valid when index is valid", &fail_cnt, tag++);
    check_res(fail_diff == 0, "the string get by `get` is wrong", &fail_cnt, tag++);
    
    /* invalid index */
    int fail_no_null = 0;
    for (int i = l + 1; i < l * 2; i++) {
        const char* index_s = hm_str_get(&str, i);
        if (index_s != NULL) {
            fail_no_null++;
        }
    }
    check_res(str.capacity == capacity, "the capacity is wrong after get", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, repeat_cnt * len_every_repeat);
    check_res(fail_no_null == 0, "the string get by `get` should be invalid when index is invalid", &fail_cnt, tag++);
    
    hm_str_free(&str);


    print_end("STR | FUNC | GET", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_pop() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | POP");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);

    int repeat_cnt = 64;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }
    /* pop */
    char* s = hm_str_pop(&str);
    /* it can't test integrity because str can't be used after pop */

    /* verify */
    size_t now_len = 0;
    int fail = 0;
    for (int i = 0; i < repeat_cnt; i++) {

        for (int j = 0; j < num; j++) {
            int len = strlen(strings[j]);
            if (strncmp(s + now_len, strings[j], len)) {
                fail++;
            }
            now_len += len;
        }
    }
    check_res(fail == 0, "the pop string is wrong", &fail_cnt, tag++);

    free(s);

    print_end("STR | FUNC | POP", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_clear() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | CLEAR");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);

    int repeat_cnt = 64;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }
    size_t capacity = hm_str_capacity(&str);

    /* clear */
    hm_str_clear(&str);
    check_res(str.capacity == capacity, "the capacity is wrong after clear", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);
    
    /* double clear */
    hm_str_clear(&str);
    check_res(str.capacity == capacity, "the capacity is wrong after double clear", &fail_cnt, tag++);
    test_integrity(&str, &fail_cnt, tag++, 0);

    hm_str_free(&str);

    print_end("STR | FUNC | CLEAR", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_free() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | FREE");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);

    int repeat_cnt = 64;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }

    /* free */
    hm_str_free(&str);              // use valgrid to check memory leak
    /* can't use after free */
    

    print_end("STR | FUNC | FREE", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_shrink() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | SHRINK");
    
    hm_str str;
    hm_str_init(&str);
    
    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);
    
    int repeat_cnt = 64;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }

    /* clear */
    hm_str_clear(&str);
    /* append */
    for (int i = 0; i < repeat_cnt / 10; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }

    size_t len = hm_str_len(&str);

    int fail_shrink = 0;
    int fail_no_shrink = 0;
    int fail_len = 0;
    int cnt = 10;
    for (int i = 0; i < 10; i++) {
        size_t c = hm_str_capacity(&str), l = hm_str_len(&str);
        hm_str_ret ret = hm_str_shrink(&str);
        if (l >= c / 2) {
            /* shouldn't shrink */
            if (ret != hm_str_ret_none) {
                fail_shrink++;
            }
        } else {
            /* should shrink */
            if (ret != hm_str_ret_suc) {
                fail_no_shrink++;
            }
        }
        if (str.len != len) {
            /* len should be fixed */
            fail_len++;
        }
    }
    check_res(fail_len == 0, "len is wrong when shrink str", &fail_cnt, tag++);
    check_res(fail_shrink == 0, "it shouldn't shrink str but it do", &fail_cnt, tag++);
    check_res(fail_no_shrink == 0, "it should to shrink but it not do", &fail_cnt, tag++);
    
    hm_str_free(&str);

    
    print_end("STR | FUNC | SHRINK", fail_cnt);
    HM_TEST_COUNTER
    
}

static void ft_shrink_to_fit() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | SHRINK TO FIT");
    
    hm_str str;
    hm_str_init(&str);
    
    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);
    
    int repeat_cnt = 64;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }

    /* clear */
    hm_str_clear(&str);
    /* append */
    for (int i = 0; i < repeat_cnt / 10; i++) {
        for (int j = 0; j < num; j++) {
            hm_str_append_cstr(&str, strings[j], strlen(strings[j]));
        }
    }

    size_t len = hm_str_len(&str);

    check_res(hm_str_shrink_to_fit(&str) == hm_str_ret_suc, "shrink to fit on str should return suc", &fail_cnt, tag++);
    check_res(str.capacity == len, "the capacity should be equal to len after call shrink to fit function", &fail_cnt, tag++);
    check_res(str.len = len, "the length is wrong after shrink to fit on str", &fail_cnt, tag++);
    
    hm_str_free(&str);

    
    print_end("STR | FUNC | SHRINK TO FIT", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_append_ch() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | APPEND CHARACTER");

    hm_str str;
    hm_str_init(&str);

    char chs[] = {'I', 'L', 'X', 'L', 'B', 'M', 'H', 'L', 'H', ','};
    int num = sizeof(chs) / sizeof(char);

    int repeat_cnt = 64;
    
    int fail = 0;
    /* append character */
    for (int i = 0; i <repeat_cnt; i++) {

        for (int j = 0; j < num; j++) {
            if (hm_str_append_ch(&str, chs[j]) != hm_str_ret_suc) {
                fail++;
            }
        }
    }
    test_integrity(&str, &fail_cnt, tag++, num * repeat_cnt);
    check_res(fail == 0, "append character function should return suc", &fail_cnt, tag++);

    /* verify */
    const char* val = hm_str_get(&str, 0);  // get the string
    fail = 0;

    for (int i = 0; i < repeat_cnt * num; i++) {
        if (val[i] != chs[i % num]) {
            fail++;
        }
    }
    check_res(fail == 0, "the string in str is wrong after append character", &fail_cnt, tag++);

    hm_str_free(&str);


    print_end("STR | FUNC | APPEND CHARACTER", fail_cnt);
    HM_TEST_COUNTER
}


static void ft_append() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | APPEND");

    hm_str str;
    hm_str_init(&str);

    const char* strings[] = {"a", "bb", "ccc", "dddd", "eeeee", "ffffff", "ggggggg"};
    int num = sizeof(strings) / sizeof(const char*);
    
    hm_str strs[num];
    for (int i = 0; i < num; i++) {
        hm_str_init(strs + i);
        hm_str_append_cstr(strs + i, strings[i], strlen(strings[i]));
    }

    int repeat_cnt = 64;
    int len_every_repeat = 0;
    /* get the length of every repeat append */
    for (int i = 0; i < num; i++) {
        len_every_repeat += hm_str_len(strs + i);
    }

    int fail = 0;
    /* append */
    for (int i = 0; i < repeat_cnt; i++) {
        
        for (int j = 0; j < num; j++) {
            if (hm_str_append(&str, strs + j) != hm_str_ret_suc) {
                fail++;
            }
        }

    }
    test_integrity(&str, &fail_cnt, tag++, repeat_cnt * len_every_repeat);
    check_res(fail == 0, "append function should return suc", &fail_cnt, tag++);

    /* verify */
    const char* s = str.val;
    size_t now_len = 0;
    fail = 0;
    for (int i = 0; i < repeat_cnt; i++) {

        for (int j = 0; j < num; j++) {
            int len = hm_str_len(strs + j);
            if (strncmp(s + now_len, strings[j], len)) {
                fail++;
            }
            now_len += len;
        }
    }
    check_res(fail == 0, "the some string in str is wrong", &fail_cnt, tag++);

    hm_str_free(&str);
    for (int i = 0; i < num; i++) {
        hm_str_free(strs + i);
    }

    print_end("STR | FUNC | APPEND", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_cmp() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | CMP");

    const char* s1s[] = {"ABCD", "ACG", "THE LEGEND OF LUOXIAOHEI", "Flmpx", "XL", "LL", "HMFOCX"};
    const int num = sizeof(s1s) / sizeof(const char*);

    const char* s2s[] = {"CDEF", "ACG", "THE LEGEND OF LUOXIAOHEII", "FLMPX", "XL", "TT", "XCOFMH"};

    for (int i = 0; i < num; i++) {
        hm_str str_1;
        hm_str_init(&str_1);
        hm_str_append_cstr(&str_1, s1s[i], strlen(s1s[i]));
        
        hm_str str_2;
        hm_str_init(&str_2);
        hm_str_append_cstr(&str_2, s2s[i], strlen(s2s[i]));

        int expect = strcmp(s1s[i], s2s[i]);
        if (expect < 0) expect = -1;
        else if (expect == 0) expect = 0;
        else expect = 1;

        check_res(hm_str_cmp(&str_1, &str_2) == expect, "the return value is different from strcmp", &fail_cnt, tag++);

        hm_str_free(&str_1);
        hm_str_free(&str_2);
    }
    
    print_end("STR | FUNC | CMP", fail_cnt);
    HM_TEST_COUNTER
}

static void ft_cmp_cstr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | FUNC | CMP CSTR");
    
    const char* s1s[] = {"ABCD", "ACG", "THE LEGEND OF LUOXIAOHEI", "Flmpx", "XL", "LL", "HMFOCX"};
    const int num = sizeof(s1s) / sizeof(const char*);
    
    const char* s2s[] = {"CDEFG", "ACG", "THE LEGEND OF LUOXIAOHEII", "FlmpxFLMPX", "XL", "TT", "XCOFMH"};
    
    for (int i = 0; i < num; i++) {
        hm_str str;
        hm_str_init(&str);
        hm_str_append_cstr(&str, s1s[i], strlen(s1s[i]));
        
        int expect = strcmp(s1s[i], s2s[i]);
        if (expect < 0) expect = -1;
        else if (expect == 0) expect = 0;
        else expect = 1;

        check_res(hm_str_cmp_cstr(&str, s2s[i], strlen(s2s[i])) == expect, "the return value is different from strcmp", &fail_cnt, tag++);
    
        hm_str_free(&str);
    }
    
    print_end("STR | FUNC | CMP CSTR", fail_cnt);
    HM_TEST_COUNTER
}

void function_test() {
    ft_init();
    ft_init_reserve();
    ft_append_cstr();
    ft_get();
    ft_pop();
    ft_clear();
    ft_free();
    ft_shrink();
    ft_shrink_to_fit();  
    ft_append_ch();  
    ft_append();
    ft_cmp_cstr();
    ft_cmp();
}