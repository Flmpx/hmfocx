<a id = "head"></a>

# The detailed information about `hm_map`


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
- You can pass a pointer to any value and key into this map
- It provides basic map operations


<a id = "func"></a>

## Functions


>  [!Note]  
>  - Most of the functions will **abort**(in debug build) when `hm_map* & hm_map_iter*` is `NULL`, so, you have to make sure the pointer is valid
>  - **Exception:** Pass `NULL` in `hm_map_free()` is allowed
>  - Whether other pointer parameters can be `NULL` depends on the function comments below

<br><br><br>



<a id = "smallfunc"></a>

> **Small Functions**
```c
size_t hm_map_size(const hm_map* map);
size_t hm_map_len(const hm_map* map);

/**
 * Get the load factor of the map 
 * 
 * @return Return a **negative number** when the length of the map is **0**
 */
double hm_map_get_load_factor(const hm_map* map);
```
<br><br><br>


<a id = "init"></a>

> **Initialize**
```c
/**
 * Initialize map
 * 
 * @note This function requires not only **free** function for key and value, but also **hash** and **cmp** functions for keys
 * @note Like **list**, the **free_key** and **free_val** parameters are optional (can be NULL), but **hash_key** and **cmp_key** must not be NULL
 */
void hm_map_init(hm_map* map, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key, hm_free free_val);

/**
 * Reserve capacity and initialize map
 * 
 * @note This function requires not only **free** function for key and value, but also **hash** and **cmp** functions for keys
 * @note Like **list**, the **free_key** and **free_val** parameters are optional (can be NULL), but **hash_key** and **cmp_key** must not be NULL
 * @note Use the parameter **len** to set the start length of this map, the **min_len** is 17, **len** will be **min_len** if **len** < **min_len**
 * 
 * @return Return **hm_map_ret_error** when initialize failure
 * @return Return **hm_map_ret_suc** when initialize success
 */
hm_map_ret hm_map_init_reserve(hm_map* map, hm_hash hash_key, hm_cmp cmp_key, hm_free free_key, hm_free free_val, size_t len);
```
<details>
<summary>try: init</summary>

```c
#include <hm_map.h>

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

void print_map_status(hm_map* map) {
    printf("size: %zu, length: %zu\n", hm_map_size(map), hm_map_len(map));
}

int main() 
{
    hm_map map;
    /* init */
    hm_map_init(&map, hash, cmp, free, free);
    print_map_status(&map);
    hm_map_free(&map);
    
    /* init with reserve */
    size_t start_len = 520;
    hm_map_init_reserve(&map, hash, cmp, free, free, start_len);
    print_map_status(&map);
    hm_map_free(&map);

    return 0;
}
```

<details>
<summary>run result</summary>

```txt
size: 0, length: 0
size: 0, length: 520
```
</details>


</details>
<br><br><br>



<a id = "insert"></a>

> **Insert**
```c
/**
 * Insert a key-value pair into the map
 * 
 * @note If the key already exists, the old entry (include key and val) remains in the map. Therefore, you should handle this special situation
 * @note Use **hm_map_get()** or **hm_map_get_entry()** to change val if you want to change the val or it's pointer
 * 
 * @return Return **hm_map_ret_suc** when insert success
 * @return Return **hm_map_ret_error** when insert failure 
 * @return Return **hm_map_ret_existed** when the key has existed in map
 */
hm_map_ret hm_map_insert(hm_map* map, void* key, void* val);
```



<a id = "get"></a>

> **Get**
```c
/**
 * Get a entry in the map
 * 
 * @note Entry contains pointers to key and val
 * @note Use this function can change val
 * 
 * @return Return **(hm_map_entry){NULL, NULL}** when key is not existed in map
 * 
 * @warning Change key is prohibited
 */
hm_map_entry hm_map_get(hm_map* map, const void* key);

/**
 * Get a pointer to the entry in the map
 * 
 * @note Entry contains pointers to key and val
 * @note Use this function can change entry(the pointer to val)
 * @note The ownership of old val's memory will loss when you change the pointer to val
 * 
 * @return Return **NULL** when key is not existed in map
 * 
 * @warning Change the pointer of key or itself is prohibited
 */
hm_map_entry* hm_map_get_entry(hm_map* map, const void* key);
```


