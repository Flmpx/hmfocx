/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */



#include <hm_str.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>



size_t hm_str_len(hm_str* str) {
    assert(str != NULL);

    return str->len;
}

size_t hm_str_capacity(hm_str* str) {
    assert(str != NULL);

    return str->capacity;
}



/**
 * Fresh str with the new capacity
 * 
 * @note - This function is used to change the capacity of str
 * 
 * @return - Return `hm_str_ret_warn` when `len of str` > `new_capacity`
 * @return - Return `hm_str_ret_error` when malloc failure
 * @return - Return `hm_str_ret_suc` when fresh str success
 */
static hm_str_ret hm_str_fresh(hm_str* str, size_t new_capacity) {
    assert(str != NULL);

    /* the new capacity can't fit the length */
    if (str->len > new_capacity) {
        return hm_str_ret_warn;
    }

    /* keep original status */
    if (str->capacity == new_capacity) {
        return hm_str_ret_suc;
    }

    /* prevent overflow */
    if (new_capacity == SIZE_MAX) {
        return hm_str_ret_error;
    }

    char* new_val = (char*)realloc(str->val, new_capacity + 1);
    if (new_val == NULL) {
        return hm_str_ret_error;
    }
    str->val = new_val;
    str->capacity = new_capacity;

    return hm_str_ret_suc;
}


/**
 * Initialize str
 */
hm_str_ret hm_str_init(hm_str* str) {
    assert(str != NULL);

    str->val = (char*)malloc(1);
    if (str->val == NULL) {
        return hm_str_ret_error;
    }
    str->val[0] = '\0';

    str->capacity = 0;
    str->len = 0;

    return hm_str_ret_suc;
}


/**
 * Reserve capacity and initialize str
 * 
 * @note - Use the parameter `capacity` to set the start capacity of this str
 * 
 * @return - Return `hm_str_ret_suc` when initialize success
 * @return - Return `hm_str_ret_error` when initialize failure
 */
hm_str_ret hm_str_init_reserve(hm_str* str, size_t capacity) {
    assert(str != NULL);

    if (hm_str_init(str) != hm_str_ret_suc) {
        return hm_str_ret_error;
    }

    if (hm_str_fresh(str, capacity) != hm_str_ret_suc) {
        /* because `hm_str_init` will malloc */
        hm_str_free(str);           
        return hm_str_ret_error;
    }

    return hm_str_ret_suc;
}


/**
 * Append str in str
 * 
 * @note - Append itself is allowed
 * 
 * @return - Return `hm_str_ret_error` when append fail
 * @return - Return `hm_str_ret_suc` when append success
 */
hm_str_ret hm_str_append(hm_str* str, hm_str* sub_str) {
    assert(str != NULL);
    assert(sub_str != NULL);

    /* prevent overflow */
    if (str->len > SIZE_MAX - sub_str->len) {
        return hm_str_ret_error;
    }

    size_t need = str->len + sub_str->len;
    if (need > str->capacity) {         // the all code block is invalid when need is `0`, so `need` > 0 when the code block is valid

        /* prevent overflow */
        if (str->capacity > SIZE_MAX / 2) {
            return hm_str_ret_error;
        }

        size_t new_capacity = str->capacity * 2;
        if (need > str->capacity * 2) {         // the `new_cpapcity` isn't be 0 even if the `str->cpacity` is 0
            new_capacity = need;                
        }
        if (hm_str_fresh(str, new_capacity) != hm_str_ret_suc) {
            return hm_str_ret_error;
        }
    }
    memmove(str->val + str->len, sub_str->val, sub_str->len);
    str->len = need;
    str->val[str->len] = '\0';

    return hm_str_ret_suc;
}


/**
 * Append string in str
 * 
 * @note - Use the parameter to set the length of sub_str
 * 
 * @return - Return `hm_str_ret_error` when append fail
 * @return - Return `hm_str_ret_suc` when append success
 * 
 * @warning - Append itself is prohibited
 * @warning - The parameter `sub_str` shouldn't be `NULL`
 */
hm_str_ret hm_str_append_cstr(hm_str* str, const char* sub_str, size_t sub_str_len) {
    assert(str != NULL);
    assert(sub_str != NULL);

    /* prevent overflow */
    if (str->len > SIZE_MAX - sub_str_len) {
        return hm_str_ret_error;
    }

    size_t need = str->len + sub_str_len;
    if (need > str->capacity) {         // the all code block is invalid when need is `0`, so `need` > 0 when the code block is valid

        /* prevent overflow */
        if (str->capacity > SIZE_MAX / 2) {
            return hm_str_ret_error;
        }

        size_t new_capacity = str->capacity * 2;
        if (need > str->capacity * 2) {         // the `new_cpapcity` isn't be 0 even if the `str->cpacity` is 0
            new_capacity = need;                
        }
        if (hm_str_fresh(str, new_capacity) != hm_str_ret_suc) {
            return hm_str_ret_error;
        }
    }
    memmove(str->val + str->len, sub_str, sub_str_len);
    str->len = need;
    str->val[str->len] = '\0';

    return hm_str_ret_suc;
}


