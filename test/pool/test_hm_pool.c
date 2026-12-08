/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "test_hm_pool.h"


int all_failure_num = 0;

void test_integrity(hm_pool* pool, size_t used_block_num, int* fail_cnt, int tag) {
    size_t pages = 0;
    size_t free_block_num = 0;
    
    /* get pages */
    hm_pool_page_node* page_node = pool->head_page;
    while (page_node) {
        page_node = page_node->next;
        pages++;
    }
    hm_pool_block_node* block_node = pool->head_block;
    while (block_node) {
        block_node = block_node->next;
        free_block_num++;
    }
    check_res((free_block_num + used_block_num) == pages * pool->blocks_per_page , "TEST OF INTEGRITY: used + freed != pages * blocks_per_page ", fail_cnt, tag);

} 


/**
 * Judge the location of block that pass in
 * 
 * @return - Return `used_block_in_pool` when block is used in pool
 * @return - Return `freed_block_in_pool` when block is freed in pool
 * @return - Return `other_block_in_pool` when block isn't in block
 */
enum location_block judge_memory_location(hm_pool* pool, void* block) {

    /* Is freed block ? */
    hm_pool_block_node* b_node = pool->head_block;
    while (b_node) {
        if (b_node == block) {
            return freed_block_in_pool;
        }
        b_node = b_node->next;
    }


    /* Is used block ? */
    hm_pool_page_node* p_node = pool->head_page;
    while (p_node) {
        void* min = p_node + 1;
        void* max = (char*)(p_node + 1) + pool->blocks_per_page * pool->block_size;
        if (block <= max && block >= min) {
            return used_block_in_pool;
        }
        p_node = p_node->next;
    }

    /* Oh ! others */
    return other_block_in_pool;

}


int main()
{
    function_test();
    boundary_test();
    stress_test();

    return all_failure_num;
}