<details>
<summary>try: insert & get</summary>

```c
#include <hm_map.h>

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

char val[][101] = {"xl", "oi", "i", "hate", "love", "so", "family"};

int num = sizeof(val) / sizeof(val[0]);

void print_map(hm_map* map, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(map, &i);
        int* k = e.key;
        char* v = e.val;
        if (k && v) {
            printf("| k: %d, v: %s\n", *k, v);
        }
    }
    printf("\n");
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i];
        hm_map_insert(&map, k, v);
    }
    print_map(&map, num);

    /* insert same key; */
    char* v = "so, why?";
    int* k = (int*)malloc(sizeof(int));
    *k = 5;
    if (hm_map_insert(&map, k, v) == hm_map_ret_existed) {
        /* handle this special situation -- free key */
        free(k);
    }
    print_map(&map, num);

    /* use get to change the val */
    k = (int*)malloc(sizeof(int));
    *k = 3;
    hm_map_entry e = hm_map_get(&map, k);
    ((char*)e.val)[3] = '\0';

    print_map(&map, num);
    
    free(k);
    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hat
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

```
</details>

</details>


<details>
<summary>try: insert & get entry</summary>

```c
#include <hm_map.h>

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

void print_map(hm_map* map, int num) {
    /* get_entry and print */
    for (int i = 0; i < num; i++) {
        hm_map_entry* e = hm_map_get_entry(map, &i);
        if (e) {
            int* k = e->key;
            char* v = e->val;
            printf("| k: %d, v: %s\n", *k, v);
        }
    }
    printf("\n");
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i];
        hm_map_insert(&map, k, v);
    }
    print_map(&map, num);

    /* insert same key; */
    char* v = "so, why?";
    int* k = (int*)malloc(sizeof(int));
    *k = 5;
    if (hm_map_insert(&map, k, v) == hm_map_ret_existed) {
        /* handle this special situation -- free key */
        free(k);
    }
    print_map(&map, num);

    /* use get_entry to change the pointer of val  */
    k = (int*)malloc(sizeof(int));
    *k = 5;
    hm_map_entry* e = hm_map_get_entry(&map, k);
    e->val = v;

    print_map(&map, num);
    
    free(k);
    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so, why?
| k: 6, v: family

```
</details>

</details>
<br><br><br>




<a id = "pop"></a>

> **Pop**

```c
/**
 * Pops the entry associated with the given key
 * 
 * @note The entry will be removed but not free its memory(Memory Ownership Transfer)
 * @note Entry contains pointers to key and val
 * 
 * @return Return **(hm_map_entry){NULL, NULL}** when key is not existed in map
 */
hm_map_entry hm_map_pop(hm_map* map, const void* key);
```

<details>
<summary>try: pop</summary>

```c
#include <hm_map.h>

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

void print_map(hm_map* map, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(map, &i);
        int* k = e.key;
        char* v = e.val;
        if (k && v) {
            printf("| k: %d, v: %s\n", *k, v);
        }
    }
    printf("\n");
}


int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i];
        hm_map_insert(&map, k, v);
    }
    print_map(&map, num);

    /* pop | key: 2 */
    int key = 2;
    hm_map_entry e = hm_map_pop(&map, &key);
    print_map(&map, num);
    
    /* print poped entry */
    int* k = e.key;
    char* v = e.val;
    if (k && v) {
        printf("pop entry:\n| k: %d, v: %s\n", *k, v);
    }

    free(k); // memory ownership swap is happend, so, you should free it

    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 1, v: oi
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

pop entry:
| k: 2, v: i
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
 * @return Return **hm_map_ret_suc** when delete success
 * @return Return **hm_map_ret_none** when key is not existed in map
 */
hm_map_ret hm_map_del(hm_map* map, const void* key);
```
<details>
<summary>try: del</summary>

