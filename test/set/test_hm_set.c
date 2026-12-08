/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_set.h"

int all_failure_num = 0;

void test_integrity(hm_set* set, int* fail_cnt, int tag, size_t size, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key) {

    check_res(set->cmp_key == cmp_key, "TEST OF INTEGRITY: set's cmp_key is unexpected", fail_cnt, tag);
    check_res(set->hash_key == hash_key, "TEST OF INTEGRITY: set's hash_key is unexpected", fail_cnt, tag);
    check_res(set->free_key == free_key, "TEST OF INTEGRITY: set's free_key is unexpected", fail_cnt, tag);

    check_res(!(set->len == 0 && set->buckets != NULL), "TEST OF INTEGRITY: set's len is 0, but buckets isn't NULL", fail_cnt, tag);
    check_res(!(set->len == 0 && set->buckets_status != NULL), "TEST OF INTEGRITY: set's len is 0, but buckets_status isn't NULL", fail_cnt, tag);
    check_res(!(set->len != 0 && set->buckets == NULL), "TEST OF INTEGRITY: set's isn't 0, but buckets is NULL", fail_cnt, tag);
    check_res(!(set->len != 0 && set->buckets_status == NULL), "TEST OF INTEGRITY: set's isn't 0, but buckets_status is NULL", fail_cnt, tag);

    /* size [exist | none | del] */
    int len = set->len;

    int existed = 0, none = 0, del = 0;
    int others = 0;
    for (int i = 0; i < len; i++) {
        switch (set->buckets_status[i]) {
            case hm_exist_in_set: existed++; break;
            case hm_del_in_set: del++; break;
            case hm_none_in_set: none++; break;
            default: others++; break;
        }
    }
    
    check_res(others == 0, "TEST OF INTEGRITY: there are unkown tag of entry_status in set", fail_cnt, tag);
    check_res(set->size == size, "TEST OF INTEGRITY: set's size isn't the expected size", fail_cnt, tag);
    check_res(set->size <= set->len, "TEST OF INTEGRITY: set's `len` isn't greater than `size`", fail_cnt, tag);
    check_res(existed == set->size, "TEST OF INTEGRITY: the real size is different from set's size", fail_cnt, tag);
}


int main()
{
    function_test();
    boundary_test();
    stress_test();

    return all_failure_num;
}