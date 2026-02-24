#include "../../include/utils/memory.h"

void free_str_array(char **arr) {
    if(!arr)
        return;

    size_t i;

    i = 0;
    while(arr[i])
        free(arr[i++]);
    free(arr);
}
void *emalloc(size_t size) {
    void *ptr;

    ptr = malloc(size);
    if(!ptr) {
        fprintf(stderr, "Error malloc\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void *ecalloc(size_t n, size_t size) {
    void *ptr;

    ptr = calloc(n, size);
    if(!ptr) {
        fprintf(stderr, "Error calloc\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}
