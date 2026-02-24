#include "../../include/utils/io.h"

// Source:
// https://stackoverflow.com/questions/22059189/read-a-file-as-byte-array
uint8_t *read_bytes(const char *path, long *size) {
    FILE *fileptr;
    uint8_t *buffer;
    long filelen;

    fileptr = fopen(path, "rb");
    if(!fileptr)
        return NULL;
    fseek(fileptr, 0, SEEK_END);
    filelen = ftell(fileptr);
    rewind(fileptr);

    buffer = (uint8_t *)malloc(filelen * sizeof(uint8_t));
    if(!buffer)
        return NULL;
    if((long)fread(buffer, 1, filelen, fileptr) != filelen) {
        fclose(fileptr);
        free(buffer);
        return NULL;
    }
    fclose(fileptr);
    *size = filelen;

    return buffer;
}
int write_bytes(const char *path, uint8_t *buffer, size_t n) {
    FILE *fileptr;

    fileptr = fopen(path, "wb");
    if(!fileptr)
        return EXIT_FAILURE;
    fwrite(buffer, 1, n, fileptr);
    fclose(fileptr);

    return EXIT_SUCCESS;
}
