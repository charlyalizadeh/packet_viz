#include "../include/download.h"

/* UTILITIES */
static int handler(void *user, const char *section, const char *name,
                   const char *value) {
    if(!user || !section || !name || !value)
        return EXIT_SUCCESS;

    StrMap *sm;
    char key[255]; // Should be enough

    sm = (StrMap *)user;
    if(snprintf(key, sizeof(key), "%s_%s", section, name) < 0)
        return EXIT_FAILURE;
    if(sm_put(sm, key, value) == 0)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
static void iter(const char *key, const char *value, const void *obj) {
    printf("%s: %s\n", key, value);
}
static int bin2str(const unsigned char *bin, char *str, size_t len) {
    for(size_t i = 0; i < len; i++) {
        if(sprintf(&str[i * 2], "%.2x", bin[i]) < 0)
            return EXIT_FAILURE;
    }
    str[len * 2] = '\0';

    return EXIT_SUCCESS;
}
static int check_SHA256_file(const char *file, const char *file_SHA256) {
    uint8_t *bytes;
    uint8_t *bytes_SHA256;
    long bytes_len;
    long bytes_SHA256_len;
    uint8_t bytes_SHA256_computed_bin[32];
    char bytes_SHA256_computed_str[64];
    int check_result;

    bytes = read_bytes(file, &bytes_len);
    bytes_SHA256 = read_bytes(file_SHA256, &bytes_SHA256_len);
    SHA256(bytes, bytes_len, (unsigned char *)bytes_SHA256_computed_bin);
    bin2str(bytes_SHA256_computed_bin, bytes_SHA256_computed_str, 32);
    check_result = strncmp((char *)bytes_SHA256,
                           (char *)bytes_SHA256_computed_str, 64) == 0;
    free(bytes);
    free(bytes_SHA256);

    return check_result;
}

/* DOWNLOAD */
int download_file(const char *url, const char *out, const char *username,
                  const char *password) {
    CURL *curl;
    FILE *file;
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
int download_and_check_SHA256(const char *url, const char *out,
                              const char *url_SHA256, const char *username,
                              const char *password) {
    CURLcode curl_code, curl_code_SHA256;
    int check_result;

    curl_code = download_file(url, out, username, password);
    if(curl_code != 0)
        return curl_code;
    curl_code_SHA256 =
        download_file(url_SHA256, "temp.sha256", username, password);
    if(curl_code_SHA256 != 0)
        return EXIT_FAILURE;
    check_result = check_SHA256_file(out, "temp.sha256");
    remove("temp.sha256");

    if(check_result == 0)
        return EXIT_SUCCESS;
    else
        return EXIT_FAILURE;
}
int download_MaxMind() {
    char *url_ASN;
    char *url_ASN_SHA256;
    char *url_City;
    char *url_City_SHA256;
    char *url_Country;
    char *url_Country_SHA256;
    StrMap *sm;
    char username[255];
    char password[255];

    sm = sm_new(5);
    if(!sm)
        return EXIT_FAILURE;
    if(ini_parse(".cred.ini", handler, sm) < 0)
        return EXIT_FAILURE;
    sm_get(sm, "MaxMind_username", username, 255);
    sm_get(sm, "MaxMind_password", password, 255);

    url_ASN = "https://download.maxmind.com/geoip/databases/GeoLite2-ASN-CSV/"
              "download?suffix=zip";
    url_ASN_SHA256 = "https://download.maxmind.com/geoip/databases/"
                     "GeoLite2-ASN-CSV/download?suffix=zip.SHA256";
    url_City = "https://download.maxmind.com/geoip/databases/GeoLite2-City-CSV/"
               "download?suffix=zip";
    url_City_SHA256 = "https://download.maxmind.com/geoip/databases/"
                      "GeoLite2-City-CSV/download?suffix=zip.SHA256";
    url_Country = "https://download.maxmind.com/geoip/databases/"
                  "GeoLite2-Country-CSV/download?suffix=zip";
    url_Country_SHA256 = "https://download.maxmind.com/geoip/databases/"
                         "GeoLite2-Country-CSV/download?suffix=zip.SHA256";

    if(download_and_check_SHA256(url_ASN, "data/maxmind_ASN.zip",
                                 url_ASN_SHA256, username, password) != 0)
        return EXIT_FAILURE;
    if(download_and_check_SHA256(url_City, "data/maxmind_city.zip",
                                 url_City_SHA256, username, password) != 0)
        return EXIT_FAILURE;
    if(download_and_check_SHA256(url_Country, "data/maxmind_country.zip",
                                 url_Country_SHA256, username, password) != 0)
        return EXIT_FAILURE;
    sm_delete(sm);
    unzip("data/maxmind_ASN.zip", "data");
    unzip("data/maxmind_city.zip", "data");
    unzip("data/maxmind_country.zip", "data");

    return EXIT_SUCCESS;
}
