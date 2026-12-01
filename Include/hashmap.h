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
    typedef struct name##_entry{\
        K key;\
        V val;\
        uint8_t state;\
    } name_##_entry;\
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
    name* name##_alloc();\
    void name##_rehash(name* map);\
    bool name##_insert(name* map, K key, V val);\
    V* name##_get(name* map, K key);\
    bool name##_remove(name* map, K key);\
    name name##_init_size(size_t cap);\
    void name##_destroy(name* m);\
    name name##_init();\
    name* name##_alloc_size(size_t cap);
//Does what it says. Documentation coming soon!
#define HASHMAP_LINEARPROBING_DEFINE(name, K,V, HASH_FUNC, EQ)\
    HASHMAP_LINEARPROBING_DECLARE(name, K, V) \
    name* name##_alloc_size(size_t cap){\
        name* m = malloc(sizeof(name));\
        m->len =0; \
        m->cap = cap; \
        m->keys = malloc(cap * sizeof(K)); \
        m->vals = malloc(cap * sizeof(V)); \
        m->states = calloc(cap, sizeof(uint8_t)); \
        m->occ = 0; \
        return m; \
    }\
    void name##_destroy(name* m){\
        if(!m){ \
            return; \
        }\
        free(m->keys);\
        free(m->vals);\
        free(m->states);\
        m->keys = NULL; \
        m->vals = NULL; \
        m->states = NULL; \
    } \
    void name##_delete(name* m){\
        if(!m){\
            return;\
        }\
        name##_destroy(m);\
        free(m);\
    }\
    name* name##_alloc(){\
        return name##_alloc_size(8);\
    }\
    name name##_init_size(size_t cap){\
        name map = {NULL, NULL, NULL, 0, 0, cap};\
        map.keys =  malloc(cap * sizeof(K)); \
        map.vals = malloc(cap * sizeof(V)); \
        map.states = calloc(cap, sizeof(uint8_t)); \
        return map;\
    }\
    name name##_init(){\
        return name##_init_size(8);\
    }\
    void name##_rehash(name* map){\
        name newmap = name##_init_size(map->cap << 1);\
        for(size_t i = 0; i < map->cap; ++i){\
            if(map->states[i] ^ 1){ \
                continue;\
            }\
            name##_insert(&newmap, map->keys[i], map->vals[i]); \
        } \
        free(map->keys); \
        free(map->vals); \
        free(map->states); \
        *map = newmap;\
    }\
    bool name##_insert(name* map, K key, V val){\
        if(map->occ >  (map->cap >> 1)){ \
            name##_rehash(map); \
        }\
        size_t idx = HASH_FUNC(key) & (map->cap - 1);\
        size_t firststone = 1; \
        bool foundstone = false; \
        while(map->states[idx]){\
            if(map->states[idx] == CUTILS_HASHMAP_TOMBSTONE && !foundstone){ \
                foundstone = true; \
                firststone = idx; \
            }else if(map->states[idx] == CUTILS_HASHMAP_OCCUPIED && EQ(map->keys[idx], key)){ \
                map->vals[idx] = val; \
                return false; \
            } \
            idx = (idx + 1) & (map->cap - 1);\
        }\
        \
        if(foundstone){ \
            idx = firststone;\
        }else{\
            map->occ++;\
        }\
        map->states[idx] = CUTILS_HASHMAP_OCCUPIED;\
        map->keys[idx] = key;\
        map->vals[idx] = val;\
        map->len++; \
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