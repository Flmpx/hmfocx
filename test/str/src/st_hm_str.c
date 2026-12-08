/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "../test_hm_str.h"

#include <string.h>
#include <stdlib.h>

static void st_str_append_cstr() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND CSTR");


    const char* string = "abcdefghigklmnopqrstuvwxyz1234567890, Hello, I'm Flmpx, Could you give me a star. This a library about hm. HM is my flag";

    size_t len_every = strlen(string);

    size_t nums[] = {1000000, 2000000, 5000000, 10000000, 20000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init(&str);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            if (hm_str_append_cstr(&str, string, strlen(string)) != hm_str_ret_suc) {
                fail++;
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * len_every, nums[i]);
        check_res(fail == 0, "append_cstr should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, len_every * nums[i]);
        /* verify */
        fail = 0;
        for (int j = 0; j < nums[i]; j++) {
            const char* s = hm_str_get(&str, j * len_every);
            if (strncmp(s, string, len_every)) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }
    

    print_end("STR | STRESS | APPEND CSTR", fail_cnt);
    HM_TEST_COUNTER
}


static void st_str_append_cstr_with_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND CSTR WITH RESERVE");


    const char* string = "abcdefghigklmnopqrstuvwxyz1234567890, Hello, I'm Flmpx, Could you give me a star. This a library about hm. HM is my flag";

    size_t len_every = strlen(string);

    size_t nums[] = {1000000, 2000000, 5000000, 10000000, 20000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init_reserve(&str, nums[i] * len_every);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            if (hm_str_append_cstr(&str, string, strlen(string)) != hm_str_ret_suc) {
                fail++;
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * len_every, nums[i]);
        check_res(fail == 0, "append_cstr should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, len_every * nums[i]);
        /* verify */
        fail = 0;
        for (int j = 0; j < nums[i]; j++) {
            const char* s = hm_str_get(&str, j * len_every);
            if (strncmp(s, string, len_every)) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append with reserve stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }
    

    print_end("STR | STRESS | APPEND CSTR WITH RESERVE", fail_cnt);
    HM_TEST_COUNTER
}

static void st_str_append_ch() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND CHARACTER");


    char chs[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 
                  'H', 'I', 'G', 'K', 'L', 'M', 'N', 
                  'O', 'P', 'Q',      'R', 'S', 'T', 
                  'U', 'V', 'W',      'X', 'Y', 'Z'};

    size_t ch_num = sizeof(chs) / sizeof(char);

    size_t nums[] = {1000000, 5000000, 10000000, 50000000, 100000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init(&str);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            for (int k = 0; k < ch_num; k++) {
                if (hm_str_append_ch(&str, chs[k]) != hm_str_ret_suc) {
                    fail++;
                }
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * ch_num, nums[i] * ch_num);
        check_res(fail == 0, "append should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, ch_num * nums[i]);

        /* verify */
        fail = 0;
        const char* val = hm_str_get(&str, 0);
        for (size_t j = 0; j < nums[i] * ch_num; j++) {
            if (val[j] != chs[j % ch_num]) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append characters stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }
    

    print_end("STR | STRESS | APPEND CHARACTER", fail_cnt);
    HM_TEST_COUNTER
}


static void st_str_append_ch_with_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND CHARACTER WITH RESERVE");


    char chs[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 
                  'H', 'I', 'G', 'K', 'L', 'M', 'N', 
                  'O', 'P', 'Q',      'R', 'S', 'T', 
                  'U', 'V', 'W',      'X', 'Y', 'Z'};

    size_t ch_num = sizeof(chs) / sizeof(char);

    size_t nums[] = {1000000, 5000000, 10000000, 50000000, 100000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init_reserve(&str, nums[i] * cnt);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            for (int k = 0; k < ch_num; k++) {
                if (hm_str_append_ch(&str, chs[k]) != hm_str_ret_suc) {
                    fail++;
                }
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * ch_num, nums[i] * ch_num);
        check_res(fail == 0, "append should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, ch_num * nums[i]);

        /* verify */
        fail = 0;
        const char* val = hm_str_get(&str, 0);
        for (size_t j = 0; j < nums[i] * ch_num; j++) {
            if (val[j] != chs[j % ch_num]) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append characters with reserve stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }
    

    print_end("STR | STRESS | APPEND CHARACTER WITH RESERVE", fail_cnt);
    HM_TEST_COUNTER
}



static void st_str_append() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND");


    const char* string = "abcdefghigklmnopqrstuvwxyz1234567890, Hello, I'm Flmpx, Could you give me a star. This a library about hm. HM is my flag";

    hm_str sub_str;
    hm_str_init(&sub_str);
    hm_str_append_cstr(&sub_str, string, strlen(string));

    size_t len_every = hm_str_len(&sub_str);

    size_t nums[] = {1000000, 2000000, 5000000, 10000000, 20000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init(&str);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            if (hm_str_append(&str, &sub_str) != hm_str_ret_suc) {
                fail++;
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * len_every, nums[i]);
        check_res(fail == 0, "append should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, len_every * nums[i]);
        /* verify */
        fail = 0;
        for (int j = 0; j < nums[i]; j++) {
            const char* s = hm_str_get(&str, j * len_every);
            if (strncmp(s, string, len_every)) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }

    hm_str_free(&sub_str);
    

    print_end("STR | STRESS | APPEND", fail_cnt);
    HM_TEST_COUNTER
}

static void st_str_append_with_reserve() {
    int fail_cnt = 0;
    int tag = 0;
    print_run("STR | STRESS | APPEND WITH RESERVE");


    const char* string = "abcdefghigklmnopqrstuvwxyz1234567890, Hello, I'm Flmpx, Could you give me a star. This a library about hm. HM is my flag";

    hm_str sub_str;
    hm_str_init(&sub_str);
    hm_str_append_cstr(&sub_str, string, strlen(string));

    size_t len_every = hm_str_len(&sub_str);

    size_t nums[] = {1000000, 2000000, 5000000, 10000000, 20000000};
    int cnt = sizeof(nums) / sizeof(size_t);
    for (int i = 0; i < cnt; i++) {
        hm_str str;
        hm_str_init_reserve(&str, nums[i] * len_every);
        int fail = 0;
        clock_t start = clock();
        for (int j = 0; j < nums[i]; j++) {
            if (hm_str_append(&str, &sub_str) != hm_str_ret_suc) {
                fail++;
            }
        }
        clock_t end = clock();
        print_run_time("APPEND", start, end, nums[i] * len_every, nums[i]);
        check_res(fail == 0, "append should return suc", &fail_cnt, tag++);
        test_integrity(&str, &fail_cnt, tag++, len_every * nums[i]);
        /* verify */
        fail = 0;
        for (int j = 0; j < nums[i]; j++) {
            const char* s = hm_str_get(&str, j * len_every);
            if (strncmp(s, string, len_every)) {
                fail++;
            }
        }
        check_res(fail == 0, "the string in str is wrong after append stressful", &fail_cnt, tag++);
        hm_str_free(&str);
    }

    hm_str_free(&sub_str);
    

    print_end("STR | STRESS | APPEND WITH RESERVE", fail_cnt);
    HM_TEST_COUNTER
}


void stress_test() {
    st_str_append();   
    st_str_append_with_reserve();
    st_str_append_cstr();        
    st_str_append_cstr_with_reserve();
    st_str_append_ch();
    st_str_append_ch_with_reserve();
}