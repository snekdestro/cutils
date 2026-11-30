#include  "sorts.h"
#include <stdlib.h>
typedef uint32_t u32;
typedef int32_t i32;





#define CONSTRUCTCOUNTSORT(T)\
    static inline void T##_countsort(T* arr, size_t size,  int pow){\
        T* output = malloc(sizeof(T) * size);\
        uint32_t counts[256] = {0};\
        for(size_t i = 0; i < size; i++){\
            counts[((arr[i] >> pow) & 255)]++;\
        }\
        for(size_t i = 1; i < 256; i++){\
            counts[i] += counts[i-1];\
        }\
        for(int i = size -1; i >= 0; i--){\
            uint32_t digit = ((arr[i] >> pow) & 255);\
            output[counts[digit] - 1] = arr[i];\
            counts[digit]--;\
        }\
        for(size_t i = 0; i < size; i++){\
            arr[i] = output[i];\
        }\
        free(output);\
    }\

#define CONSTRUCTSIGNEDRADIXSORT(T)\
    CONSTRUCTCOUNTSORT(T)\
    void radixsort_##T(T* arr, size_t size){\
        if(size <= 1){\
            return;\
        }\
        for(size_t i = 0; i < size; i++){\
            ((unsigned char*)(&arr[i]))[sizeof(T) -1] ^= 0x80u;\
        }\
        for(int i = 0; i < sizeof(T); i++){\
            T##_countsort(arr, size, i * 8); \
        }\
        for(size_t i = 0; i < size; i++){\
            ((unsigned char*)(&arr[i]))[sizeof(T) -1] ^= 0x80u;\
        }\
    }\


#define CONSTRUCTUNSIGNEDRADIXSORT(T)\
    CONSTRUCTCOUNTSORT(T)\
    void radixsort_##T(T* arr, size_t size){\
        if(size <= 1){\
            return;\
        }\
        for(int i = 0; i < sizeof(T); i++){\
            T##_countsort(arr, size, i * 8);\
        }\
    }\



CONSTRUCTUNSIGNEDRADIXSORT(uint8_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint16_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint32_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint64_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_fast8_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_fast16_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_fast32_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_fast64_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_least8_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_least16_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_least32_t)
CONSTRUCTUNSIGNEDRADIXSORT(uint_least64_t)
CONSTRUCTUNSIGNEDRADIXSORT(uintptr_t)
CONSTRUCTUNSIGNEDRADIXSORT(uintmax_t)
CONSTRUCTUNSIGNEDRADIXSORT(size_t)