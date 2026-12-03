# hmfocx
A library of some basic container   

## Build Methods

### Get `Library` Directly

> This part can tell you how to get static library of this project  

#### Git clone  

```shell
git clone https://github.com/Flmpx/hmfocx.git && cd hmfocx
```


#### Build with cmake

```shell
cmake -B build -S . 
```


#### Generate the static library

```shell
cmake --build build
```


#### Everything has been done  

you can find a static library named `libhmfocx.a` in the `bin` folder, and you can use it in your project  



### Use `CMake` Completely

> I strongly suggest you to use `cmake` to clone, build and use this library(In that case, you can see some comments when you use this function)  

#### Add some code in `CMakeLists.txt` of your project  

```cmake
# ...
include(FetchContent)

FetchContent_Declare(
    hmfocx
    GIT_REPOSITORY https://github.com/Flmpx/hmfocx.git  # or git@github.com:Flmpx/hmfocx.git
    GIT_TAG v0.16.0
)

FetchContent_MakeAvailable(hmfocx)

# ...

target_link_libraries(your_executable PRIVATE hmfocx)
```

#### Run some normal commands of `cmake`  
```shell
cmake -B build -S . && cmake --build build
```

## Detail Information About Containers

### The document include next part
- Introduction of containers
- The detained comment about functions of every containers
- `Try` part will teach you how to calling these function
- It also has some `Tip`,  `Note` or `Warning`

### Document Link

| **Struct Name** | **Fact** |
| ---------------- | ----------- |
| [hm_list](docs/hm_list.md) | List | 
| [hm_map](docs/hm_map.md) | Hash Table(Map) | 
| [hm_pool](docs/hm_pool.md) | Memory Pool |
| [hm_stack](docs/hm_stack.md) | Stack |
| [hm_queue](docs/hm_queue.md) | Queue |
| [hm_heap](docs/hm_heap.md) | Heap |
| [hm_set](docs/hm_set.md) | Hash Set |
| [hm_arr](docs/hm_arr.md) | Array |
| [hm_str](docs/hm_str.md) | String |

## Design

The Container include the main container and it's iterator  

### The Name Of Containers Or Some Variable
Main format -- `hm_{container}_{Other_1}_{Other_2}_ ...`  

- All containers' name start with `hm_`, like List's name -- `hm_list`, and this is a flag of this library
- And there are some `enum` or `struct` in every container, like Map's entry name -- `hm_map_entry` and List's node name --`hm_list_node`, some enum's name see the comment of every function

### The Functions' Name Of Every Container
Main format -- `hm_{container}_{action}_{more info}_ ...`  

- Like conatiner's name, it must start with `hm_`
- The action include `init`, `insert`, `del`, `shrink`, `clear`, `free` and more...

