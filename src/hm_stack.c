/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */


#include <hm_stack.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

size_t hm_stack_size(const hm_stack* stack) {
    assert(stack != NULL);

    return stack->top;
}

size_t hm_stack_capacity(const hm_stack* stack) {
    assert(stack != NULL);

    return stack->capacity;
}



/**
 * Initialize the stack(fixed-size stack)
 * 
 * @note - Use the parameter `capacity` to set the capacity for this stack
 * @note - If you do `NOT` want the stack to free its values, set the `free_val` function pointer to `NULL`
 * 
 * @return - Return `hm_stack_ret_error` when initialize failure
 * @return - Return `hm_stack_ret_suc` when initialize success
 */
hm_stack_ret hm_stack_init(hm_stack* stack, size_t capacity, hm_free free_val) {
    assert(stack != NULL);

    if (capacity) {
        /* prevent overflow */
        if (capacity > SIZE_MAX / sizeof(void*)) {
            return hm_stack_ret_error;
        }
        stack->vals = (void**)malloc(capacity * sizeof(void*));
        if (stack->vals == NULL) {
            return hm_stack_ret_error;
        }
    } else {
        stack->vals = NULL;
    }
    stack->dynamic_grow = false;
    stack->capacity = capacity;
    stack->free_val = free_val;
    /* Because the `size_t` type is a positive number  */
    stack->top = 0;

    return hm_stack_ret_suc;    
}


/**
 * Initialize the stack(dynamic-grow stack)
 * 
 * @note - Use the parameter `start_capacity` to set the start capacity for this stack
 * @note - If you do `NOT` want the stack to free its values, set the `free_val` function pointer to `NULL`
 * 
 * @return - Return `hm_stack_ret_error` when initialize failure
 * @return - Return `hm_stack_ret_suc` when initialize success
 */
hm_stack_ret hm_stack_init_dynamic_grow(hm_stack* stack, size_t start_capacity, hm_free free_val) {
    assert(stack != NULL);

    hm_stack_ret ret = hm_stack_init(stack, start_capacity, free_val);
    if (ret == hm_stack_ret_suc) {
        stack->dynamic_grow = true;
    }

    return ret;
}


/**
 * Check if the stack is full
 */
bool hm_stack_is_full(const hm_stack* stack) {
    assert(stack != NULL);

    return !(stack->dynamic_grow) && stack->top >= stack->capacity;
}

/**
 * Check if the stack is empty
 */
bool hm_stack_is_empty(const hm_stack* stack) {
    assert(stack != NULL);

    return stack->top == 0;
}

/**
 * Fresh stack with the new capapcity
 * 
 * @note - This function is used to change the capacity of stack
 * 
 * @return - Return `hm_stack_ret_warn` when `size of stack` > `new_capacity`
 * @return - Return `hm_stack_ret_error` when malloc failure
 * @return - Return `hm_stack_ret_suc` when fresh stack success
 */
static hm_stack_ret hm_stack_fresh(hm_stack* stack, size_t new_capacity) {
    assert(stack != NULL);

    /* the new capacity can't fit the size(top) */
    if (stack->top > new_capacity) {
        return hm_stack_ret_warn;
    }

    /* keep original status */
    if (stack->capacity == new_capacity) {
        return hm_stack_ret_suc;
    }

    /* prevent the return code of `realloc` isn't NULL  */
    if (new_capacity == 0) {
        free(stack->vals);
        stack->vals = NULL;
        stack->capacity = 0;

        return hm_stack_ret_suc;
    }

    /* prevent overflow */
    if (new_capacity > SIZE_MAX / sizeof(void*)) {
        return hm_stack_ret_error;
    }

    void** new_vals = (void**)realloc(stack->vals, new_capacity * sizeof(void*));
    if (new_vals == NULL) {
        return hm_stack_ret_error;
    }
    stack->vals = new_vals;
    stack->capacity = new_capacity;

    return hm_stack_ret_suc;
}

