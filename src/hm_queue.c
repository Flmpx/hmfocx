/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include <hm_queue.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>


size_t hm_queue_size(const hm_queue* queue) {
    assert(queue != NULL);

    return queue->size;
}

size_t hm_queue_capacity(const hm_queue* queue) {
    assert(queue != NULL);

    return queue->capacity;
}


/**
 * Initialize the queue(fixed-size queue)
 * 
 * @note - Use the parameter `capacity` to set the capacity for this queue
 * @note - If you do `NOT` want the queue to free its values, set the `free_val` function pointer to `NULL`
 * 
 * @return - Return `hm_queue_ret_error` when initialize failure
 * @return - Return `hm_queue_ret_suc` when initialize success
 */
hm_queue_ret hm_queue_init(hm_queue* queue, size_t capacity, hm_free free_val) {
    assert(queue != NULL);

    if (capacity) {
        /* prevent overflow */
        if (capacity > SIZE_MAX / sizeof(void*)) {
            return hm_queue_ret_error;
        }
        queue->vals = (void**)malloc(capacity * sizeof(void*));
        if (queue->vals == NULL) {
            return hm_queue_ret_error;
        }
    } else {
        queue->vals = NULL;
    }
    queue->dynamic_grow = false;
    queue->capacity = capacity;
    queue->free_val = free_val;
    queue->front = queue->rear = 0;
    queue->size = 0;

    return hm_queue_ret_suc;
}


/**
 * Initialize the queue(dynamic-grow queue)
 * 
 * @note - Use the parameter `start_capacity` to set the start capacity for this queue
 * @note - If you do `NOT` want the queue to free its values, set the `free_val` function pointer to `NULL`
 * 
 * @return - Return `hm_queue_ret_error` when initialize failure
 * @return - Return `hm_queue_ret_suc` when initialize success
 */
hm_queue_ret hm_queue_init_dynamic_grow(hm_queue* queue, size_t start_capacity, hm_free free_val) {
    assert(queue != NULL);

    hm_queue_ret ret = hm_queue_init(queue, start_capacity, free_val);
    if (ret == hm_queue_ret_suc) {
        queue->dynamic_grow = true;
    }

    return ret;
}


/**
 * Check if the queue is full
 */
bool hm_queue_is_full(const hm_queue* queue) {
    assert(queue != NULL);

    return !(queue->dynamic_grow) && queue->size >= queue->capacity;
}



/**
 * Check if the queue is empty
 */
bool hm_queue_is_empty(const hm_queue* queue) {
    assert(queue != NULL);

    return queue->size == 0;
}

/**
 * Fresh queue with the new capapcity
 * 
 * @note - This function is used to change the capacity of queue
 * 
 * @return - Return `hm_queue_ret_warn` when `size of queue` > `new_capacity`
 * @return - Return `hm_queue_ret_error` when malloc failure
 * @return - Return `hm_queue_ret_suc` when fresh queue success
 */
static hm_queue_ret hm_queue_fresh(hm_queue* queue, size_t new_capacity) {
    assert(queue != NULL);

    /* the new capacity can't fit the size */
    if (queue->size > new_capacity) {
        return hm_queue_ret_warn;
    }

    /* keep original status */
    if (queue->capacity == new_capacity) {
        return hm_queue_ret_suc;
    }

    /* prevent the return code of `realloc` isn't NULL  */
    if (new_capacity == 0) {
        free(queue->vals);
        queue->vals = NULL;
        queue->capacity = 0;

        return hm_queue_ret_suc;
    }

    /* prevent overflow */
    if (new_capacity > SIZE_MAX / sizeof(void*)) {
        return hm_queue_ret_error;
    }

    void** new_vals = (void**)malloc(sizeof(void*) * new_capacity);

    if (new_vals == NULL) {
        return hm_queue_ret_error;
    }

    size_t size = queue->size;
    size_t capacity = queue->capacity;
    size_t front = queue->front;
    void** vals = queue->vals;
    
    for (size_t i = 0; i < size; i++) {
        size_t pos = (i + front) % capacity;
        new_vals[i] = vals[pos];
    }

    free(queue->vals);
    queue->vals = new_vals;
    queue->front = 0;
    /* the rear should be 0 when size is equal to capacity */
    queue->rear = queue->size % new_capacity;   
    queue->capacity = new_capacity;

    return hm_queue_ret_suc;
}