```c
#include <hm_map.h>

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

void print_map(hm_map* map, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(map, &i);
        int* k = e.key;
        char* v = e.val;
        if (k && v) {
            printf("| k: %d, v: %s\n", *k, v);
        }
    }
    printf("\n");
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i];
        hm_map_insert(&map, k, v);
    }
    print_map(&map, num);

    /* del 1 3 5 */
    for (int i = 0; i < num; i++) {
        if (i % 2) {
            hm_map_del(&map, &i);
        }
    }
    print_map(&map, num);
    
    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 2, v: i
| k: 4, v: love
| k: 6, v: family

```
</details>

</details>
<br><br><br>




<a id = "shrink"></a>

> **Shrink**
```c
/**
 * Shrink the length of map if possible
 * 
 * @return Return **hm_map_ret_suc** when shrink success
 * @return Return **hm_map_ret_none** when the map can't be shrunk
 * @return Return **hm_map_ret_error** when shrink failure
 */
hm_map_ret hm_map_shrink(hm_map* map);
```
<details>
<summary>try: shrink</summary>

```c
#include <hm_map.h>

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

void print_load_factor(hm_map* map) {
    printf("| size: %-5zu len: %5zu, load factor: %lf\n", hm_map_size(map), hm_map_len(map), hm_map_get_load_factor(map));
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num * 1000; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i % num];
        hm_map_insert(&map, k, v);
    }
    print_load_factor(&map);
    
    /* del some */
    for (int i = 0; i < num * 1000 - num * 10; i++) {
        hm_map_del(&map, &i);
    }
    print_load_factor(&map);
    
    printf("\n");
    while (hm_map_shrink(&map) == hm_map_ret_suc) {
        print_load_factor(&map);
    }

    hm_map_free(&map);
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



<a id = "rehash"></a>

> **ReHash**
```c
/**
 * Rahash the map
 * 
 * @note This function can clear the del tag and perf the search efficiency
 * 
 * @return Return **hm_map_ret_suc** when rehash success
 * @return Return **hm_map_ret_error** when rehash failure
 */
hm_map_ret hm_map_rehash(hm_map* map);
```

<br><br><br>




<a id = "iter"></a>

> **Iterator**
```c
/**
 * Initialize the iterator of map
 */
void hm_map_iter_init(hm_map_iter* iter, hm_map* map);

/**
 * Check if the iterator's current pointer is valid
 * 
 * @return Return **true** when iterator's current pointer is valid
 */
bool hm_map_iter_has_cur(hm_map_iter* iter);

/**
 * Get the current value of iterator
 * 
 * @note Use **hm_map_iter_has_cur()** to check before calling **hm_map_iter_cur()**
 * 
 * @return Return **(hm_map_entry){NULL, NULL}** when iterator current pointer is invalid
 */
hm_map_entry hm_map_iter_cur(hm_map_iter* iter);

/**
 * Move the iterator's pointer to next
 */
void hm_map_iter_move_next(hm_map_iter* iter);
```

>  [!Note]  
>  **See next graph**  
>  - When initialize iterator, the iterator's pointer will located in **one**, move next will go to **two**
>  - The iterator's pointer will located in last entry in every area when call `cur()` and `has_cur()`
>  - `cur()` will return **(hm_map_entry){NULL, NULL}** and `has_cur()` will return **false** when pointer is located in `invalid` 
 
  
```
|<-          one            ->|<-  two  ->|<- three ->|<-   invalid   ->|
________________________________________________________________________
|  ?  |  ?  |  ?  |  ?  |  2  |  ?  |  3  |  ?  |  9  |  ?  |  ?  |  ?  |  
‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾
```

<details>
<summary>try: iter</summary>

```c
#include <hm_map.h>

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

