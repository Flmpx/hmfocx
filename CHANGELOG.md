# Changelog

- All the change of this library will write in this file. 

## [Unreleased]

## [0.17.0] - 2026-12-15

### Added
- Add a new function of `hm_str` to append itself, the detail see [Str Document](./docs/hm_str.md#append)
- Add cmp function for `hm_str`  
    - `hm_str_cmp()`
    - `hm_str_cmp_cstr()`

### Changed
- **Refactor:** Rename the function name of `hm_str_append()`(now is append `hm_str`) to `hm_str_append_cstr()`
- The return type of `hm_str_get()` from `const char*` to `char*`. In that case, you can change the character of `hm_str` 
- Add `const` for some parameter(pointer) of some func that can't change this parameter 
    - all small funciont of container
    - `judge` func of `hm_heap` `hm_queue` `hm_stack` `hm_arr`
    - `cmp` and `append` func's `sub_str` parameter of `hm_str`
    - `get`, `pop`, and `del` func's `key` parameter of `hm_map` and `hm_set`
    

## [0.16.0] - 2026-09-30

### Changed
- **Refactor!:** Change the method of iterating all entry in map and set(see [Map Document](docs/hm_map.md#iter) and [Set Document](docs/hm_set.md#iter))
- **Refacotr!:** Rename some function in arr and list
    - **List**
        - `hm_list_insert_index()` -> `hm_list_insert()`
        - `hm_list_del_index()` -> `hm_list_del()`
        - `hm_list_iter_init_index()` -> `hm_list_iter_init()`
    - **Arr**
        - `hm_arr_insert_index()` -> `hm_arr_insert()`
        - `hm_arr_del_index()` -> `hm_arr_del()`


### Removed
- The old iterator of list is removed now (from 0.6.0 Deprecated)

## [0.15.0] - 2026-09-29

### Added
- Add new function `hm_{container}_shrink_to_fit()` for some containers -- This can shrink the capacity fit to the size
    - `hm_arr` -- `hm_arr_shrink_to_fit()`
    - `hm_heap` -- `hm_heap_shrink_to_fit()`
    - `hm_queue` -- `hm_queue_shrink_to_fit()`
    - `hm_stack` -- `hm_stack_shrink_to_fit()`
    - `hm_str` -- `hm_str_shrink_to_fit()`
- Add new function `hm_arr_sort()` for arr -- it can sort element
- Add new function `hm_{container}_rehash()` for map and set -- This function can clear the del tag and perf the search efficiency 
    - `hm_map` -- `hm_map_rehash()`
    - `hm_set` -- `hm_set_rehash()`

## [0.14.0] - 2026-08-29

### Added
- Add the new function for `hm_str` -- `hm_str_append_ch()` to append the single character
- Append `\0` is allowed in function `hm_str_append_ch()`

### Changed
- **Refactor:** Change the name of list's node from `hm_listnode` to `hm_list_node`
    - You can use **find and replace** function to change it in the old version
- **Refactor:** Pass `NULL` in `hm_{container}_free()` is allowed
- **Refactor!!!:** Next change is about `hm_str`, detailed information see [hm_str](docs/hm_str.md)
    - Cancel the min_capacity when init or init_reserve
    - Add a parameter `sub_str_len` to set the length of the pass-in `sub_str` when call `hm_str_append()`
    - The lifetime of `hm_str` is over when you call `pop` or `free`

### Others
- Add `assert()` when some pointer is `NULL` 

## [0.13.0] - 2026-08-13

### Added
- Add new container for this library -- `hm_str`, it including some basic operations, such as `append`, `get`, other detailed information see [hm_str](docs/hm_str.md)

## [0.12.0] - 2026-08-04

### Added
- Add new container for this library -- `hm_arr`, it including some basic operations, such as `insert`, `get` and `del`, other detailed information see [hm_arr](docs/hm_arr.md)
- Add new function `pop` for `hm_list`, `hm_map` and `hm_set` -- `hm_list_pop()`, `hm_map_pop()` and `hm_set_pop()`
    - Use this function can pop val or entry from the list, map or set

### Changed
- **refactor:** Change the return content of function `hm_map_get()`, using the new function `hm_map_get_entry()` to replace it
    - Turn `hm_map_get()` into `hm_map_get_entry()` to handle this refactor in old version
- **refactor:** Change the return content of function `hm_set_get()` -- from `hm_set_entry*` to `hm_set_entry`
- **refactor:** Change the return content of iterator function in `hm_map` and `hm_set` -- `hm_map_iter_next()` and `hm_set_iter_next()`
    - `hm_map`: from `hm_map_entry*` to `hm_map_entry`
    - `hm_set`: from `hm_set_entry*` to `hm_set_entry`


## [0.11.0] - 2026-07-25

### Added
- Add init with reserve function for `hm_map` and `hm_set`
    - `hm_map_init_reserve` and `hm_set_init_reserve`
    - It can reserve a start capacity for map when initizlize map or set
- Add shrink function for `hm_stack`, `hm_queue` and `hm_heap`
    - `hm_stack_shrink`, `hm_queue_shrink` and `hm_heap_shrink`
    - It can decrease the capacity of stack(queue or heap) if possible

### Changed
- Change the real value of return code of ervery container
    - `hm_list`     >= `0x0000`
    - `hm_map`      >= `0x1000`
    - `hm_stack`    >= `0x3000`
    - `hm_queue`    >= `0x4000`
    - `hm_heap`     >= `0x5000`
    - `hm_set`      >= `0x6000`
- Change the fields' name in some container, such as `hash` --> `hash_key` in `hm_map`
- Document update to the new format


## [0.10.0] - 2026-07-22

### Added
- Add the new function for `hm_list` -- `hm_list_get_node`
    - It handle the problem -- You can't change the pointer of the `hm_listnode`

### Changed
- **refactor:** Change the behavior when insert the same key in `hm_map` & `hm_set` --- The insert function(`hm_map_insert` & `hm_set_insert`) still remain the old entry(map --> key & val, set --> key) in `hm_map` or `hm_set` 
    - You should handle this special sitution(insert same key)
- **refactor:** Use function instead of macro to achieve `small functions` of every container
    - The old code that using macro can use this new version `small functions` whitout any fix
- Change the return code values in `hm_heap`, `hm_queue` and `hm_set`

### Improved
- Improve the speed of `hm_map_clear` and `hm_set_clear` when `free_key` and `free_val` is `NULL`

## [0.9.0] - 2026-07-22

### Added
- Add new container for this library -- `hm_set`, it including some basic operations, such as `insert`, `get` and `del`, other detailed information see [hm_set](docs/hm_set.md)

### Changed
- **Breaking:** Change the entry and it's status variable of `hm_map` -- `hm_entry`  --> `hm_map_entry` & `hm_entry_status` --> `hm_map_entry_status`
    - The reason is that this entry variable of `hm_set` is `hm_set_entry` and `hm_set_entry_status` and make them easier to take apart, so change it 
- **Breaking:** Change the iterator's name of valibale anf functions in `hm_list`, `hm_map` and `hm_set` -- `hm_iter_{container}_*` --> `hm_{container}_iter_*`
    - The reason is that the name of most variable and functions of ervery container is start with `hm_{container}_*`, so change it


## [0.8.0] - 2026-07-16

### Added
- Add new container for this library -- `hm_heap`, it includes some basic operations, such as `insert` and `extract`, other detailed information see [hm_heap](docs/hm_heap.md)

### Fixed
- Fix bug in `hm_heap_build`, `hm_heap_build_dynamic_grow` and `hm_heap_rebuild`
    - Bug: It will enter a infinite loop when call these function

## [0.7.0] - 2026-07-09

### Added
- Add new container for this library -- `hm_queue`, it includes some basic operation, such as `dequeue` and `enqueue`, other detailed information see [hm_queue](docs/hm_queue.md)

### Fixed
- Fixed bug in `hm_queue_deq`
    - It should take the remainder using `queue->capacity`, not `queue->front`

## [0.6.0] - 2026-07-06

### Fixed
-  Add the check the overflow before expand the length of map

-  Fix the function `hm_stack_init_dynamic_grow` missing variable name
    - It will use the `free` function in `stdlib.h` in funciton `hm_stack_init_dynamic_grow`, not the `pass-in free` function

### Added 
- Add new container for this library -- `hm_stack`, it includes some basic operation, such as `push` and `pop`, other detailed information see [hm_stack](docs/hm_stack.md)
- Add the new function for map -- `hm_map_get_load_factor`
- Add the new iterator's function for list, These function is more flexible
    -  **Init:** `hm_iter_list_init_head` `hm_iter_list_init_tail`  `hm_iter_list_init_index`
    -  **Cur:** `hm_iter_list_has_cur` `hm_iter_list_cur`
    -  **Move:** `hm_iter_list_move_next` `hm_iter_list_move_prev`

### Deprecated
- The old list iterator's function will be removed
    -  `hm_iter_list_init()`
    -  `hm_iter_list_has_next()`
    -  `hm_iter_list_next`

## [0.5.0] - 2026-06-28

### Added
- Add the memory pool(fixed-size block) container, it includes some basic operation, such as `allocate` and `free` block, other detailed information see [hm_pool](docs/hm_pool.md)

### Fixed 
- Fix the wrong behavior in function `hm_pool_block_allocate` when the pass-in `block_size` or `blocks_per_page` is too big

- Fix the function `hm_pool_get_pages` can't get the number of page correctly

- Fix the wrong free logic in function `hm_pool_free`

### Changed
- `hm_pool_block_allocate` will return `NULL` if `blocks_per_page` or `block_size` is `zero`

- **Breaking** Change `hm_cmp` and `hm_hash` signatures from `void*` to use `const void*`



## [0.4.2] - 2026-06-23

### Changed
- **refactor:** extracted the `node-finding` logic from `hm_list_get`, `hm_list_del_index` and `hm_list_insert_index` into a standalone function `hm_list_get_node`, eliminating duplicate code.

## [0.4.1] - 2026-06-23

### Fixed
- Handle `SIZE_MAX` return from `max_prime()` during the `hm_map` resize to avoid using non-prime capacity



## [0.4.0] - 2026-06-22

### Changed
- **Breaking:** Change `hm_cmp` and `hm_hash` signatures from `void*` to use `const void*`
    - Users must update their signature accordingly, the code below is an example
    ```c
    /* old version */
    int my_cmp(void* ptr1, void* ptr2);
    size_t my_hash(void* ptr);

    /* new version */
    int my_cmp(const void* ptr1, const void* ptr2);
    size_t my_hash(const void* ptr);
    ```


## [0.3.0] - 2026-06-22

### Added
- Add `hm_list_sort` function that can sort a list to this library

## [0.2.7] - 2026-06-19

### Added
- Add `hm_list` and `hm_map` to this library.
- Add the function of iterator for `hm_list` and `hm_map`.

### Fixed
- Fix the situation of memory leak in function of `hm_list_del_index` .

## Changed
- Reduce the steps to find the target Node in list when use the function of `hm_list_get`, `hm_list_del_index` and `hm_list_insert_index`.