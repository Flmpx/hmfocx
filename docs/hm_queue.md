<a id = "head"></a>

# The detailed information about `hm_queue`




## Navigation
- [Introduction](#intro)
- [Functions](#func)
    - [Small Functions](#smallfunc)
    - [Initialize](#init)
    - [Enqueue](#enq)
    - [Dequeue](#deq)
    - [Peek](#peek)
    - [Judge](#judge)
    - [Shrink](#shrink)
    - [Clear](#clear)
    - [Free](#free)
- [Other Things](#otherthings)
- [Other Containers](#othercontainer)



<a id = "intro"></a>

## Introduction
- You can pass a pointer to any value into this queue
- It provides basic queue operations
- It supports **dynamic-grow** and **fixed-size** modes


<a id = "func"></a>

## Functions


>  [!Note]  
>  - Most of the functions will **abort**(in debug build) when `hm_queue*` is `NULL`, so, you have to make sure the pointer is valid
>  - **Exception:** Pass `NULL` in `hm_queue_free()` is allowed
>  - Whether other pointer parameters can be `NULL` depends on the function comments below

<br><br><br>



<a id = "smallfunc"></a>

> **Small Functions**
```c
size_t hm_queue_size(const hm_queue* queue);
size_t hm_queue_capacity(const hm_queue* queue);
```
<br><br><br>


<a id = "init"></a>

> **Initialize**
```c
/**
 * Initialize the queue(fixed-size queue)
 * 
 * @note Use the parameter **capacity** to set the capacity for this queue
 * @note If you do **NOT** want the queue to free its values, set the **free_val** function pointer to **NULL**
 * 
 * @return Return **hm_queue_ret_error** when initialize failure
 * @return Return **hm_queue_ret_suc** when initialize success
 */
hm_queue_ret hm_queue_init(hm_queue* queue, size_t capacity, hm_free free_val);

/**
 * Initialize the queue(dynamic-grow queue)
 * 
 * @note Use the parameter **start_capacity** to set the start capacity for this queue
 * @note If you do **NOT** want the queue to free its values, set the **free_val** function pointer to **NULL**
 * 
 * @return Return **hm_queue_ret_error** when initialize failure
 * @return Return **hm_queue_ret_suc** when initialize success
 */
hm_queue_ret hm_queue_init_dynamic_grow(hm_queue* queue, size_t start_capacity, hm_free free_val);
```
<details>
<summary>try: init</summary>

```c
#include <hm_queue.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int capacity = 50;
    hm_queue queue;
    /* fixed-size */
    hm_queue_init(&queue, capacity, free);
    hm_queue_free(&queue);
    
    /* dynamic-grow */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    hm_queue_free(&queue);

    return 0;
}
```


</details>
<br><br><br>



<a id = "enq"></a>

> **Enqueue**
```c
/**
 * Enqueue a value to the queue
 * 
 * @return Return **hm_queue_ret_full** when queue is full
 * @return Return **hm_queue_ret_suc** when enqueue succee
 * @return Return **hm_queue_ret_error** when queue is **dynamic-grow** and expand failure
 */
hm_queue_ret hm_queue_enq(hm_queue* queue, void* val);
```


<a id = "deq"></a>

> **Dequeue**
```c
/**
 * Dequeue a value from the queue
 * 
 * @return Return **NULL** when the queue is empty
 */
void* hm_queue_deq(hm_queue* queue);
```

<a id = "peek"></a>

> **Peek**
```c
/**
 * Peek a value from the queue
 * 
 * @return Return **NULL** when the queue is empty 
 */
void* hm_queue_peek(hm_queue* queue);
```


<details>
<summary>try: enqueue & peek & dequeue</summary>

```c
#include <hm_queue.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int capacity = 20;
    hm_queue queue;
    /* fixed-size */
    hm_queue_init(&queue, capacity, free);
    
    /* enqueue */
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }
    
    /* peek */
    int* val = hm_queue_peek(&queue);
    printf("%d\n", *val);

    /* dequeue */
    for (int i = 0; i < capacity; i++) {
        int* v = hm_queue_deq(&queue);
        printf("%d ", *v);
        free(v);
    }

    hm_queue_free(&queue);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
0
0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 
```
</details>

</details>
<br><br><br>




<a id = "judge"></a>

> **Judge**
```c
/**
 * Check if the queue is full
 */
bool hm_queue_is_full(const hm_queue* queue);

/**
 * Check if the queue is empty
 */
bool hm_queue_is_empty(const hm_queue* queue);
```
<details>
<summary>try: judge</summary>

```c
#include <hm_queue.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int capacity = 20;
    hm_queue queue;
    /* fixed-size */
    hm_queue_init(&queue, capacity, free);
    
    if (hm_queue_is_empty(&queue)) {
        printf("queue is empty\n");
    }

    /* enqueue */
    int i = 0;
    while (!hm_queue_is_full(&queue)) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
        i++;
    }

    if (hm_queue_is_full(&queue)) {
        printf("queue is full\n");
    }

    hm_queue_free(&queue);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
queue is empty
queue is full
```
</details>

</details>
<br><br><br>


<a id = "shrink"></a>

> **Shrink**
```c
/**
 * Shrink the capacity of queue if possible
 * 
 * @note Only dynamic-grow queue have a chance to shrink
 * 
 * @return Return **hm_queue_ret_suc** when shrink success
 * @return Return **hm_queue_ret_none** when the queue can't be shrunk
 * @return Return **hm_queue_ret_error** when shrink failure
 */
hm_queue_ret hm_queue_shrink(hm_queue* queue);

/**
 * Shrink the capacity fit to size of queue if possible
 * 
 * @note Only dynamic-grow queue have a chance to shrink
 * 
 * @return Return **hm_queue_ret_suc** when shrink success
 * @return Return **hm_queue_ret_none** when the queue is fixed-size
 * @return Return **hm_queue_ret_error** when shrink failure
 */
hm_queue_ret hm_queue_shrink_to_fit(hm_queue* queue);
```

<details>
<summary>try: shrink</summary>

```c
#include <hm_queue.h>

#include <stdlib.h>
#include <stdio.h>

void print_queue_status(hm_queue* queue) {
    printf("size: %zu, capacity: %zu\n", hm_queue_size(queue), hm_queue_capacity(queue));
}

int main()
{
    hm_queue queue;
    int capacity = 520;
    /* only dynamic-grow queue can do */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    print_queue_status(&queue);

    while (hm_queue_shrink(&queue) == hm_queue_ret_suc) {
        print_queue_status(&queue);
    }

    hm_queue_free(&queue);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
size: 0, capacity: 520
size: 0, capacity: 260
size: 0, capacity: 130
size: 0, capacity: 65
size: 0, capacity: 32
size: 0, capacity: 16
size: 0, capacity: 8
size: 0, capacity: 4
size: 0, capacity: 2
size: 0, capacity: 1
```
</details>

</details>


<details>
<summary>try: shrink to fit</summary>

```c
#include <hm_queue.h>

#include <stdlib.h>
#include <stdio.h>

void print_queue_status(hm_queue* queue) {
    printf("size: %zu, capacity: %zu\n", hm_queue_size(queue), hm_queue_capacity(queue));
}

int main()
{
    hm_queue queue;
    int capacity = 520;
    /* only dynamic-grow queue can do */
    hm_queue_init_dynamic_grow(&queue, capacity, free);
    print_queue_status(&queue);

    hm_queue_shrink_to_fit(&queue);
    print_queue_status(&queue);

    hm_queue_free(&queue);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
size: 0, capacity: 520
size: 0, capacity: 0
```
</details>

</details>

<br><br><br>


<a id = "clear"></a>

> **Clear**
```c
/**
 * Clear the queue 
 * 
 * @note Only free the values(if possible),  but keep the vals array existed
 */
void hm_queue_clear(hm_queue* queue);
```
<details>
<summary>try: clear</summary>

```c
#include <hm_queue.h>

#include <stdio.h>
#include <stdlib.h>

void print_queue_status(hm_queue* queue) {
    /* print size and capacity of queue */
    printf("size: %-3d, capacity: %-3d\n", hm_queue_size(queue), hm_queue_capacity(queue));
}

int main()
{
    int capacity = 20;
    hm_queue queue;
    /* fixed-size */
    hm_queue_init(&queue, capacity, free);
    
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }
    print_queue_status(&queue);
    
    /* clear */
    hm_queue_clear(&queue);
    
    print_queue_status(&queue);

    hm_queue_free(&queue);
    return 0;
}
```

<details>
<summary>run result</summary>

```txt
size: 20 , capacity: 20 
size: 0  , capacity: 20 
```
</details>

</details>
<br><br><br>

<a id = "free"></a>

> **Free**
```c
/**
 * Free all contents of the queue
 * 
 * @warning The queue can't be used after call this function because the lifetime of queue is over
 */
void hm_queue_free(hm_queue* queue);
```


<details>
<summary>try: free</summary>

```c
#include <hm_queue.h>

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int capacity = 20;
    hm_queue queue;
    /* fixed-size */
    hm_queue_init(&queue, capacity, free);
    
    for (int i = 0; i < capacity; i++) {
        int* v = (int*)malloc(sizeof(int));
        *v = i;
        hm_queue_enq(&queue, v);
    }

    /* queue must be freed after use */
    hm_queue_free(&queue);
    return 0;
}
```

</details>
<br><br><br>




<a id = "otherthings"></a>

## Other Things

>  [!Tip]
>  - You can't use the queue after `free` because the lifetime of queue is over , you should init it when you want to use it again
>  



<a id = "othercontainer"></a>

## Other Containers

1. [hm_list](hm_list.md)

2. [hm_map](hm_map.md)

3. [hm_pool](hm_pool.md)

4. [hm_stack](hm_stack.md)

5. hm_queue

6. [hm_heap](hm_heap.md)

7. [hm_set](hm_set.md)

8. [hm_arr](hm_arr.md)

9. [hm_str](hm_str.md)



<br><br><br>
<div align = "right">
    <a href="#head">↑ Top</a>
</div>