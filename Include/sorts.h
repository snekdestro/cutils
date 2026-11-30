#ifndef SORTS_H
#define SORTS_H

#include <stdint.h>
#include <stddef.h>




#define SIGNEDRADIXSORT(T) \
    void radixsort_##T(T* arr, size_t size);




#define UNSIGNEDRADIXSORT(T)\
    void radixsort_##T(T* arr, size_t size);\
    //slightly different functions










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