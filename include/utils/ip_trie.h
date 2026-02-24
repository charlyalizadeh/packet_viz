#ifndef IP_TRIE_H
#define IP_TRIE_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* General IP Trie */
typedef struct ip_trie_node IPTrie;
struct ip_trie_node {
    IPTrie *left;
    IPTrie *right;
    void *data;
};

IPTrie *ip_trie_alloc();
void ip_trie_free(IPTrie *root, void (*f)(void *));
#include <stdio.h>
int ip_trie_insert(IPTrie **root, uint32_t address, uint8_t len, void *data);
IPTrie *ip_trie_find(IPTrie *root, uint32_t address, uint8_t len);
IPTrie *ip_trie_find_lpm(IPTrie *root, uint32_t address);

/* PacketInfo specificity */
#define PACKETINFO_MAX_STR_SIZE 128

typedef struct {
    uint32_t as_number;
    char as_organization[PACKETINFO_MAX_STR_SIZE];
    char continent[PACKETINFO_MAX_STR_SIZE];
    char country[PACKETINFO_MAX_STR_SIZE];
    char city[PACKETINFO_MAX_STR_SIZE];
} PacketInfo;
void ip_trie_find_lpm_packet_info(IPTrie *root, uint32_t address,
                                  PacketInfo *packet_info);

#endif
