#include <stdio.h>
#include "memory_manager.h"

// Example container setup
Container containers[MAX_CONTAINERS] = {
    {101, 60, 0}, {102, 50, 0}, {103, 40, 0}
};

int allocate_container_memory(int isolation_id, int size) {
    for (int i = 0; i < MAX_CONTAINERS; i++) {
        if (containers[i].id == isolation_id) {
            if (containers[i].memory_used + size <= containers[i].memory_limit) {
                containers[i].memory_used += size;
                return 1;
            } else {
                printf("Container %d memory violation! Requested %d, used %d/%d\n",
                       isolation_id, size, containers[i].memory_used, containers[i].memory_limit);
                return 0;
            }
        }
    }
    return 0; // container not found
}

void free_container_memory(int isolation_id, int size) {
    for (int i = 0; i < MAX_CONTAINERS; i++) {
        if (containers[i].id == isolation_id) {
            containers[i].memory_used -= size;
            if (containers[i].memory_used < 0) containers[i].memory_used = 0;
        }
    }
}
