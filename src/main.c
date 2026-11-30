#include "LinkedList.h"
#include "Vector.h"
#include <stdio.h>
#include "sorts.h"
DEFINELIST(int);
VECTOR_DECLARE(int);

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
    Vector_int* vec = Vector_int_init();
    Vector_int_pushback(vec, 1231);
    printf("%d\n", *(Vector_int_at(vec,0)));
    Vector_int_delete(vec);

    uint32_t* testU = malloc(20 * sizeof(uint32_t));

    for(uint32_t i = 0; i < 20; i++){
        testU[19 - i] = i;
    }
    for(int i = 0; i < 20; i++){
        printf("%lu ", testU[i]);
    }
    u32_RadixSort(testU, 20);
    for(int i = 0; i < 20; i++){
        printf("%lu ", testU[i]);
    }
    free(testU);
    return 0;
}
