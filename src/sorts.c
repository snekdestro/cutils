#include  "sorts.h"
#include "Vector.h"
typedef uint32_t u32;
typedef int32_t i32;

#define BIT32BUCKETS 256

void countSort(uint32_t* arr, size_t size, uint32_t mask, int pow){
    uint32_t* output = malloc(sizeof(u32) * size);
    uint32_t counts[256] = {0};
    for(size_t i = 0; i < size; i++){
        counts[((arr[i] >> pow) & mask)]++;
    }
    for(size_t i = 1; i < 256; i++){
        counts[i] += counts[i-1];
    }
    for(int i = size -1; i >= 0; i--){
        uint32_t digit = ((arr[i] >> pow) & mask);
        output[counts[digit] - 1] = arr[i];
        counts[digit]--;

    }


    for(size_t i = 0; i < size; i++){
        arr[i] = output[i];
    }
    free(output);


}
void u32_RadixSort(uint32_t* arr, size_t size){
    if(size <= 1){
        return;
    }
    for(size_t i = 0; i < 4; ++i){
        countSort(arr, size, 255 << (i * 8), i * 8);
    }

}