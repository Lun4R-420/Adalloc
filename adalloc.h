#ifndef ADALLOC_H
#define ADALLOC_H

#include <stddef.h>

void *adalloc(size_t size);
void adfree(void *ptr);
void *acalloc(size_t count, size_t size);
void *radelloc(void *ptr, size_t size);

#endif  