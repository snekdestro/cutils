#ifndef SORTS_H
#define SORTS_H

#include <stdint.h>
#include <stddef.h>

#include <stdio.h>


#define SIGNEDRADIXSORT(T) \
    void radixsort_##T(T* arr, size_t size);




#define UNSIGNEDRADIXSORT(T)\
    void radixsort_##T(T* arr, size_t size);\
    //slightly different functions





#define INTROSORT(T, LESSTHAN)\
    void sort_swap_##T(T* arr, size_t a, size_t b){\
        T temp = arr[a];\
        arr[a] = arr[b];\
        arr[b] = temp;\
    }\
    void slicesiftdown_##T(T* arr, size_t start, size_t end, size_t i){\
        if(start >= end){\
            return;\
        }\
        while(1){\
            size_t largest = i; \
            size_t left = (i << 1) + 1; \
            size_t right =  (i << 1) + 2; \
            if(start + left < end && LESSTHAN(arr[start + largest], arr[start + left])){\
                largest = left; \
            }\
            if(start + right < end && LESSTHAN(arr[start + largest], arr[start + right])){\
                largest = right;\
            }            \
            if(largest == i){ \
                return;\
            }\
            T temp = arr[start + i]; \
            arr[start + i] = arr[start + largest]; \
            arr[start + largest] = temp;\
            i = largest;\
        }\
    }\
    void sliceheapify_##T(T* arr, size_t start, size_t end){\
        for(size_t i = (end - start) >> 1; i > 0; i--){\
            slicesiftdown_int(arr, start, end, i -1);\
        }\
    }\
    void sliceheapsort_##T(T* arr, size_t start, size_t end){\
        sliceheapify_##T(arr, start, end);\
        for(size_t i  = end; i > start + 1; i--){\
            sort_swap_##T(arr, i - 1, start);\
            slicesiftdown_##T(arr, start, i -1, 0);\
        }\
    }\
    int64_t partition_##T(T* arr, size_t start, size_t end){\
        size_t mid = start + ((end - start) >> 1);\
        if(LESSTHAN(arr[mid], arr[start])){\
            sort_swap_##T(arr, mid, start);\
        }\
        if(LESSTHAN(arr[end -1], arr[start])){\
            sort_swap_##T(arr, end - 1, start);\
        }\
        if(LESSTHAN(arr[end - 1], arr[mid])){\
            sort_swap_##T(arr, end - 1, mid);\
        }\
        sort_swap_##T(arr, mid, end - 1);\
        T pivot = arr[end - 1];\
        int64_t ret = start -1;\
        for(int64_t i = start; i < end - 1; i++){\
            if(LESSTHAN(arr[i], pivot)){\
                ret++;\
                T temp = arr[ret];\
                arr[ret] = arr[i];\
                arr[i] = temp;\
            }\
        }\
        T temp = arr[ret+1];\
        arr[ret+1] = arr[end - 1];\
        arr[end - 1] = temp;\
        return ret + 1;\
    }\
    void slicesort_##T(T* arr, size_t start, size_t end, size_t limit){\
        if(end - start <= 16){\
            for(size_t i = start + 1; i < end; i++){\
                T key = arr[i];\
                size_t j = i;\
                while(j > 0 && LESSTHAN(key, arr[j - 1])){\
                    arr[j] = arr[j - 1];\
                    j--;\
                }\
                arr[j] = key;\
            }\
        }\
        if(limit == 0){\
            sliceheapsort_##T(arr, start, end);\
            return;\
        }\
        if(start < end){\
            int64_t pi = partition_##T(arr, start, end);\
            slicesort_##T(arr, start, pi, limit - 1);\
            slicesort_##T(arr, pi + 1, end, limit -1);\
        }\
    }\
    void sort_##T(T* arr, size_t size){\
        if(size <= 1){\
            return;\
        }\
        slicesort_##T(arr, 0, size, 63u - (unsigned int)__builtin_clzl(size));\
    }\
//what the fuck is 63u - (unsigned int)__builtin_clzl(size) ???????



//dumb stupid declarations for primitives, since I can't be assed to redo everything by hand. Function names are verbose, by design.
UNSIGNEDRADIXSORT(uint8_t)
UNSIGNEDRADIXSORT(uint16_t)
UNSIGNEDRADIXSORT(uint32_t)
UNSIGNEDRADIXSORT(uint64_t)
UNSIGNEDRADIXSORT(uint_fast8_t)
UNSIGNEDRADIXSORT(uint_fast16_t)
UNSIGNEDRADIXSORT(uint_fast32_t)
UNSIGNEDRADIXSORT(uint_fast64_t)
UNSIGNEDRADIXSORT(uint_least8_t)
UNSIGNEDRADIXSORT(uint_least16_t)
UNSIGNEDRADIXSORT(uint_least32_t)
UNSIGNEDRADIXSORT(uint_least64_t)
UNSIGNEDRADIXSORT(uintptr_t)
UNSIGNEDRADIXSORT(uintmax_t)
UNSIGNEDRADIXSORT(size_t)
#endif