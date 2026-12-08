/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */
#include "test_hm_map.h"

int all_failure_num = 0;

void test_integrity(hm_map* map, int* fail_cnt, int tag, size_t size, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key, hm_free free_val) {

    check_res(map->cmp_key == cmp_key, "TEST OF INTEGRITY: map's cmp_key is unexpected", fail_cnt, tag);
    check_res(map->hash_key == hash_key, "TEST OF INTEGRITY: map's hash_key is unexpected", fail_cnt, tag);
    check_res(map->free_key == free_key, "TEST OF INTEGRITY: map's free_key is unexpected", fail_cnt, tag);
    check_res(map->free_val == free_val, "TEST OF INTEGRITY: map's free_val is unexpected", fail_cnt, tag);
    
    check_res(!(map->len == 0 && map->buckets != NULL), "TEST OF INTEGRITY: map's len is 0, but buckets isn't NULL", fail_cnt, tag);
    check_res(!(map->len == 0 && map->buckets_status != NULL), "TEST OF INTEGRITY: map's len is 0, but buckets_status isn't NULL", fail_cnt, tag);
    check_res(!(map->len != 0 && map->buckets == NULL), "TEST OF INTEGRITY: map's isn't 0, but buckets is NULL", fail_cnt, tag);
    check_res(!(map->len != 0 && map->buckets_status == NULL), "TEST OF INTEGRITY: map's isn't 0, but buckets_status is NULL", fail_cnt, tag);
    
    
    /* size [exist | none | del] */
    
    int len = map->len;
    
    int existed = 0, none = 0, del = 0;
    int others = 0;
    for (int i = 0; i < len; i++) {
        switch (map->buckets_status[i]) {
            case hm_exist_in_map: existed++; break;
            case hm_del_in_map: del++; break;
            case hm_none_in_map: none++; break;
            default: others++; break;
        }
    }
    
    check_res(others == 0, "TEST OF INTEGRITY: there are unkown tag of entry_status in map", fail_cnt, tag);
    check_res(map->size == size, "TEST OF INTEGRITY: map's size isn't the expected size", fail_cnt, tag);
    check_res(map->size <= map->len, "TEST OF INTEGRITY: map's `len` isn't greater than `size`", fail_cnt, tag);
    check_res(existed == map->size, "TEST OF INTEGRITY: the real size is different from map's size", fail_cnt, tag);
}


int main()
{
    function_test();
    boundary_test();
    stress_test();

    return all_failure_num;
}