/**
 * Push a value to the stack
 * 
 * @return - Return `hm_stack_ret_full` when stack is full
 * @return - Return `hm_stack_ret_suc` when push success
 * @return - Return `hm_stack_ret_error` when stack is `dynamic-grow` and expand failure
 */
hm_stack_ret hm_stack_push(hm_stack* stack, void* val) {
    assert(stack != NULL);

    if (hm_stack_is_full(stack)) {
        return hm_stack_ret_full;
    }

    /* is the condition is true, indicate the stack is dynamic growth */
    if (stack->top == stack->capacity) {
        size_t new_capacity = 0;
        if (stack->capacity) {
            if (stack->capacity > SIZE_MAX / 2) {
                return hm_stack_ret_error;
            }
            /* expand to twice the origin size */
            new_capacity = stack->capacity * 2;
        } else {
            new_capacity = 1;
        }

        if (hm_stack_fresh(stack, new_capacity) != hm_stack_ret_suc) {
            return hm_stack_ret_error;
        }
        
    }

    stack->vals[stack->top++] = val;

    return hm_stack_ret_suc;
}


/**
 * Peek a value from the stack
 * 
 * @return - Return `NULL` when the stack is empty 
 */
void* hm_stack_peek(hm_stack* stack) {
    assert(stack != NULL);

    if (hm_stack_is_empty(stack)) {
        return NULL;
    }

    return stack->vals[stack->top - 1];
}

/**
 * Pop a value from the stack
 * 
 * @note - Return `NULL` when the stack is empty
 */
void* hm_stack_pop(hm_stack* stack) {
    assert(stack != NULL);

    if (hm_stack_is_empty(stack)) {
        return NULL;
    } 

    return stack->vals[--(stack->top)];
}


/**
 * Shrink the capacity of stack if possible
 * 
 * @note - Only dynamic-grow stack have a chance to shrink
 * 
 * @return - Return `hm_stack_ret_suc` when shrink success
 * @return - Return `hm_stack_ret_none` when the stack can't be shrunk
 * @return - Return `hm_stack_ret_error` when shrink failure
 */
hm_stack_ret hm_stack_shrink(hm_stack* stack) {
    assert(stack != NULL);

    if (!stack->dynamic_grow || stack->top >= stack->capacity / 2) {
        return hm_stack_ret_none;
    }
    size_t new_capacity = stack->capacity / 2;

    return hm_stack_fresh(stack, new_capacity);
}

/**
 * Shrink the capacity fit to the size of stack if possible
 * 
 * @note - Only dynamic-grow stack have a chance to shrink
 * 
 * @return - Return `hm_stack_ret_suc` when shrink success
 * @return - Return `hm_stack_ret_none` when the stack is fixed-size
 * @return - Return `hm_stack_ret_error` when shrink failure
 */
hm_stack_ret hm_stack_shrink_to_fit(hm_stack* stack) {
    assert(stack != NULL);

    if (!stack->dynamic_grow) {
        return hm_stack_ret_none;
    }

    /* size is equal to `top` */
    return hm_stack_fresh(stack, stack->top);
}


/**
 * Clear the stack 
 * 
 * @note - Only free the values(if possible),  but keep the vals array existed
 */
void hm_stack_clear(hm_stack* stack) {
    assert(stack != NULL);

    hm_free free_val = stack->free_val;
    size_t total = stack->top;
    void** vals = stack->vals;

    if (free_val) {
        for (size_t i = 0; i < total; i++) {
            free_val(vals[i]);
        }
    }
    stack->top = 0;
}

/**
 * Free all contents of the stack
 * 
 * @warning - The stack can't be used after call this function because the lifetime of stack is over
 */
void hm_stack_free(hm_stack* stack) {
    if (stack == NULL) return;

    hm_stack_clear(stack);
    free(stack->vals);
    
    memset(stack, 0, sizeof(stack));
}
