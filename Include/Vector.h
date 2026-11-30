#ifndef VECTOR_H
#define VECTOR_H
#include <stdlib.h>
#include <stdint.h>

//probably a complete piece of shit, but who gives a fuck?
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

#define VECTOR_DEFINE(T) \
    VECTOR_DECLARE(T)\
    Vector_##T* Vector_##T##_init(){\
        Vector_##T* vec = malloc(sizeof(Vector_##T)); \
        vec->arr = NULL; \
        vec->length = 0;\
        vec->capacity= 0;\
        return vec;\
    }\
    int Vector_##T##_resize(Vector_##T* vec){\
        if(vec->capacity == 0){\
            vec->arr = malloc(4 * sizeof(T));\
            vec->capacity = 4;\
            return 0;\
        }\
        size_t newcap = vec->capacity << 1;\
        T* temp = realloc(vec->arr, sizeof(T) * newcap);\
        if(temp == NULL){\
            return -1;\
        }\
        vec->capacity = newcap;\
        vec->arr = temp;\
        return 0;\
    }\
    int Vector_##T##_shrink(Vector_##T* vec){\
        if(vec->capacity <= 4){\
            return 0;\
        }\
        size_t newcap = vec->capacity >> 1;\
        T* temp = realloc(vec->arr, sizeof(T) * newcap);\
        if(temp == NULL){\
            return -1;\
        }\
        vec->capacity = newcap;\
        vec->arr = temp;\
        return 0;\
    }\
    int Vector_##T##_setcap(Vector_##T* vec, size_t newcap){\
        if(newcap < vec->length){\
            return -2;\
        }\
        T* temp = realloc(vec->arr, newcap * sizeof(T));\
        if(temp == NULL){\
            return -1;\
        }\
        vec->capacity = newcap;\
        vec->arr = temp;\
        return 0;\
    }\
    int Vector_##T##_pushback(Vector_##T* vec, T data){\
        if(vec->capacity == vec->length){\
            if(Vector_##T##_resize(vec)){\
                return -1;\
            }\
        }\
        vec->arr[vec->length++] = data;\
        return 0;\
    }\
    T Vector_##T##_remove(Vector_##T* vec, size_t index){\
        T ret = *(vec->arr + index);\
        for(size_t i = index; i < vec->length - 1; ++i){\
            *(vec->arr + i) =  *(vec->arr + i + 1);\
        }\
        vec->length--;\
        if(vec->length < (vec->capacity >> 2)){\
            Vector_##T##_shrink(vec);\
        }\
        return ret;\
        \
    }\
    T Vector_##T##_set(Vector_##T* vec, T data, size_t index){\
        T ret = *(vec->arr +  index); \
        *(vec->arr + index) = data;\
        return ret;\
    }\
    void Vector_##T##_delete(Vector_##T* vec){\
        if(!vec){\
            return;\
        }\
        if(vec->arr){\
            free(vec->arr);\
        }\
        free(vec);\
    }\
    T* Vector_##T##_at(Vector_##T* vec, size_t index){\
        return vec->arr + index;\
    }\


#endif