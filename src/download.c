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
    str[len * 2] = '\0';
}
int check_SHA256_file(char* file, char* file_SHA256) {
    uint8_t* bytes;
    uint8_t* bytes_SHA256;
    long bytes_len;
    long bytes_SHA256_len;
    uint8_t bytes_SHA256_computed_bin[32];
    char bytes_SHA256_computed_str[64];

    bytes = read_bytes(file, &bytes_len);
    bytes_SHA256 = read_bytes(file_SHA256, &bytes_SHA256_len);
    SHA256(bytes, bytes_len, (unsigned char*)bytes_SHA256_computed_bin);
    bin2str((unsigned char*)bytes_SHA256_computed_bin, (char*)bytes_SHA256_computed_str, 32);

    free(bytes);
    free(bytes_SHA256);

    return strncmp((char*)bytes_SHA256, (char*)bytes_SHA256_computed_str, 64) == 0;
}


/* DOWNLOAD */
int download_file(char* url, char* out, char* username, char* password) {
    CURL* curl;
    FILE* file;
    CURLcode curl_code;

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
    curl_code = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    fclose(file);

    return curl_code;
}
int download_and_check_SHA256(char* url, char* out, char* url_SHA256, char* username, char* password) {
    CURLcode curl_code, curl_code_SHA256;
    int check_result;

    curl_code = download_file(url, out, username, password);
    if(curl_code != 0)
        return curl_code;
    curl_code_SHA256 = download_file(url_SHA256, "temp.sha256", username, password);
    if(curl_code_SHA256 != 0)
        return EXIT_FAILURE;
    check_result = check_SHA256_file(out, "temp.sha256");
    remove("temp.SHA256");
    
    if(check_result == 0)
        return EXIT_SUCCESS;
    else
        return EXIT_FAILURE;
}
int download_MaxMind() {
    char* url_ASN;
    char* url_ASN_SHA256; 
    char* url_City;
    char* url_City_SHA256;
    char* url_Country;
    char* url_Country_SHA256;
    StrMap* sm;
    char username[255];
    char password[255];

    sm = sm_new(5);
    if(!sm)
        return EXIT_FAILURE;
    if(ini_parse(".cred.ini", handler, sm) < 0)
        return EXIT_FAILURE;
    sm_get(sm, "MaxMind_username", username, 255);
    sm_get(sm, "MaxMind_password", password, 255);

    url_ASN = "https://download.maxmind.com/geoip/databases/GeoLite2-ASN-CSV/download?suffix=zip";
    url_ASN_SHA256 = "https://download.maxmind.com/geoip/databases/GeoLite2-ASN-CSV/download?suffix=zip.SHA256";
    url_City = "https://download.maxmind.com/geoip/databases/GeoLite2-City-CSV/download?suffix=zip";
    url_City_SHA256 = "https://download.maxmind.com/geoip/databases/GeoLite2-City-CSV/download?suffix=zip.SHA256";
    url_Country = "https://download.maxmind.com/geoip/databases/GeoLite2-Country-CSV/download?suffix=zip";
    url_Country_SHA256 = "https://download.maxmind.com/geoip/databases/GeoLite2-Country-CSV/download?suffix=zip.SHA256";

    if(download_and_check_SHA256(url_ASN, "data/maxmind_ASN.zip", url_ASN_SHA256, username, password) != 0)
        return -2;
    if(download_and_check_SHA256(url_City, "data/maxmind_city.zip", url_City_SHA256, username, password) != 0)
        return -2;
    if(download_and_check_SHA256(url_Country, "data/maxmind_country.zip", url_Country_SHA256, username, password) != 0)
        return -2;
    sm_delete(sm);

    return EXIT_SUCCESS;
}
