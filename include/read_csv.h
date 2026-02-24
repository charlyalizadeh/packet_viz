#ifndef PACKETVIZ_READCSV_H
#define PACKETVIZ_READCSV_H

#include "../lib/strmap.h"
#include "utils/csv_parser.h"
#include "utils/ip_trie.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>

#define GEOMAP_VAL_SIZE (3 * PACKETINFO_MAX_STR_SIZE + 3)

int ip_trie_find_insert_or_update_localisation(IPTrie **root, uint32_t addr,
                                               uint8_t len,
                                               PacketInfo *packet_info);
PacketInfo *ip_trie_find_packet_info(IPTrie **root, uint32_t addr, uint8_t len);

int insert_from_line_ASN_func(void *dst, char **line_parsed, size_t width,
                              size_t i, void *arg);
int insert_from_line_City_StrMap_func(void *dst, char **line_parsed,
                                      size_t width, size_t i, void *arg);
int insert_localisation_from_geocode(StrMap *geoname_map,
                                     const char *geoname_id,
                                     PacketInfo *packet_info);
int insert_from_line_City_IPTrie_func(void *dst, char **line_parsed,
                                      size_t width, size_t i, void *arg);

IPTrie *read_csv_MaxMind_ASN(const char *path);
StrMap *read_csv_MaxMin_City_strmap(const char *path);
IPTrie *read_csv_MaxMind(const char *path_ASN, const char *path_city_geoname,
                         const char *path_city_localisation);

#endif