/**
 * Enqueue a value to the queue
 * 
 * @return - Return `hm_queue_ret_full` when queue is full
 * @return - Return `hm_queue_ret_suc` when enqueue succee
 * @return - Return `hm_queue_ret_error` when queue is `dynamic-grow` and expand failure
 */
hm_queue_ret hm_queue_enq(hm_queue* queue, void* val) {
    assert(queue != NULL);

    if (hm_queue_is_full(queue)) {
        return hm_queue_ret_full;
    }

    /* if the condition is true, indicate the queue is dynamic growth */
    if (queue->size == queue->capacity) {
        size_t new_capacity = 0;
        if (queue->capacity) {
            if (queue->capacity > SIZE_MAX / 2) {
                return hm_queue_ret_error;
            }
            /* expand to twice the origin size */
            new_capacity = queue->capacity * 2;
        } else {
            new_capacity = 1;
        }

        if (hm_queue_fresh(queue, new_capacity) != hm_queue_ret_suc) {
            return hm_queue_ret_error;
        }
        
    }

    queue->vals[queue->rear] = val;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->size++;

    return hm_queue_ret_suc;
}

/**
 * Peek a value from the queue
 * 
 * @return - Return `NULL` when the queue is empty 
 */
void* hm_queue_peek(hm_queue* queue) {
    assert(queue != NULL);

    if (hm_queue_is_empty(queue)) {
        return NULL;
    }

    return queue->vals[queue->front];
}

/**
 * Dequeue a value from the queue
 * 
 * @return - Return `NULL` when the queue is empty
 */
void* hm_queue_deq(hm_queue* queue) {
    assert(queue != NULL);

    if (hm_queue_is_empty(queue)) {
        return NULL;
    }
    void* val = queue->vals[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;

    return val;
}


/**
 * Shrink the capacity of queue if possible
 * 
 * @note - Only dynamic-grow queue have a chance to shrink
 * 
 * @return - Return `hm_queue_ret_suc` when shrink success
 * @return - Return `hm_queue_ret_none` when the queue can't be shrunk
 * @return - Return `hm_queue_ret_error` when shrink failure
 */
hm_queue_ret hm_queue_shrink(hm_queue* queue) {
    assert(queue != NULL);

    if (!queue->dynamic_grow || queue->size >= queue->capacity / 2) {
        return hm_queue_ret_none;
    }

    size_t new_capacity = queue->capacity / 2;

    return hm_queue_fresh(queue, new_capacity);
}

/**
 * Shrink the capacity fit to size of queue if possible
 * 
 * @note - Only dynamic-grow queue have a chance to shrink
 * 
 * @return - Return `hm_queue_ret_suc` when shrink success
 * @return - Return `hm_queue_ret_none` when the queue is fixed-size
 * @return - Return `hm_queue_ret_error` when shrink failure
 */
hm_queue_ret hm_queue_shrink_to_fit(hm_queue* queue) {
    assert(queue != NULL);

    if (!queue->dynamic_grow) {
        return hm_queue_ret_none;
    }

    return hm_queue_fresh(queue, queue->size);
}

/**
 * Clear the queue 
 * 
 * @note - Only free the values(if possible),  but keep the vals array existed
 */
void hm_queue_clear(hm_queue* queue) {
    assert(queue != NULL);

    size_t size = queue->size;
    size_t capacity = queue->capacity;
    size_t front = queue->front;
    void** vals = queue->vals;
    hm_free free_val = queue->free_val;

    if (free_val) {
        for (size_t i = 0; i < size; i++) {
            size_t pos = (front + i) % capacity;
            free_val(vals[pos]);
        }
    }
    queue->front = queue->rear = 0;
    queue->size = 0;
}



/**
 * Free all contents of the queue
 * 
 * @warning - The queue can't be used after call this function because the lifetime of queue is over
 */
void hm_queue_free(hm_queue* queue) {
    if (queue == NULL) return;

    hm_queue_clear(queue);
    free(queue->vals);

    memset(queue, 0, sizeof(hm_queue));
}

