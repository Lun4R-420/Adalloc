#include <unistd.h>
#include <assert.h>
#include <stdalign.h>
#include <string.h>
#include <stdint.h>
#include "adalloc.h"

typedef struct Block {
    alignas(16) size_t size;
    int free;
    struct Block *next;
} Block;

#define META_SIZE sizeof(Block)

static Block *global_list = NULL;

static Block *get_free_block(Block **last, size_t size) {
    if (!global_list) {
        return NULL;
    }
    Block *curr = global_list;
    while (curr && !(curr->free && curr->size >= size)) {
        *last = curr;
        curr = curr->next;
    }
    return curr;
}

static Block *request_block(Block *last, size_t size) {
    Block *block = sbrk(0);
    void *request = sbrk(size + META_SIZE);
    if (request == (void*) -1) {
        return NULL;
    }
    assert((void*)block == request);
    
    if (last) {
        last->next = block;
    }
    block->size = size;
    block->free = 0;
    block->next = NULL;
    return block;
}
void *adalloc(size_t size) {
    if (size <= 0 || size > INTPTR_MAX - 15 - META_SIZE) {
        return NULL;
    }

    if (size % 16) {
        size = (size / 16 + 1) * 16;
    }

    Block *block;
    
    if (!global_list) {
        block = request_block(NULL, size);
        if (!block) {
            return NULL;
        }
        global_list = block;
    } else {
        Block *last = global_list;
        block = get_free_block(&last, size);
        if (!block) {
            block = request_block(last, size);
            if (!block) {
                return NULL;
            }
        } else {
            block->free = 0;
        }
    }

    return block + 1;
}

static Block *get_block_ptr(void *ptr) {
    return (Block*) ptr - 1;
}

void adfree(void *ptr) {
    if (!ptr) {
        return;
    }

    Block *block_ptr = get_block_ptr(ptr);
    assert(block_ptr->free == 0);
    block_ptr->free = 1;
}

void *acalloc(size_t count, size_t size) {
    if (size != 0 && count > SIZE_MAX / size) {
        return NULL;
    }

    size_t total_size = count * size;
    void *alloc = adalloc(total_size);
    
    if (alloc) {
        memset(alloc, 0, total_size);
    }
    return alloc;
}

void *radelloc(void *ptr, size_t size) {
    if (!ptr) {
        return adalloc(size);
    }

    Block *block_ptr = get_block_ptr(ptr);
    if (block_ptr->size >= size) {
        return ptr;
    }

    void *new_ptr = adalloc(size);
    if (!new_ptr) {
        return NULL;
    }

    memcpy(new_ptr, ptr, block_ptr->size);
    adfree(ptr);

    return new_ptr;
}
