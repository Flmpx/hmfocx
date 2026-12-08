# Test Code Formatting

> This `README.md` will describe how to write tests for each container  


## Test Content

> Dir Location: `test/{container}/`  

### Test Category

> Test include `function`, `stress` and `boundary` tests, and they are stored in a separate c file    


| Part    |  Func Name Format                   | File Location |
| ------- | ----------------------------------- | ---------- |
| `function test` | `ft_{main content of test}` | `test/{container}/src/ft_hm_{container}.c` |
| `boundary test` | `bt_{main content of test}` | `test/{container}/src/bt_hm_{container}.c` |
| `stress test`   | `st_{main content of test}` | `test/{container}/src/st_hm_{container}.c` |

### Dir Tree

```txt
.
├── src
│   ├── ft_hm_{container}.c     # function test
│   ├── bt_hm_{container}.c     # boundary test
│   └── st_hm_{container}.c     # stress test
├── test_hm_{container}.h   # public header file
├── test_hm_{container}.c   # entrance file(main func) 
└── CMakeLists.txt          # CML
```

### Basic Content Of Every File

> This is a example of `hm_str`


#### **CML**

```cmake
cmake_minimum_required(VERSION 3.28.3)

# Set the target container name that will be test, format: hm_{container}
# And use this variable to reduce repetitive container's name 
set(HM_TARGET hm_str)                  

project(test_${HM_TARGET})              # project name, use the HM_TARGET to replace

set(hm_test ${CMAKE_CURRENT_SOURCE_DIR}/test_${HM_TARGET}.c)                     # test file
file(GLOB hm_fbs_test "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")  # function, boundary and stress test file


set(hm_test_tool ${CMAKE_CURRENT_SOURCE_DIR}/../hm_test_tool.c)              # some useful tools for each test part, such as printing test information, cmp and hash

# The output path of executable in remote and local test is the same -- `bin/`
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# The following code is normal build process

set(CMAKE_BUILD_TYPE Debug)

# build use test file and tool file
add_executable(test_${HM_TARGET} ${hm_test} ${hm_test_tool} ${hm_fbs_test})

target_link_libraries(test_${HM_TARGET} PRIVATE hmfocx)     # use hmfocx library directly

add_test(NAME test_${HM_TARGET} COMMAND test_${HM_TARGET})
```

#### **Header File**

```c
#ifndef TEST_HM_STR_H
#define TEST_HM_STR_H

#include "../hm_test_tool.h"

#include <hm_str.h>

/* This variable can record the total number of failures and it can be used as a return value to check whether the test passed */
extern int all_failure_num;

/* use a macro to replace the repetitive code  */
#define HM_TEST_COUNTER \
    all_failure_num += fail_cnt;


extern void function_test();
extern void boundary_test();
extern void stress_test();

#endif
```

#### **Entrance File(main func)**

```c
#include "test_hm_str.h"

int all_failure_num = 0;

int main()
{
    function_test();
    boundary_test();
    stress_test();

    return all_failure_num;
}
```

#### **Test File**

Each inner test func should be **static**  

```c
#include "../test_hm_str.h"

#include <string.h>
#include <stdlib.h>


static void ft_init() {
    
}

static void ft_init_reserve() {

}

void function_test() {
    ft_init();
    ft_init_reserve();
}
```

The format of `HEAD INFO` -- `{Container} | {TYPE OF TEST} | {TEST CONTENT} | {OTHER INFO}`    

```c
void test_str_init() {
    int fail_cnt = 0;   // record the total number of failures of this part
    int tag = 0;
    print_run("STR | FUNC | INIT");           /** START BLOCK **/
    
    
    int fail = 0;
    
    /* Some Test */
    
    /*** CHECK ***/
    check_res(fail == 0, "some deail information of faillure", &fail_cnt, tag++);
    
    
    
    print_end("STR | FUNC | INIT", fail_cnt);     /** END BLOCK **/
    HM_TEST_COUNTER         // recode the all failure number
}
```

You should use `print_run_time()` to print information in `stress test`, or use `print_speed_vs()` to print the speed comparsion result with other container in the equal scale    

```c

void print_run_time("INSERT", start, end, nums[i], nums[i]);
void print_speed_vs(const char* info_a, clock_t start_a, clock_t end_a,
                    const char* info_b, clock_t start_b, clock_t end_b,
                    size_t scale, size_t oper_cnt);
```


Some brief information about important and auxiliary functions, some parameters in [test/hm_test_tool.h](hm_test_tool.h) and [test/hm_test_tool.c](hm_test_tool.c)  


| Function | Brief Desctiption|
| --------- | ------- |
| `print_run()` | Print information at the start of a test part|  
| `check_res()`| Check if the result is true <br> It will `print information with tag` and `change the value of fail_cnt` if `res == false` | 
| `print_end()` | Print information of this test  according to the number of `fail_cnt` at end | 
| `print_run_time()` | prints `cost time` and `speed` according to the passed-in parameters |
| `print_speed_vs()` | prints `cost time` and `speed`  for each set of passed-in parameters <br> Also, `compare them` |

## How To Run Test

Go back to root dirctory of this project  
You should to kown these option(**HMFOCX_{CONTAINER}_TEST**) for building use cmake  


| Option | For |
| --- | --- |
| `HMFOCX_LIST_TEST` | hm_list |
| `HMFOCX_MAP_TEST` | hm_map |
| `HMFOCX_POOL_TEST` | hm_pool |
| `HMFOCX_STACK_TEST` | hm_stack |
| `HMFOCX_QUEUE_TEST` | hm_queue |
| `HMFOCX_HEAP_TEST` | hm_heap |
| `HMFOCX_SET_TEST` | hm_set |
| `HMFOCX_ARR_TEST` | hm_arr |
| `HMFOCX_STR_TEST` | hm_str |

And `HMFOCX_BUILD_TEST` is the main option to start test build   

For example, run next command when run str test  

```shell
cmake -B build -S . -DHMFOCX_BUILD_TEST=ON -DHMFOCX_STR_TEST=ON

cmake --build build 

cd build && ctest -V
```


## Tips

>  [!Tip]
>  - You can delete some test group if you think some test is unnecessary, such as `hm_stack` doesn't rellay need stress test
>  - You can add some test group if you think some test is needed
>  - The number of blank lines below of **START BLOCK** (`int fail_cnt = 0;` & `int tag = 0;` & `print_run()` ) and above of **END BLOCK** ( `print_end()` & `HM_TEST_COUNTER` ) must be greater than `0`