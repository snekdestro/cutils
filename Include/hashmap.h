#ifndef HASHMAP_H
#define HASHMAP_H
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
enum {
    CUTILS_HASHMAP_EMPTY = 0,
    CUTILS_HASHMAP_OCCUPIED = 1,
    CUTILS_HASHMAP_TOMBSTONE = 2,
};
#define HASHMAP_LINEARPROBING_DECLARE(name, K, V) \
    typedef struct name\
    {\
        K* keys;\
        V* vals;\
        uint8_t* states;\
        size_t len;\
        size_t occ;\
        size_t cap;\
    } name;\
    bool name##_insert(name* map, K key, V value); \
    void name##_delete(name* m);\
    name* name##_init();\
    void name##_rehash(name* map);\
    bool name##_insert(name* map, K key, V val);\
    V* name##_get(name* map, K key);\
    bool name##_remove(name* map, K key);

//Does what it says. Documentation coming soon!
#define HASHMAP_LINEARPROBING_DEFINE(name, K,V, HASH_FUNC, EQ)\
    HASHMAP_LINEARPROBING_DECLARE(name, K, V) \
    name* name##_initSize(size_t cap){\
        name* m = malloc(sizeof(name));\
        m->len =0; \
        m->cap = cap; \
        m->keys = malloc(cap * sizeof(K)); \
        m->vals = malloc(cap * sizeof(V)); \
        m->states = calloc(cap, sizeof(uint8_t)); \
        m->occ = 0; \
        return m; \
    }\
    void name##_delete(name* m){\
        free(m->keys);\
        free(m->vals);\
        free(m->states);\
        free(m);\
    }\
    name* name##_init(){\
        return name##_initSize(8);\
    }\
    void name##_rehash(name* map){\
        name* newmap = name##_initSize(map->cap << 1);\
        for(size_t i = 0; i < map->cap; ++i){\
            if(map->states[i] ^ 1){ \
                continue;\
            }\
            name##_insert(newmap, map->keys[i], map->vals[i]); \
        } \
        free(map->keys); \
        free(map->vals); \
        free(map->states); \
        map->keys = newmap->keys; \
        map->vals = newmap->vals; \
        map->states = newmap->states;\
        map->occ = newmap->occ;\
        map->len = newmap->len;\
        map->cap = newmap->cap;\
        free(newmap); \
    }\
    bool name##_insert(name* map, K key, V val){\
        size_t idx = HASH_FUNC(key) & (map->cap - 1);\
        size_t firststone = 1; \
        bool foundstone = false; \
        while(map->states[idx]){\
            if(map->states[idx] == CUTILS_HASHMAP_TOMBSTONE && !foundstone){ \
                foundstone = true; \
                firststone = idx; \
            } \
            if(map->states[idx] == CUTILS_HASHMAP_OCCUPIED && EQ(map->keys[idx], key)){ \
                map->vals[idx] = val; \
                return false; \
            } \
            idx++; \
            if(idx >= map->cap){\
                idx = 0; \
            }\
        }\
        \
        if(foundstone){ \
            map->states[firststone] = CUTILS_HASHMAP_OCCUPIED; \
            map->keys[firststone] = key; \
            map->vals[firststone] = val; \
            map->len++; \
            return true; \
        } \
        map->states[idx] = CUTILS_HASHMAP_OCCUPIED;\
        map->keys[idx] = key;\
        map->vals[idx] = val;\
        map->len++; \
        map->occ++; \
        if(map->occ >  (map->cap >> 1)){ \
            name##_rehash(map); \
        }\
        return true; \
    }\
    V* name##_get(name* map, K key){ \
        size_t idx = HASH_FUNC(key) & (map->cap - 1);\
        while(map->states[idx]){ \
            if(map->states[idx] == CUTILS_HASHMAP_TOMBSTONE){ \
                continue; \
            } \
            if(EQ(map->keys[idx], key)){ \
                return map->vals + idx; \
            }\
            idx++;\
        }\
        return NULL; \
    } \
    bool name##_remove(name* map, K key){\
        size_t idx = HASH_FUNC(key) & (map->cap - 1);\
        while(map->states[idx]){ \
            if(map->states[idx] == CUTILS_HASHMAP_TOMBSTONE){ \
                continue; \
            } \
            if(EQ(map->keys[idx],key)){ \
                map->states[idx] = CUTILS_HASHMAP_TOMBSTONE;\
                map->len--;\
                return true; \
            }\
            idx++;\
        }\
        return false; \
    }\
















#endif