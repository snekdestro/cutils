#ifndef DSTRING_H
#define DSTRING_H


#include <stdlib.h>

const size_t DSTRING_FAILEDFIND = (size_t)(-1); 
typedef struct dstring{
    char* size;
    size_t len; //essentially idx of \u0
    size_t capacity;
} bstring;

//CATS
void dstr_catc(dstring* str, char c); //modifies left, adds
void dstr_cats(dstring* str, const char* cstr);
void dstr_cat(dstring* str, const dstring* add);

//FINDS
size_t dstr_findc_at(dstring* str, char c, size_t start, size_t end); //find first index of char in [start, end)
size_t dstr_findc(dstring* str, char c);
size_t dstr_finds_at(dstring* str, const char* cstr, size_t start, size_t end); //find first index of cstring in [start, end)
size_t dstr_finds(dstring* str, const char* cstr);
size_t dstr_find_at(dstring* str, const dstring* targ, size_t start, size_t end);
size_t dstr_find(dstring* str, const dstring* targ); //find first index of dstring in [start, end)

//INITS/ALLOCS/COPY
dstring* dstr_alloc(void); //returns empty dstr.
dstring* dstr_alloc_cstr(const char* cstr); //copies cstr and returns pointer to dstr.
dstring* dstr_copy(dstring* other); //copies from dstr.












#endif