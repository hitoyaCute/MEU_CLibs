// vim: ft=c
#ifndef INCLUDE_SORTING_MERGE_SORT_H_
#define INCLUDE_SORTING_MERGE_SORT_H_

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>

#define OR ||
#define AND &&
#define NOT !

#ifdef __GCC_DESTRUCTIVE_SIZE
    const size_t CACHE_SIZE = __GCC_DESTRUCTIVE_SIZE;
#else
    const size_t CACHE_SIZE = 64;
#endif

#define create_merge_sort_func(name, type)                                                          \
void name(type* arr, const uint32_t start, const uint32_t end, const uint32_t core_count) {         \
    if (start >= end || arr == nullptr) return;                                                     \
                                                                                                    \
    uint32_t mid = start + (end - start) / 2;                                                       \
                                                                                                    \
    name(arr, start, mid, core_count);                                                              \
    name(arr, mid + 1, end, core_count);                                                            \
                                                                                                    \
    const uint32_t size = end - start + 1;                                                          \
                                                                                                    \
    type temp_arr[size];                                                                            \
                                                                                                    \
    for (uint32_t i = start; i <= end; i++) {                                                       \
        temp_arr[i - start] = arr[i];                                                               \
    }                                                                                               \
                                                                                                    \
    uint32_t first = 0;                     /* Start of left half*/                                 \
    uint32_t second = (mid + 1) - start;    /* Start of right half*/                                \
                                                                                                    \
    for (uint32_t i = start; i <= end; i++) {                                                       \
        if (first > mid- start) {                                                                   \
            arr[i] = temp_arr[second++];                                                            \
        } else if (second > end - start) {                                                          \
            arr[i] = temp_arr[first++];                                                             \
        } else if (temp_arr[first] <= temp_arr[second]) {                                           \
            arr[i] = temp_arr[first++];                                                             \
        } else {                                                                                    \
            arr[i] = temp_arr[second++];                                                            \
        }                                                                                           \
    }                                                                                               \
}

#ifdef MERGE_SORT_IMPL
create_merge_sort_func(merge_sort_f, float)
create_merge_sort_func(merge_sort_i, int)
create_merge_sort_func(merge_sort_u, unsigned int)
create_merge_sort_func(merge_sort_int8, int8_t)
create_merge_sort_func(merge_sort_int16, int16_t)
create_merge_sort_func(merge_sort_int32, int32_t)
create_merge_sort_func(merge_sort_int64, int64_t)
create_merge_sort_func(merge_sort_uint8, uint8_t)
create_merge_sort_func(merge_sort_uint16, uint16_t)
create_merge_sort_func(merge_sort_uint32, uint32_t)
create_merge_sort_func(merge_sort_uint64, uint64_t)



#define merge_sort(array_ref, count) do {                                 \
    long core_count = sysconf(_SC_NPROCESSORS_ONLN);                      \
    _Generic(*(array_ref),                                                \
        float: merge_sort_f((void*)(array_ref), 0, count - 1, core_count),\
        int  : merge_sort_i((void*)(array_ref), 0, count - 1, core_count),\
        default: ({fprintf(stderr,"TypeError: unexpected type passed to the merge_sort\n"); exit(EXIT_FAILURE);})\
    );\
} while(0)

#endif

#endif  // INCLUDE_SORTING_MERGE_SORT_H_
