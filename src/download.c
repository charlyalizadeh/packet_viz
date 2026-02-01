#include "../include/download.h"


/* UTILITIES */
// INI handling
static int handler(void* user, const char* section, const char* name, const char* value) {
    if(!user || !section || !name || !value)
        return -1;

    StrMap* sm;
    char key[255]; // Should be enough
    
    sm = (StrMap*)user;
    snprintf(key, sizeof(key), "%s_%s", section, name);
    sm_put(sm, key, value);

    return 1;
}
static void iter(const char *key, const char *value, const void *obj) {
    printf("%s: %s\n", key, value);
}
// Source: https://stackoverflow.com/questions/22059189/read-a-file-as-byte-array
uint8_t* read_bytes(char* path, long* size) {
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
int write_bytes(char* path, uint8_t* buffer, size_t n) {
    FILE *fileptr;

    fileptr = fopen(path, "wb");
    if(!fileptr)
        return EXIT_FAILURE;
    fwrite(buffer, 1, n, fileptr);
    fclose(fileptr);

    return EXIT_SUCCESS;
}
void bin2str(unsigned char* bin, char* str, size_t len) {
    for(size_t i = 0; i < len; i++)
        sprintf(&str[i * 2], "%.2x", bin[i]);
    str[len] = '\0';
}


/* DOWNLOAD */
int download_file(char* url, char* out, char* username, char* password) {
    CURL* curl;
    FILE* file;
    CURLcode res;

    curl = curl_easy_init();
    if(!curl)
        return EXIT_FAILURE;
    file = fopen(out, "wb");
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    if(username)
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
    if(password)
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
    res = curl_easy_perform(curl);
    if(res)
        return EXIT_FAILURE;
    curl_easy_cleanup(curl);
    fclose(file);

    return EXIT_SUCCESS;
}
int download_and_check_SHA256(char* url, char* out, char* url_SHA256, char* username, char* password) {
    uint8_t* bytes; 
    uint8_t* bytes_sha256;
    uint8_t bytes_sha256_computed_bin[32];
    uint8_t bytes_sha256_computed_str[64];
    long bytes_len;
    long bytes_sha256_len;
    int result;

    if(!download_file(url, out, username, password))
        return EXIT_FAILURE;

    download_file(url_SHA256, "temp.sha256", username, password);
    bytes = read_bytes(out, &bytes_len);
    bytes_sha256 = read_bytes("temp.sha256", &bytes_sha256_len);
    SHA256(bytes, bytes_len, bytes_sha256_computed_bin);
    bin2str((unsigned char*)bytes_sha256_computed_bin, (char*)bytes_sha256_computed_str, 32);
    result = strncmp((char*)bytes_sha256, (char*)bytes_sha256_computed_str, 64) == 0;
    free(bytes);
    free(bytes_sha256);

    return result;
}
int download_MaxMind() {
    char* url_ASN;
    char* url_ASN_SHA256; 
    StrMap* sm;
    char username[255];
    char password[255];

    sm = sm_new(5);
    if(!sm)
        return EXIT_FAILURE;
    if(ini_parse(".cred.ini", handler, sm) < 0)
        return EXIT_FAILURE;
    sm_enum(sm, iter, NULL);
    url_ASN = "https://download.maxmind.com/geoip/databases/GeoLite2-ASN/download?suffix=tar.gz";
    url_ASN_SHA256 = "https://download.maxmind.com/geoip/databases/GeoLite2-ASN/download?suffix=tar.gz.sha256";
    sm_get(sm, "MaxMind_username", username, 255);
    sm_get(sm, "MaxMind_password", password, 255);
    if(!download_and_check_SHA256(url_ASN, "data/maxmind.tar.gz", url_ASN_SHA256, username, password))
        return -2;
    sm_delete(sm);

    return EXIT_SUCCESS;
}