void print_map(hm_map* map, int num) {
    /* get and print */
    for (int i = 0; i < num; i++) {
        hm_map_entry e = hm_map_get(map, &i);
        int* k = e.key;
        char* v = e.val;
        if (k && v) {
            printf("| k: %d, v: %s\n", *k, v);
        }
    }
    printf("\n");
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i % num];
        hm_map_insert(&map, k, v);
    }
    print_map(&map, num);

    hm_map_iter iter;
    hm_map_iter_init(&iter, &map);
    while (hm_map_iter_has_cur(&iter)) {
        hm_map_entry e = hm_map_iter_cur(&iter);
        int* k = e.key;
        char* v = e.val;
        printf("| k: %d, v: %s\n", *k, v);
        hm_map_iter_move_next(&iter);
    }
    printf("\n");

    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 1, v: oi
| k: 2, v: i
| k: 3, v: hate
| k: 4, v: love
| k: 5, v: so
| k: 6, v: family

| k: 0, v: xl
| k: 6, v: family
| k: 3, v: hate
| k: 2, v: i
| k: 5, v: so
| k: 1, v: oi
| k: 4, v: love

```

</details>


</details>
<br><br><br>




<a id = "clear"></a>

> **Clear**
```c
/**
 * Free the keys and values in map but keeps the buckets and buckets_status array existed
 */
void hm_map_clear(hm_map* map);
```
<details>
<summary>try: clear</summary>
<br><br><br>



```c
#include <hm_map.h>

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

void print_map(hm_map* map) {
    hm_map_iter iter;
    hm_map_iter_init(&iter, map);
    while (hm_map_iter_has_cur(&iter)) {
        hm_map_entry e = hm_map_iter_cur(&iter);
        int* k = e.key;
        char* v = e.val;
        printf("| k: %d, v: %s\n", *k, v);
        
        hm_map_iter_move_next(&iter);
    }
    printf("\n");
}

void print_load_factor(hm_map* map) {
    printf("| size: %-5zu len: %5zu, load factor: %lf\n", hm_map_size(map), hm_map_len(map), hm_map_get_load_factor(map));
}

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i % num];
        hm_map_insert(&map, k, v);
    }
    print_map(&map);
    print_load_factor(&map);
    
    /* clear */
    hm_map_clear(&map);
    
    print_map(&map);
    print_load_factor(&map);

    hm_map_free(&map);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
| k: 0, v: xl
| k: 6, v: family
| k: 3, v: hate
| k: 2, v: i
| k: 5, v: so
| k: 1, v: oi
| k: 4, v: love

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
 * Free all contents of the map
 * 
 * @warning The map can't be used after call this function because the lifetime of map is over
 */
void hm_map_free(hm_map* map);
```

<details>
<summary>try: free</summary>

```c
#include <hm_map.h>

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

int main() 
{
    hm_map map;
    hm_map_init(&map, hash, cmp, free, NULL);

    for (int i = 0; i < num; i++) {
        int* k = (int*)malloc(sizeof(int));
        *k = i;
        char* v = val[i % num];
        hm_map_insert(&map, k, v);
    }
    
    /* map must be freed after use */
    hm_map_free(&map);
    return 0;
}
```


</details>
<br><br><br>



<a id = "otherthings"></a>

## Other Things

>  [!Tip]
>  - **Do not modify the map(del, insert, clear, or free) while iterating over it**
>  

>  [!Tip]
>  - You can't use the map after `free` because the lifetime of map is over , you should init it when you want to use it again
>  




<a id = "othercontainer"></a>

## Other Containers

1. [hm_list](hm_list.md)

2. hm_map

3. [hm_pool](hm_pool.md)

4. [hm_stack](hm_stack.md)

5. [hm_queue](hm_queue.md)

6. [hm_heap](hm_heap.md)

7. [hm_set](hm_set.md)

8. [hm_arr](hm_arr.md)

9. [hm_str](hm_str.md)



<br><br><br>
<div align = "right">
    <a href="#head">↑ Top</a>
</div>