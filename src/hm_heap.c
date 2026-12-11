/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */
#include <hm_heap.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

size_t hm_heap_size(const hm_heap* heap) {
    assert(heap != NULL);

    return heap->size;
}

size_t hm_heap_capacity(const hm_heap* heap) {
    assert(heap != NULL);

    return heap->capacity;
}


/**
 * Initialize the heap(fixed-size heap)
 * 
 * @note - Use the parameter `capacity` to set the capacity for this heap
 * @note - If you do `NOT` want the heap to free its values, set the `free_val` function pointer to `NULL`
 * @note - The `cmp_val` function pointer `must not be NULL`
 * 
 * @return - Return `hm_heap_ret_error` when initialize failure
 * @return - Return `hm_heap_ret_suc` when initialize success
 */
hm_heap_ret hm_heap_init(hm_heap* heap, size_t capacity, hm_free free_val, hm_cmp cmp_val) {
    assert(heap != NULL);
    assert(cmp_val != NULL);

    if (capacity) {
        /* prevent overflow */
        if (capacity > SIZE_MAX / sizeof(void*)) {
            return hm_heap_ret_error;
        }
        heap->vals = (void**)malloc(capacity * sizeof(void*));
        if (heap->vals == NULL) {
            return hm_heap_ret_error;
        }
    } else {
        heap->vals = NULL;
    }
    heap->dynamic_grow = false;
    heap->capacity = capacity;
    heap->free_val = free_val;
    heap->cmp_val = cmp_val;
    heap->size = 0;
    
    return hm_heap_ret_suc;
}


/**
 * Initialize the heap(dynamic-grow heap)
 * 
 * @note - Use the parameter `start_capacity` to set the start capacity for this heap
 * @note - If you do `NOT` want the heap to free its values, set the `free_val` function pointer to `NULL`
 * @note - The `cmp_val` function pointer `must not be NULL`
 * 
 * @return - Return `hm_heap_ret_error` when initialize failure
 * @return - Return `hm_heap_ret_suc` when initialize success
 */
hm_heap_ret hm_heap_init_dynamic_grow(hm_heap* heap, size_t start_capacity, hm_free free_val, hm_cmp cmp_val) {
    assert(heap != NULL);
    assert(cmp_val != NULL);

    hm_heap_ret ret = hm_heap_init(heap, start_capacity, free_val, cmp_val);
    if (ret == hm_heap_ret_suc) {
        heap->dynamic_grow = true;
    }

    return ret;
}


/**
 * Check if the heap is full
 */
bool hm_heap_is_full(const hm_heap* heap) {
    assert(heap != NULL);

    return !(heap->dynamic_grow) && heap->size >= heap->capacity;
}

/**
 * Check if the heap is empty
 */
bool hm_heap_is_empty(const hm_heap* heap) {
    assert(heap != NULL);

    return heap->size == 0;
}


/**
 * Swap two values
 */
static void hm_swap(void** a, void** b) {
    void* tmp = *a;
    *a = *b;
    *b = tmp;
}

/**
 * Heap Sift Up
 * 
 * @return - Return `hm_heap_ret_warn` when kid is out of bounds
 * @return - Return `hm_heap_ret_suc` when sift up success
 */
static hm_heap_ret hm_heap_sift_up(hm_heap* heap, size_t kid) {
    assert(heap != NULL);

    size_t s = heap->size;
    if (kid >= s) {
        return hm_heap_ret_warn;
    }
    void** vals = heap->vals;
    while (kid > 0) {
        size_t parent = (kid - 1) / 2;
        if (heap->cmp_val(vals[parent], vals[kid]) <= 0) {
            break;
        } else {
            hm_swap(&vals[parent], &vals[kid]);
            kid = parent;
        }
    }

    return hm_heap_ret_suc;
}



/**
 * Heap Sift Down
 * 
 * @return - Return `hm_heap_ret_warn` when parent is out of bounds
 * @return - Return `hm_heap_ret_suc` when sift down success
 */
