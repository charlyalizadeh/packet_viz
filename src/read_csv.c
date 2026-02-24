#include "../include/read_csv.h"

void extract_ip_addr(char *ip_str, uint32_t *addr, uint8_t *prefix) {
    inet_pton(AF_INET, strtok(ip_str, "/"), addr);
    *prefix = atoi(strtok(NULL, "/"));
}
int ip_trie_find_insert_or_update_localisation(IPTrie **root, uint32_t addr,
                                               uint8_t len,
                                               PacketInfo *packet_info) {
    uint32_t mask;
    IPTrie *next;
    int depth_selected = 0, depth = 0;

    if(len > 32)
        len = 32;
    if(!*root)
        return ip_trie_insert(root, addr, len, packet_info);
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
    if(next->data) {
        // Is it kinda shady ? We copy the ASN data to packet_info and then put
        // it in next->data Then we free the old data
        PacketInfo *tmp = (PacketInfo *)(next->data);
        packet_info->as_number = tmp->as_number;
        strcpy(packet_info->as_organization, tmp->as_organization);
        next->data = packet_info;
        free(tmp);
    } else
        next->data = packet_info;

    return EXIT_SUCCESS;
}

int insert_from_line_ASN_func(void *dst, char **line_parsed, size_t width,
                              size_t i, void *arg) {
    if(!dst)
        return EXIT_FAILURE;
    if(i == 0)
        return EXIT_SUCCESS;

    IPTrie **root;
    uint32_t addr;
    uint8_t prefix;
    PacketInfo *packet_info;

    root = (IPTrie **)(dst);
    extract_ip_addr(line_parsed[0], &addr, &prefix);
    addr = ntohl(addr);
    packet_info = ecalloc(1, sizeof(PacketInfo));
    packet_info->as_number = atoi(line_parsed[1]);
    strncpy(packet_info->as_organization, line_parsed[2],
            PACKETINFO_MAX_STR_SIZE);
    ip_trie_insert(root, addr, prefix, packet_info);

    return EXIT_SUCCESS;
}
int insert_from_line_City_StrMap_func(void *dst, char **line_parsed,
                                      size_t width, size_t i, void *arg) {
    if(!dst)
        return EXIT_FAILURE;
    if(i == 0)
        return EXIT_SUCCESS;

    char buffer[GEOMAP_VAL_SIZE];
    char out_buffer[GEOMAP_VAL_SIZE];
    StrMap *geoname_map;

    memset(buffer, 0, GEOMAP_VAL_SIZE);
    memset(out_buffer, 0, GEOMAP_VAL_SIZE);
    geoname_map = (StrMap *)(dst);
    snprintf(buffer, GEOMAP_VAL_SIZE, "%s,%s,%s", line_parsed[3],
             line_parsed[5], line_parsed[7]);
    if(!sm_put(geoname_map, line_parsed[0], buffer))
        return EXIT_FAILURE;
    sm_get(geoname_map, line_parsed[0], out_buffer, GEOMAP_VAL_SIZE);

    return EXIT_SUCCESS;
}
int insert_localisation_from_geocode(StrMap *geoname_map,
                                     const char *geoname_id,
                                     PacketInfo *packet_info) {
    char packet_info_str[GEOMAP_VAL_SIZE];
    char *token;
    size_t nread;

    memset(packet_info_str, '\0', GEOMAP_VAL_SIZE);
    if(sm_get(geoname_map, geoname_id, packet_info_str, GEOMAP_VAL_SIZE) == 0)
        return EXIT_FAILURE;
    // I don't add the null terminator because PacketInfo is allocated with
    // calloc so the null terminator should already be set
    token = strtok(packet_info_str, ",");
    if(token)
        strncpy(packet_info->continent, token, strlen(token));
    token = strtok(NULL, ",");
    if(token)
        strncpy(packet_info->country, token, strlen(token));
    token = strtok(NULL, ",");
    if(token)
        strncpy(packet_info->city, token, strlen(token));

    return EXIT_SUCCESS;
}
int insert_from_line_City_IPTrie_func(void *dst, char **line_parsed,
                                      size_t width, size_t i, void *arg) {
    if(!dst || !arg)
        return EXIT_FAILURE;
    if(i == 0)
        return EXIT_SUCCESS;

    IPTrie **root;
    uint32_t addr;
    uint8_t prefix;
    StrMap *geoname_map;
    size_t free_i;
    char *geoname_id;
    PacketInfo *packet_info;

    root = (IPTrie **)(dst);
    geoname_map = (StrMap *)(arg);
    extract_ip_addr(line_parsed[0], &addr, &prefix);
    geoname_id = line_parsed[1][0] ? line_parsed[1] : line_parsed[2];
    packet_info = emalloc(sizeof(PacketInfo));
    insert_localisation_from_geocode(geoname_map, geoname_id, packet_info);
    ip_trie_find_insert_or_update_localisation(root, ntohl(addr), prefix,
                                               packet_info);
    // No need to free packet_info, `ip_trie_find_insert_or_update_localisation`
    // handles it

    return EXIT_SUCCESS;
}

IPTrie *read_csv_MaxMind_ASN(const char *path) {
    IPTrie *root;

    root = NULL;
    if(csv_parse_file(&root, path, ',', &insert_from_line_ASN_func, NULL) ==
       EXIT_FAILURE)
        return NULL;

    return root;
}
StrMap *read_csv_MaxMind_City(const char *path) {
    StrMap *geoname_map;

    geoname_map = sm_new(82000); // the csv at the time of writing has 81201
                                 // entries, rounded to 82000
    if(!geoname_map)
        return NULL;
    if(csv_parse_file(geoname_map, path, ',',
                      &insert_from_line_City_StrMap_func, NULL) == EXIT_FAILURE)
        return NULL;

    return geoname_map;
}
IPTrie *read_csv_MaxMind(const char *path_ASN, const char *path_city_geoname,
                         const char *path_city_localisation) {
    StrMap *geoname_map;
    IPTrie *root;

    root = read_csv_MaxMind_ASN(path_ASN);
    geoname_map = read_csv_MaxMind_City(path_city_geoname);
    if(csv_parse_file(&root, path_city_localisation, ',',
                      &insert_from_line_City_IPTrie_func,
                      geoname_map) == EXIT_FAILURE)
        return NULL;
    sm_delete(geoname_map);

    return root;
}
