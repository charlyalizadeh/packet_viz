#ifndef DOWNLOAD_H
#define DOWNLOAD_H


#include <stdlib.h>
#include <curl/curl.h>
#include <openssl/sha.h>
#include <string.h>
#include "../lib/strmap.h"
#include "../lib/ini.h"


uint8_t* read_bytes(char* path, long* size);
int write_bytes(char* path, uint8_t* buffer, size_t n);
size_t write_bytes_curl(void *ptr, size_t size, size_t nmemb, FILE * stream);

int download_file(char* url, char* out, char* username, char* password);
int download_and_check_SHA256(char* url, char* out, char* url_SHA256, char* username, char* password);
int download_MaxMind();


#endif
