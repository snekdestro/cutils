#include "cutils.h"
#include <stdio.h>

static inline size_t hash_int(int x) {
    return (size_t)x * 2654435761u;
}
static inline bool equalint(int a, int b){
    return a == b;
}
static inline bool lqint(int a, int b){
    return a < b;
}
DEFINELIST(int);
VECTOR_DECLARE(int);
VECTOR_DEFINE(int);
HASHMAP_LINEARPROBING_IMPL(testMap, int, int, hash_int, equalint);
INTROSORT(int, lqint);




int main(int argc, char const *argv[])
{
    List_int* list = List_int_init();
    List_int_push(list, 32);
    List_int_push(list, 14);
    Node_int* cur = list->head;
    printf("%d\n", cur->data);
    printf("%d\n", cur->next->data);
    List_int_remove(list, 0);
    cur = list->head;
    printf("%d\n", cur->data);
    printf("%lu\n", list->length);
    List_int_remove(list, 0);
    printf("%lu\n", list->length);
    List_int_delete(list);
    Vector_int* vec = Vector_int_alloc();
    Vector_int_pushback(vec, 1231);
    printf("%d\n", *(Vector_int_at(vec,0)));
    Vector_int_delete(vec);

    uint32_t* testU = malloc(20 * sizeof(uint32_t));

    for(uint32_t i = 0; i < 20; i++){
        testU[19 - i] = i;
    }
    testU[3] = 1900;
    for(int i = 0; i < 20; i++){
        printf("%lu ", testU[i]);
    }
    printf("\n");
    radixsort_uint32_t(testU, 20);
    for(int i = 0; i < 20; i++){
        printf("%lu ", testU[i]);
    }
    printf("\n");
    free(testU);



    testMap* tt = testMap_alloc();
    testMap_insert(tt, 1 , 11);
    testMap_insert(tt, 2, 22);
    testMap_insert(tt,10, 300);
    printf("%d \n", *testMap_get(tt,1));
    printf("%d \n", *testMap_get(tt,2));
    printf("%d \n", *testMap_get(tt,10));
    testMap_insert(tt, 2, 21);
    printf("%d \n", *testMap_get(tt,2));
    testMap_delete(tt);
    tt = testMap_alloc();
    printf("%d\n", tt->cap);
    for(size_t i = 0; i < 8; i++){
        testMap_insert(tt, i,i);
    }
    for(size_t i = 0; i < 8; i++){
        printf("%zu %zu\n",i,*testMap_get(tt,i));
    }
    printf("%d\n", tt->occ);
    printf("%d\n", tt->cap);
    testMap_delete(tt);
    int* testI = malloc(32 * sizeof(int));
    for(int i = 0; i < 32; i++){
        testI[i] = 32 - i;
    }
    for(int i = 0; i < 32; i++){
        printf("%d ", testI[i]);
    }
    printf("\n");
    sort_int(testI, 32);
    //sliceheapsort_int(testI, 4, 32);
    for(int i = 0; i < 32; i++){
        printf("%d ", testI[i]);
    }
    printf("\n");
    return 0;
}