/**
 * Append character in str
 * 
 * @return - Return `hm_str_ret_error` when append fail
 * @return - Return `hm_str_ret_suc` when append success
 */
hm_str_ret hm_str_append_ch(hm_str* str, char ch) {
    assert(str != NULL);

    if (str->len == str->capacity) {
        size_t new_capacity = 0;

        if (str->capacity) {
            /* prevent overflow */
            if (str->capacity > SIZE_MAX / 2) {
                return hm_str_ret_error;
            }
            new_capacity = str->capacity * 2;
        } else {
            new_capacity = 1;
        }
        
        if (hm_str_fresh(str, new_capacity) != hm_str_ret_suc) {
            return hm_str_ret_error;
        }

    }

    str->val[str->len] = ch;
    str->len++;
    str->val[str->len] = '\0';

    return hm_str_ret_suc;
}

/**
 * Get the str at the specified index
 * 
 * @note - `Index`  must be >= `0`, and <= `the len of str`
 * 
 * @return - Return `NULL` when `index` is out of bounds
 * 
 * @warning - Change the string is prohibited
 */
const char* hm_str_get(hm_str* str, size_t index) {
    assert(str != NULL);

    if (index > str->len) {
        return NULL;
    }

    return (const char*)(str->val + index);
}


/**
 * Pop the string from str
 * 
 * @note - The string will be removed but not free it(Memory Ownership Transfer)
 * @note - Please free this return string after use
 * 
 * @warning - The str can't be used after call this function because the lifetime of str is over
 */
char* hm_str_pop(hm_str* str) {
    assert(str != NULL);

    char* ret_val = str->val;
    memset(str, 0, sizeof(hm_str));

    return ret_val;
}

/**
 * Clear the str
 */
void hm_str_clear(hm_str* str) {
    assert(str != NULL);

    str->len = 0;
    str->val[0] = '\0';
}

/**
 * Free the str
 * 
 * @warning - The str can't be used after call this function because the lifetime of str is over
 */
void hm_str_free(hm_str* str) {
    if (str == NULL) return;

    free(str->val);
    memset(str, 0, sizeof(hm_str));
}

/**
 * Shrink the capacity of str if possible
 * 
 * @note - Shrink to the half of original capacity every call this function
 * 
 * @return - Return `hm_str_ret_suc` when shrink success
 * @return - Return `hm_str_ret_none` when the str can't be shrunk
 * @return - Return `hm_str_ret_error` when shrink failure
 */
hm_str_ret hm_str_shrink(hm_str* str) {
    assert(str != NULL);

    size_t l = str->len, c = str->capacity;
    if (l >= c / 2) {
        return hm_str_ret_none;
    }
    
    return hm_str_fresh(str, c / 2);
}


/**
 * Shrink the capacity fit to len of str if possible
 * 
 * @return - Return `hm_str_ret_suc` when shrink success
 * @return - Return `hm_str_ret_error` when shrink failure
 */
hm_str_ret hm_str_shrink_to_fit(hm_str* str) {
    assert(str != NULL);

    return hm_str_fresh(str, str->len);
}

/**
 * Cmp str_1 and str_2
 * 
 * @return - return `-1/0/1` when `str_1 <=> str_2`
 */
int hm_str_cmp(hm_str* str_1, hm_str* str_2) {
    assert(str_1 != NULL);
    assert(str_2 != NULL);
    
    return hm_str_cmp_cstr(str_1, str_2->val, str_2->len);
}

/**
 * Cmp str_1 and str_2 with length
 * 
 * @return - return `-1/0/1` when `str_1 <=> str_2`
 */
int hm_str_cmp_cstr(hm_str* str_1, const char* str_2, size_t str_2_len) {
    assert(str_1 != NULL);
    assert(str_2 != NULL);

    size_t str_1_len = str_1->len;
    size_t m = (str_1_len < str_2_len ? str_1_len : str_2_len);

    int ret = memcmp(str_1->val, str_2, m);

    if (str_1_len == str_2_len || ret != 0) {
        return ret == 0 ? 0 : (ret < 0 ? -1 : 1);
    }

    return str_1_len < str_2_len ? -1 : 1;
}