#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#define MAX_CONTAINERS 10

typedef struct {
    int id;
    int memory_limit;
    int memory_used;
} Container;

extern Container containers[MAX_CONTAINERS];

int allocate_container_memory(int isolation_id, int size);
void free_container_memory(int isolation_id, int size);

#endif
