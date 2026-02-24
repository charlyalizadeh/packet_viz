#include "../../include/utils/zip.h"

static const size_t ZIP_CHUNK = 2048;
static const size_t MAX_PATH_LENGTH = 2048;

// A lot of edge cases are not considered but for my use case it'll do
static int create_path(const char *path, int is_file_path) {
    char tmp_path[MAX_PATH_LENGTH];
    struct stat *statbuf;
    mode_t mode;

    mode = 0000700;
    snprintf(tmp_path, sizeof(tmp_path), "%s", path);
    for(size_t i = 0; i < strlen(tmp_path); i++) {
        if(tmp_path[i] == '/') {
            tmp_path[i] = '\0';
            if(stat(tmp_path, statbuf) == -1) {
                if(mkdir(tmp_path, mode) == -1)
                    return EXIT_FAILURE;
            }
            tmp_path[i] = '/';
        }
    }
    if(is_file_path) {
        if(creat(path, mode) == -1)
            return EXIT_FAILURE;
    } else {
        if(mkdir(tmp_path, 0000700) == -1)
            return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

uint8_t *zip_read_bytes(zip_t *zip, int index, long *size) {
    zip_file_t *fileptr;
    uint8_t *buffer;
    int chunk_index;
    zip_int64_t nbytes;

    fileptr = zip_fopen_index(zip, index, 0);
    if(!fileptr)
        return NULL;
    buffer = malloc(ZIP_CHUNK);
    chunk_index = 0;
    *size = 0;
    do {
        nbytes =
            zip_fread(fileptr, buffer + chunk_index * ZIP_CHUNK, ZIP_CHUNK);
        if(nbytes == -1) {
            zip_fclose(fileptr);
            free(buffer);
            return NULL;
        }
        *size += nbytes;
        if(nbytes == ZIP_CHUNK) {
            chunk_index++;
            buffer = realloc(buffer, (chunk_index + 1) * ZIP_CHUNK);
        }
    } while(nbytes == ZIP_CHUNK);
    zip_fclose(fileptr);

    return buffer;
}
void unzip(const char *zippath, const char *out_dir) {
    zip_t *zip;
    zip_int64_t num_entries;
    long nbytes;
    uint8_t *buffer;
    const char *name;
    char path[4097];

    zip = zip_open(zippath, ZIP_RDONLY, NULL);
    if(!zip)
        printf("Couldn't open zip file: %s\n", zippath);
    num_entries = zip_get_num_entries(zip, 0);
    printf("Num entires in %s: %lu\n", zippath, num_entries);
    for(int i = 0; i < num_entries; i++) {
        buffer = zip_read_bytes(zip, i, &nbytes);
        if(!buffer)
            continue;
        name = zip_get_name(zip, i, 0);
        strcpy(path, out_dir);
        strcpy(path + strlen(out_dir), name);
        create_path(path, 1);
        write_bytes(path, buffer, nbytes);
        printf("Written %s: %lu bytes\n", path, nbytes);
        free(buffer);
    }
}
