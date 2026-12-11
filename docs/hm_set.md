<a id = "head"></a>

# The detailed information about `hm_set`

## Navigation
- [Introduction](#intro)
- [Functions](#func)
    - [Small Functions](#smallfunc)
    - [Initialize](#init)
    - [Insert](#insert)
    - [Get](#get)
    - [Pop](#pop)
    - [Iterator](#iter)
    - [Del](#del)
    - [Shrink](#shrink)
    - [ReHash](#rehash)
    - [Clear](#clear)
    - [Free](#free)
- [Other Things](#otherthings)
- [Other Containers](#othercontainer)


<a id = "intro"></a>

## Introduction
- You can pass a pointer to any key into this set
- It provides basic set operations


<a id = "func"></a>

## Functions


>  [!Note]  
>  - Most of the functions will **abort**(in debug build) when `hm_set* & hm_set_iter*` is `NULL`, so, you have to make sure the pointer is valid
>  - **Exception:** Pass `NULL` in `hm_set_free()` is allowed
>  - Whether other pointer parameters can be `NULL` depends on the function comments below

<br><br><br>



<a id = "smallfunc"></a>

> **Small Functions**
```c
size_t hm_set_size(const hm_set* set);
size_t hm_set_len(const hm_set* set);

/**
 * Get the load factor of the set 
 * 
 * @return Return a **negative number** when the length of the set is **0**
 */
double hm_set_get_load_factor(const hm_set* set);
```
<br><br><br>


<a id = "init"></a>

> **Initialize**
```c
/**
 * Initialize set
 * 
 * @note This function requires not only **free** function for keys, but also **hash** and **cmp** functions for keys
 * @note Like **list**, the **free_key** parameters is optional (can be NULL), but **hash_key** and **cmp_key** must not be NULL
 */
void hm_set_init(hm_set* set, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key);

/**
 * Reserve capacity and initialize set
 * 
 * @note This function requires not only **free** function for keys, but also **hash** and **cmp** functions for keys
 * @note Like **list**, the **free_key** parameters is optional (can be NULL), but **hash_key** and **cmp_key** must not be NULL
 * @note Use the parameter **len** to set the start length of this set, the **min_len** is 17, **len** will be **min_len** if **len** < **min_len**
 * 
 * @return Return **hm_set_ret_error** when initialize failure
 * @return Return **hm_set_ret_suc** when initialize success
 */
hm_set_ret hm_set_init_reserve(hm_set* set, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key, size_t len);
```
<details>
<summary>try: init</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

void print_set_status(hm_set* set) {
    printf("size: %zu, length: %zu\n", hm_set_size(set), hm_set_len(set));
}

int main() 
{
    hm_set set;

    /* init */
    hm_set_init(&set, hash, cmp, free);
    print_set_status(&set);
    hm_set_free(&set);
    
    /* init with reverse */
    int start_len = 1314;
    hm_set_init_reserve(&set, hash, cmp, free, start_len);
    print_set_status(&set);
    hm_set_free(&set);

    return 0;
}
```

<details>
<summary>run result</summary>

```txt
size: 0, length: 0
size: 0, length: 1314
```
</details>

</details>
<br><br><br>



<a id = "insert"></a>

> **Insert**
```c
/**
 * Insert a key into the set
 * 
 * @note If the key already exists, the old entry(key) remains in the set. And return **hm_set_ret_existed**. Therefore, you should handle this special situation
 * 
 * @return Return **hm_set_ret_suc** when insert success
 * @return Return **hm_set_ret_error** when insert failure 
 * @return Return **hm_set_ret_existed** when the key has existed in set
 */
hm_set_ret hm_set_insert(hm_set* set, void* key);
```



<a id = "get"></a>

> **Get**
```c
/**
 * Get a entry in the set
 * 
 * @note Entry contains pointer to key
 * 
 * @return Return **(hm_set_entry){NULL}** when key is not existed in set
 * 
 * @warning Change key is prohibited
 */
hm_set_entry hm_set_get(hm_set* set, const void* key);
```
<details>
<summary>try: insert & get</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}


void print_set(hm_set* set, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(set, &i);
        int* k = e.key;
        if (k) {
            printf("| k: %d\n", *k);
        }
    }
    printf("\n");
}

int main() 
{
    int num = 6;

    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_set(&set, num);

    /* insert same key; */
    int* k = (int*)malloc(sizeof(int));
    *k = 5;
    if (hm_set_insert(&set, k) == hm_set_ret_existed) {
        /* handle this special situation -- free key */
        free(k);
    }
    print_set(&set, num);

    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0
| k: 1
| k: 2
| k: 3
| k: 4
| k: 5

| k: 0
| k: 1
| k: 2
| k: 3
| k: 4
| k: 5

```
</details>

</details>
<br><br><br>




<a id = "pop"></a>

> **Pop**

```c
/**
 * Pop the entry associated with the given key
 * 
 * @note The entry will be removed but not free its memory(Memory Ownership Transfer)
 * @note Entry contains pointer to key
 * 
 * @return Return **(hm_set_entry){NULL}** when key is not existed in set
 */
hm_set_entry hm_set_pop(hm_set* set, const void* key);
```

<details>
<summary>try: pop</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}


void print_set(hm_set* set, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(set, &i);
        int* k = e.key;
        if (k) {
            printf("| k: %d\n", *k);
        }
    }
    printf("\n");
}

int main() 
{
    int num = 6;

    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_set(&set, num);

    /* pop | key: 2 */
    int key = 2;
    hm_set_entry e = hm_set_pop(&set, &key);
    print_set(&set, num);

    /* print poped entry */
    int* k = e.key;
    if (k) {
        printf("pop entry:\n| k: %d\n", *k);
    }

    free(k);    // memory ownership swap is happend, so, you should free it
    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0
| k: 1
| k: 2
| k: 3
| k: 4
| k: 5

| k: 0
| k: 1
| k: 3
| k: 4
| k: 5

pop entry:
| k: 2
```

</details>

</details>
<br><br><br>








<a id = "del"></a>

> **Del**
```c
/**
 * Delete the entry associated with the given key
 * 
 * @return Return **hm_set_ret_suc** when delete success
 * @return Return **hm_set_ret_none** when key is not existed in set
 */
hm_set_ret hm_set_del(hm_set* set, const void* key);
```
<details>
<summary>try: del</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

char* val[] = {"xl", "oi", "i", "hate", "love", "so", "family"};

int num = sizeof(val) / sizeof(char*);

void print_set(hm_set* set, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(set, &i);
        int* k = e.key;
        if (k) {
            printf("| k: %d\n", *k);
        }
    }
    printf("\n");
}

int main() 
{
    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_set(&set, num);

    /* del 1 3 5 */
    for (int i = 0; i < num; i++) {
        if (i % 2) {
            hm_set_del(&set, &i);
        }
    }
    print_set(&set, num);
    
    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0
| k: 1
| k: 2
| k: 3
| k: 4
| k: 5
| k: 6

| k: 0
| k: 2
| k: 4
| k: 6

```
</details>

</details>
<br><br><br>




<a id = "shrink"></a>

> **Shrink**
```c
/**
 * Shrink the length of set if possible
 * 
 * @return Return **hm_set_ret_suc** when shrink success
 * @return Return **hm_set_ret_none** when the set can't be shrunk
 * @return Return **hm_set_ret_error** when shrink failure
 */
hm_set_ret hm_set_shrink(hm_set* set);
```
<details>
<summary>try: shrink</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

void print_load_factor(hm_set* set) {
    printf("| size: %-5zu len: %5zu, load factor: %lf\n", hm_set_size(set), hm_set_len(set), hm_set_get_load_factor(set));
}

int main() 
{
    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    int num = 7;
    for (int i = 0; i < num * 1000; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_load_factor(&set);
    
    /* del some */
    for (int i = 0; i < num * 1000 - num * 10; i++) {
        hm_set_del(&set, &i);
    }
    print_load_factor(&set);
    
    printf("\n");
    while (hm_set_shrink(&set) == hm_set_ret_suc) {
        print_load_factor(&set);
    }

    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| size: 7000  len: 10949, load factor: 0.639328
| size: 70    len: 10949, load factor: 0.006393

| size: 70    len:  5477, load factor: 0.012781
| size: 70    len:  2741, load factor: 0.025538
| size: 70    len:  1373, load factor: 0.050983
| size: 70    len:   691, load factor: 0.101302
| size: 70    len:   347, load factor: 0.201729
| size: 70    len:   173, load factor: 0.404624
```
</details>

</details>
<br><br><br>


<a id = "shrink"></a>

> **Shrink**
```c
/**
 * Rahash the set
 * 
 * @note This function can clear the del tag and perf the search efficiency
 * 
 * @return Return **hm_set_ret_suc** when rehash success
 * @return Return **hm_set_ret_error** when rehash failure
 */
hm_set_ret hm_set_rehash(hm_set* set);
```

<br><br><br>




<a id = "iter"></a>

> **Iterator**
```c
/**
 * Initialize the iterator of set
 */
void hm_set_iter_init(hm_set_iter* iter, hm_set* set);

/**
 * Check if the iterator's current pointer is valid
 * 
 * @return Return **true** when iterator's current pointer is valid
 */
bool hm_set_iter_has_cur(hm_set_iter* iter);

/**
 * Get the current value of iterator
 * 
 * @note Use **hm_set_iter_has_cur()** to check before calling **hm_set_iter_cur()**
 * 
 * @return Return **(hm_set_entry){NULL}** when iterator current pointer is invalid
 */
hm_set_entry hm_set_iter_cur(hm_set_iter* iter);

/**
 * Move the iterator's pointer to next
 */
void hm_set_iter_move_next(hm_set_iter* iter);
```

>  [!Tip]
>  - When initialize iterator, the iterator's pointer will located in **one**, move next will go to **two**  
>  - The iterator's pointer will located in last entry in every area when call `cur()` and `has_cur()` 
>  - `cur()` will return **(hm_set_entry){NULL}** and `has_cur()` will return **false** when pointer is located in `invalid`  

  
```
|<-          one            ->|<-  two  ->|<- three ->|<-   invalid   ->|
________________________________________________________________________
|  ?  |  ?  |  ?  |  ?  |  7  |  ?  |  2  |  ?  |  1  |  ?  |  ?  |  ?  |  
‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾
```


<details>
<summary>try: iter</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

void print_set(hm_set* set, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_set_entry e = hm_set_get(set, &i);
        int* k = e.key;
        if (k) {
            printf("| k: %d\n", *k);
        }
    }
    printf("\n");
}

int main() 
{
    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    int num = 7;
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_set(&set, num);

    hm_set_iter iter;
    hm_set_iter_init(&iter, &set);
    while (hm_set_iter_has_cur(&iter)) {
        hm_set_entry e = hm_set_iter_cur(&iter);
        int* k = e.key;
        printf("| k: %d\n", *k);
        hm_set_iter_move_next(&iter);
    }
    printf("\n");

    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0
| k: 1
| k: 2
| k: 3
| k: 4
| k: 5
| k: 6

| k: 0
| k: 6
| k: 3
| k: 2
| k: 5
| k: 1
| k: 4

```

</details>


</details>
<br><br><br>




<a id = "clear"></a>

> **Clear**
```c
/**
 * Free the keys in set but keeps the buckets and buckets_status array existed
 */
void hm_set_clear(hm_set* set);
```
<details>
<summary>try: clear</summary>
<br><br><br>



```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

void print_set(hm_set* set) {
    hm_set_iter iter;
    hm_set_iter_init(&iter, set);
    while (hm_set_iter_has_cur(&iter)) {
        hm_set_entry e = hm_set_iter_cur(&iter);
        int* k = e.key;
        printf("| k: %d\n", *k);

        hm_set_iter_move_next(&iter);
    }
    printf("\n");
}

void print_load_factor(hm_set* set) {
    printf("| size: %-5zu len: %5zu, load factor: %lf\n", hm_set_size(set), hm_set_len(set), hm_set_get_load_factor(set));
}

int main() 
{
    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    int num = 7;
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    print_set(&set);
    print_load_factor(&set);
    
    /* clear */
    hm_set_clear(&set);
    
    print_set(&set);
    print_load_factor(&set);

    hm_set_free(&set);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0
| k: 6
| k: 3
| k: 2
| k: 5
| k: 1
| k: 4

| size: 7     len:    17, load factor: 0.411765

| size: 0     len:    17, load factor: 0.000000
```
</details>

</details>
<br><br><br>



<a id = "free"></a>

> **Free**
```c
/**
 * Free all contents of the set
 * 
 * @warning The set can't be used after call this function because the lifetime of set is over
 */
void hm_set_free(hm_set* set);
```

<details>
<summary>try: free</summary>

```c
#include <hm_set.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int cmp(const void* p1, const void* p2) {
    int a = *(int*)p1;
    int b = *(int*)p2;
    return (a > b) - (a < b);
}

size_t hash(const void* key) {
    unsigned int k = *(int*)key;
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = ((k >> 16) ^ k) * 0x45d9f3b; 
    k = (k >> 16) ^ k;
    return (size_t)k;
}

int main() 
{
    hm_set set;
    hm_set_init(&set, hash, cmp, free);

    int num = 7;
    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        hm_set_insert(&set, k);
    }
    
    /* set must be freed after use */
    hm_set_free(&set);
    return 0;
}
```


</details>
<br><br><br>



<a id = "otherthings"></a>

## Other Things

>  [!Tip]
>  - **Do not modify the set(del, insert, clear, or free) while iterating over it**
>  

>  [!Tip]
>  - You can't use the set after `free` because the lifetime of set is over , you should init it when you want to use it again
>  





<a id = "othercontainer"></a>

## Other Containers

1. [hm_list](hm_list.md)

2. [hm_map](hm_map.md)

3. [hm_pool](hm_pool.md)

4. [hm_stack](hm_stack.md)

5. [hm_queue](hm_queue.md)

6. [hm_heap](hm_heap.md)

7. hm_set

8. [hm_arr](hm_arr.md)

9. [hm_str](hm_str.md)


<br><br><br>
<div align = "right">
    <a href="#head">↑ Top</a>
</div>