static hm_heap_ret hm_heap_sift_down(hm_heap* heap, size_t parent) {
    assert(heap != NULL);

    size_t s = heap->size;
    if (parent >= s) {
        return hm_heap_ret_warn;
    }
    void** vals = heap->vals;

    /* parent should have kids */
    while (2 * parent + 1 < s) {
        size_t l = 2 * parent + 1;
        size_t r = l + 1;
        size_t min;
        if (r < s) {
            min = heap->cmp_val(vals[l], vals[r]) < 0 ? l : r;
        } else {
            min = l;
        }
        if (heap->cmp_val(vals[parent], vals[min]) <= 0) {
            break;
        } else {
            hm_swap(&vals[parent], &vals[min]);
            parent = min;
        }
    }

    return hm_heap_ret_suc;
}


/**
 * Fresh heap with the new capapcity
 * 
 * @note - This function is used to change the capacity of heap
 * 
 * @return - Return `hm_heap_ret_warn` when `size of heap` > `new_capacity`
 * @return - Return `hm_heap_ret_error` when malloc failure
 * @return - Return `hm_heap_ret_suc` when fresh heap success
 */
static hm_heap_ret hm_heap_fresh(hm_heap* heap, size_t new_capacity) {
    assert(heap != NULL);

    /* the new capacity can't fit the size */
    if (heap->size > new_capacity) {
        return hm_heap_ret_warn;
    }

    /* keep original status */
    if (heap->capacity == new_capacity) {
        return hm_heap_ret_suc;
    }

    /* prevent the return code of `realloc` isn't NULL  */
    if (new_capacity == 0) {
        free(heap->vals);
        heap->vals = NULL;
        heap->capacity = 0;

        return hm_heap_ret_suc;
    }

    /* prevent overflow */
    if (new_capacity > SIZE_MAX / sizeof(void*)) {
        return hm_heap_ret_error;
    }

    void** new_vals = (void**)realloc(heap->vals, new_capacity * sizeof(void*));
    if (new_vals == NULL) {
        return hm_heap_ret_error;
    }
    heap->vals = new_vals;
    heap->capacity = new_capacity;

    return hm_heap_ret_suc;
}


/**
 * Insert a value to the heap
 * 
 * @return - Return `hm_heap_ret_full` when heap is full
 * @return - Return `hm_heap_ret_suc` when insert success
 * @return - Return `hm_heap_ret_error` when heap is `dynamic-grow` and expand failure
 */
hm_heap_ret hm_heap_insert(hm_heap* heap, void* val) {
    assert(heap != NULL);

    if (hm_heap_is_full(heap)) {
        return hm_heap_ret_full;
    }

    /* is the condition is true, indicate the heap is dynamic growth */
    if (heap->size == heap->capacity) {
        size_t new_capacity = 0;
        if (heap->capacity) {
            if (heap->capacity > SIZE_MAX / 2) {
                return hm_heap_ret_error;
            }
            /* expand to twice the origin size */
            new_capacity = heap->capacity * 2;
        } else {
            new_capacity = 1;
        }

        if (hm_heap_fresh(heap, new_capacity) != hm_heap_ret_suc) {
            return hm_heap_ret_error;
        }
    }
    heap->vals[heap->size++] = val;
    hm_heap_sift_up(heap, heap->size - 1);

    return hm_heap_ret_suc;
}

/**
 * Peek a value from the heap
 * 
 * @return - Return `NULL` when the heap is empty 
 */
void* hm_heap_peek(hm_heap* heap) {
    assert(heap != NULL);

    if (hm_heap_is_empty(heap)) {
        return NULL;
    }

    return heap->vals[0];
}

/**
 * Extract a value from the heap
 * 
 * @return - Return `NULL` when the heap is empty
 */
void* hm_heap_extract(hm_heap* heap) {
    assert(heap != NULL);

    if (hm_heap_is_empty(heap)) {
        return NULL;
    }
    void* val = heap->vals[0];
    heap->vals[0] = heap->vals[--heap->size];
    /* it will return warn when size == 0, but it can be ignored */
    hm_heap_sift_down(heap, 0);

    return val;
}

/**
 * Build a heap(fixed-size heap) by the pass-in vals and some parameter
 * 
 * @note - The `cmp_val` function pointer `must not be NULL`
 * 
 * @return - Return `hm_heap_ret_warn` when `size` > `capacity`
 * @return - Return `hm_heap_ret_suc` when build success
 * 
 * @warning - `vals` should be located in `heap memory` of system
 */
