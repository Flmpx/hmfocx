<a id = "head"></a>

# The detailed information about `hm_pool`



## Navigation
- [Introduction](#intro)
- [Functions](#func)
    - [Small Functions](#smallfunc)
    - [Initialize](#init)
    - [Allocate](#allocate)
    - [Free Block](#freeblock)
    - [Free Pool](#freepool)
- [Other Things](#otherthings)
- [Other Containers](#othercontainer)


<a id = "intro"></a>

## Introduction
- You can get fixed-size memory block from this memory pool
- It provides basic fixed-size block memory pool operations


<a id = "func"></a>

## Functions


>  [!Note]  
>  - Most of the functions will **abort**(in debug build) when `hm_pool*` is `NULL`, so, you have to make sure the pointer is valid
>  - **Exception:** Pass `NULL` in `hm_pool_free()` is allowed
>  - Whether other pointer parameters can be `NULL` depends on the function comments below

<br><br><br>



<a id = "smallfunc"></a>

> **Small Functions**
```c
/**
 * Get the number of pages in the given memory pool
 */
size_t hm_pool_get_pages(const hm_pool* pool);

/**
 * Get the theoretical number of bytes per page in the memory pool
 */
size_t hm_pool_get_bytes_per_page(const hm_pool* pool);
```
<br><br><br>



<a id = "init"></a>

> **Initialize**
```c
/**
 * Initialize the memory pool 
 * 
 * @note **hm_pool_block_allocate()** will return **NULL** when **blocks_per_page** == **0** || **block_size** == **0**
 */
void hm_pool_init(hm_pool* pool, size_t block_size, size_t blocks_per_page);
```
<details>
<summary>try: init</summary>

```c
#include <hm_pool.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    hm_pool pool;
    int blocks_per_page = 24;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    hm_pool_free(&pool);
    return 0;
}
```


</details>
<br><br><br>



<a id = "allocate"></a>

> **Allocate**
```c
/**
 * Get pointer of to block
 * 
 * @return Return **NULL** when allocate failure
 * @return Return **NULL** when **blocks_per_page** or **block_size** of **pool** is **0**
 */
void* hm_pool_block_allocate(hm_pool* pool);
```
<details>
<summary>try: allocate</summary>

```c
#include <hm_pool.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    hm_pool pool;
    int blocks_per_page = 24;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    int num = 100;
    int* vals[num];
    for (int i = 0; i < num; i++) {
        int* v = (int*)hm_pool_block_allocate(&pool);
        *v = i;
        vals[i] = v;
    }
    /* print */
    for (int i = 0; i < num; i++) {
        printf("%d ", *vals[i]);
    }

    hm_pool_free(&pool);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83 84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99  
```
</details>

</details>
<br><br><br>



<a id = "freeblock"></a>

> **Free Block**
```c
/**
 * Free a block
 * 
 * @note Pass **NULL**(block pointer) is allowed
 * 
 * @warning The pointer of block must match the memory pool
 * @warning The block can't be used after call this function because the lifetime of block is over
 */
void hm_pool_block_free(hm_pool* pool, void* block);
```
<details>
<summary>try: free block</summary>

```c
#include <hm_pool.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    hm_pool pool;
    int blocks_per_page = 24;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    int num = 100;
    int* vals[num];
    for (int i = 0; i < num; i++) {
        int* v = (int*)hm_pool_block_allocate(&pool);
        *v = i;
        vals[i] = v;
    }
    /* free block */
    for (int i = 0; i < num; i++) {
        hm_pool_block_free(&pool, vals[i]);
        vals[i] = NULL;
    }
    
    hm_pool_free(&pool);
    return 0;
}
```
</details>
<br><br><br>

<a id = "freepool"></a>

> **Free Pool**
```c
/**
 * Free all content of the memory pool
 * 
 * @warning Do not use blocks from a freed memory pool
 * @warning The pool can't be used after call this function because the lifetime of pool is over
 */
void hm_pool_free(hm_pool* pool);
```

<details>
<summary>try: free pool</summary>

```c
#include <hm_pool.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    hm_pool pool;
    int blocks_per_page = 24;
    hm_pool_init(&pool, sizeof(int), blocks_per_page);
    
    int num = 100;
    int* vals[num];
    /* allocate */
    for (int i = 0; i < num; i++) {
        int* v = (int*)hm_pool_block_allocate(&pool);
        *v = i;
        vals[i] = v;
    }
    
    /* pool must be freed after use */
    hm_pool_free(&pool);
    return 0;
}
```


</details>
<br><br><br>



<a id = "otherthings"></a>

## Other Things

>  [!Tip]
>  - You can't use the pool after `free` because the lifetime of str is over , you should init it when you want to use it again
>  




<a id = "othercontainer"></a>

## Other Containers

1. [hm_list](hm_list.md)

2. [hm_map](hm_map.md)

3. hm_pool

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