#include "../../include/utils/ip_trie.h"

IPTrie *ip_trie_alloc() {
    IPTrie *node;

    node = malloc(sizeof(struct ip_trie_node));
    if(!node)
        return NULL;
    node->left = NULL;
    node->right = NULL;
    node->data = NULL;

    return node;
}
void ip_trie_free(IPTrie *root, void (*f)(void *)) {
    if(!root)
        return;
    ip_trie_free(root->right, f);
    ip_trie_free(root->left, f);
    if(root->data)
        f(root->data);
    free(root);
}
int ip_trie_insert(IPTrie **root, uint32_t addr, uint8_t len, void *data) {
    uint32_t mask;
    IPTrie *next;

    if(len > 32)
        len = 32;
    if(!*root)
        *root = ip_trie_alloc();
    if(!*root)
        return EXIT_FAILURE;
    next = *root;
    mask = 0x80000000;
    for(uint8_t i = 0; i < len; i++) {
        if(addr & mask) {
            if(!next->right) {
                next->right = ip_trie_alloc();
                if(!next->right)
                    return EXIT_FAILURE;
            }
            next = next->right;
        } else {
            if(!next->left) {
                next->left = ip_trie_alloc();
                if(!next->left)
                    return EXIT_FAILURE;
            }
            next = next->left;
        }
        mask >>= 1;
    }
    next->data = data;

    return EXIT_SUCCESS;
}
IPTrie *ip_trie_find(IPTrie *root, uint32_t addr, uint8_t len) {
    IPTrie *node;
    uint32_t mask;
    IPTrie *next;

    node = NULL;
    mask = 0x80000000;
    next = root;
    for(size_t i = 0; i < len && next; i++) {
        next = addr & mask ? next->right : next->left;
        if(next && next->data)
            node = next;
        mask >>= 1;
    }
    return node;
}
IPTrie *ip_trie_find_lpm(IPTrie *root, uint32_t addr) {
    return ip_trie_find(root, addr, 32);
}

void ip_trie_find_lpm_packet_info(IPTrie *root, uint32_t addr,
                                  PacketInfo *packet_info) {
    IPTrie *node;
    uint32_t mask;
    IPTrie *next;
    PacketInfo *tmp;
    PacketInfo *last_as;
    PacketInfo *last_localisation;

    node = NULL;
    mask = 0x80000000;
    next = root;
    tmp = NULL;
    last_as = NULL;
    last_localisation = NULL;
    memset(packet_info, 0, sizeof(PacketInfo));
    while(next) {
        next = addr & mask ? next->right : next->left;
        if(next && next->data) {
            tmp = (PacketInfo *)(next->data);
            if(tmp->as_number != 0 && tmp->as_organization[0])
                last_as = tmp;
            if(tmp->country[0] != 0 || tmp->city[0] != 0)
                last_localisation = tmp;
        }
        mask >>= 1;
    }

    if(last_as) {
        packet_info->as_number = last_as->as_number;
        strcpy(packet_info->as_organization, last_as->as_organization);
    }
    if(last_localisation) {
        strcpy(packet_info->continent, last_localisation->continent);
        strcpy(packet_info->country, last_localisation->country);
        strcpy(packet_info->city, last_localisation->city);
    }
}