hm_heap_ret hm_heap_build(hm_heap* heap, void** vals, size_t size, size_t capacity, hm_free free_val, hm_cmp cmp_val) {
    assert(heap != NULL);
    assert(cmp_val != NULL);

    if (size > capacity) {
        return hm_heap_ret_warn;
    }

    heap->dynamic_grow = false;
    heap->capacity = capacity;
    heap->size = size;
    heap->cmp_val = cmp_val;
    heap->free_val = free_val;
    heap->vals = vals;
    
    if (size > 1) {
        for (size_t i = 0; i <= ((size - 1) - 1) / 2; i++) {
            size_t parent = ((size - 1) - 1) / 2 - i;
            hm_heap_sift_down(heap, parent);
        }
    }

    return hm_heap_ret_suc;
}


/**
 * Build a heap(dynamic-grow heap) by the pass-in vals and some parameter
 * 
 * @note - The `cmp_val` function pointer `must not be NULL`
 * 
 * @return - Return `hm_heap_ret_warn` when `size` > `capacity`
 * @return - Return `hm_heap_ret_suc` when build success
 * 
 * @warning - `vals` should be located in `heap memory` of system
 */
hm_heap_ret hm_heap_build_dynamic_grow(hm_heap* heap, void** vals, size_t size, size_t capacity, hm_free free_val, hm_cmp cmp_val) {
    assert(heap != NULL);
    assert(cmp_val != NULL);

    hm_heap_ret ret = hm_heap_build(heap, vals, size, capacity, free_val, cmp_val);
    if (ret == hm_heap_ret_suc) {
        heap->dynamic_grow = true;
    }

    return ret;
}


/**
 * Rebuild heap by the new cmp function
 * 
 * @note - The `new_cmp_val` function pointer `must not be NULL`
 */
void hm_heap_rebuild(hm_heap* heap, hm_cmp new_cmp_val) {
    assert(heap != NULL);
    assert(new_cmp_val != NULL);

    heap->cmp_val = new_cmp_val;

    size_t size = heap->size;
    if (size > 1) {
        for (size_t i = 0; i <= ((size - 1) - 1) / 2; i++) {
            size_t parent = ((size - 1) - 1) / 2 - i;
            hm_heap_sift_down(heap, parent);
        }
    }
}

/**
 * Shrink the capacity of heap if possible
 * 
 * @note - Only dynamic-grow heap have a chance to shrink
 * 
 * @return - Return `hm_heap_ret_suc` when shrink success
 * @return - Return `hm_heap_ret_none` when the heap can't be shrunk
 * @return - Return `hm_heap_ret_error` when shrink failure
 */
hm_heap_ret hm_heap_shrink(hm_heap* heap) {
    assert(heap != NULL);

    if (!heap->dynamic_grow || heap->size >= heap->capacity / 2) {
        return hm_heap_ret_none;
    }

    size_t new_capacity = heap->capacity / 2;

    return hm_heap_fresh(heap, new_capacity);
}

/**
 * Shrink the capacity fit to size of arr if possible
 * 
 * @note - Only dynamic-grow heap have a chance to shrink
 * 
 * @return - Return `hm_heap_ret_suc` when shrink success
 * @return - Return `hm_heap_ret_none` when the heap is fixed-size
 * @return - Return `hm_heap_ret_error` when shrink failure
 */
hm_heap_ret hm_heap_shrink_to_fit(hm_heap* heap) {
    assert(heap != NULL);

    if (!heap->dynamic_grow) {
        return hm_heap_ret_none;
    }

    return hm_heap_fresh(heap, heap->size);
}

/**
 * Clear the heap 
 * 
 * @note - Only free the values(if possible),  but keep the vals array existed
 */
void hm_heap_clear(hm_heap* heap) {
    assert(heap != NULL);

    hm_free free_val = heap->free_val;
    size_t total = heap->size;
    void** vals = heap->vals;

    if (free_val) {
        for (size_t i = 0; i < total; i++) {
            free_val(vals[i]);
        }
    }

    heap->size = 0;
}

/**
 * Free all contents of the heap
 * 
 * @warning - The heap can't be used after call this function because the lifetime of heap is over
 */
void hm_heap_free(hm_heap* heap) {
    if (heap == NULL) return;

    hm_heap_clear(heap);
    free(heap->vals);
    
    memset(heap, 0, sizeof(hm_heap));
}