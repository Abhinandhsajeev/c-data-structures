cmake_minimum_required(VERSION 3.10)
project(c_data_structures C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

# Optional: build with AddressSanitizer + UBSan  (cmake -DSANITIZE=ON ..)
option(SANITIZE "Enable AddressSanitizer and UBSan" OFF)
if(SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

add_library(ds STATIC
  src/dynarray.c
  src/linked_list.c
)
target_include_directories(ds PUBLIC include)

enable_testing()

foreach(name dynarray linked_list)
  add_executable(test_${name} tests/test_${name}.c)
  target_link_libraries(test_${name} PRIVATE ds)
  target_include_directories(test_${name} PRIVATE tests)
  add_test(NAME ${name} COMMAND test_${name})
endforeach()
