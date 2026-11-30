#ifndef VECTOR_H
#define VECTOR_H
#include <stdlib.h>

#define VECTOR_DECLARE(T) \
    typedef struct Vector_##T{\
        T* arr;\
        size_t length;\
        size_t capacity;\
    }Vector_##T; \
    Vector_##T* Vector_##T##_init();\
    int Vector_##T##_resize(Vector_##T* vec);\
    int Vector_##T##_shrink(Vector_##T* vec);\
    int Vector_##T##_setcap(Vector_##T* vec, size_t newcap);\
    int Vector_##T##_pushback(Vector_##T* vec, T data);\
    T Vector_##T##_remove(Vector_##T* vec, size_t index);\
    T Vector_##T##_set(Vector_##T* vec, T data, size_t index);\
    T* Vector_##T##_at(Vector_##T* vec, size_t index);\
    void Vector_##T##_delete(Vector_##T* vec);



#endif