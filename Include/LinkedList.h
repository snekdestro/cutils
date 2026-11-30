#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include <stdlib.h>

#define DEFINELIST(T) \
    typedef struct Node_##T{ \
        T data; \
        struct Node_##T* next; \
    }Node_##T; \
    \
    typedef struct List_##T{ \
        Node_##T* head; \
        Node_##T* end; \
        unsigned long length;\
    }List_##T; \
    \
    List_##T* List_##T##_init(){ \
        List_##T* ret = malloc(sizeof(List_##T)); \
        ret->head = NULL; \
        ret->end = NULL; \
        ret->length = 0; \
        return ret; \
    } \
    \
    Node_##T* Node_##T##_init(T data){ \
        Node_##T* ret = malloc(sizeof(Node_##T)); \
        ret->data = data; \
        ret->next = NULL; \
        return ret; \
    } \
    void List_##T##_push(List_##T* list, T data){ \
        Node_##T* next = Node_##T##_init(data); \
        if(list->end){ \
            list->end->next = next; \
            list->end = next; \
        }else{ \
            list->head = next; \
            list->end = next; \
        } \
        list->length++;\
    } \
    void List_##T##_delete(List_##T* list){\
        Node_##T* last = list->head; \
        while(last){ \
            Node_##T* cur = last->next; \
            free(last); \
            last = cur; \
        } \
        free(list); \
    } \
    \
    T List_##T##_remove(List_##T* list, unsigned long loc){ \
        if(loc == 0){ \
            Node_##T* old = list->head; \
            if(list->length == 1){ \
                list->head = NULL; \
                list->end = NULL; \
                T ret = old-> data; \
                free(old); \
                list->length--;\
                return ret;  \
            } \
            T ret = old->data; \
            list->head = list->head->next; \
            free(old); \
            list->length--;\
            return ret; \
        } \
        Node_##T* cur = list->head; \
        for(unsigned long i = 0; i < loc - 1; i++){ \
            cur = cur->next; \
        }\
        Node_##T* old = cur->next;\
        cur->next = old->next;\
        T ret = old->data;\
        if(loc == list->length - 1){\
            list->end = cur;\
        }\
        free(old); \
        list->length--; \
        return ret; \
    } \
   














#endif