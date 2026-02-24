#include "../include/download.h"
#include "../include/read_csv.h"
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <stdio.h>
#include <sys/socket.h>

#define MAX_PACKET_SIZE 65535

static int check_ipv4_private(uint32_t ip) {
    if((ip & 0xFF000000) == 0xA000000)
        return 1;
    if(ip >= 0xAC100000 && ip <= 0xAC1FFFFF)
        return 1;
    if(ip >= 0xC0A80000 && ip <= 0xC0A8FFFF)
        return 1;
    return 0;
}

void run(IPTrie *root) {
    int packet_socket;
    ssize_t len;
    char buffer[MAX_PACKET_SIZE + 1];
    char src_str[INET_ADDRSTRLEN], dst_str[INET_ADDRSTRLEN];
    struct iphdr *ip;
    struct tcphdr *tcp;
    PacketInfo info_src = {0};
    PacketInfo info_dst = {0};
    struct in_addr t;
    int i = 0;

    packet_socket = socket(AF_INET, SOCK_RAW, 6);
    if(packet_socket == -1)
        exit(EXIT_FAILURE);
    while(i < 50) {
        len = recv(packet_socket, buffer, sizeof(buffer), 0);
        // Get IP heaer
        ip = (struct iphdr *)(buffer);
        // Get TCP header
        tcp =
            (struct tcphdr *)(buffer +
                              ip->ihl * 4); // IHL is the size of the IP header
                                            // in 32 bits word (so in 4 bytes)
        // Retrieve ip address in string format
        if(!inet_ntop(AF_INET, &ip->saddr, src_str, INET_ADDRSTRLEN))
            perror("ERROR:");
        if(!inet_ntop(AF_INET, &ip->daddr, dst_str, INET_ADDRSTRLEN))
            perror("ERROR:");
        // Get the ASN names
        if(check_ipv4_private(ntohl(ip->saddr)))
            strcpy(info_src.as_organization, "PRIVATE ADDRESS");
        else
            ip_trie_find_lpm_packet_info(root, ntohl(ip->saddr), &info_src);
        if(check_ipv4_private(ntohl(ip->daddr)))
            strcpy(info_dst.as_organization, "PRIVATE ADDRESS");
        else
            ip_trie_find_lpm_packet_info(root, ntohl(ip->daddr), &info_dst);

        printf("%-15s(%-5d) -> %-15s(%-5d)\n", src_str, ntohs(tcp->source),
               dst_str, ntohs(tcp->dest));
        printf("%-25s %-25s\n", info_src.as_organization,
               info_dst.as_organization);
        printf("%-25s %-25s\n", info_src.continent, info_dst.continent);
        printf("%-25s %-25s\n", info_src.country, info_dst.country);
        printf("%-25s %-25s\n", info_src.city, info_dst.city);
        i++;
    }
}

void debug_search_address(IPTrie *root, char *addr_str) {
    uint32_t addr;
    char src_str[INET_ADDRSTRLEN];
    inet_pton(AF_INET, addr_str, &addr);
    PacketInfo info_src;
    ip_trie_find_lpm_packet_info(root, ntohl(addr), &info_src);
    printf("MMh\n");
}

int main() {
    // int result = download_MaxMind();
    printf("Loading data\n");
    IPTrie *root;
    root = read_csv_MaxMind(
        "./data/GeoLite2-ASN-CSV_20260203/GeoLite2-ASN-Blocks-IPv4.csv",
        "./data/GeoLite2-City-CSV_20260213/GeoLite2-City-Locations-en.csv",
        "./data/GeoLite2-City-CSV_20260213/GeoLite2-City-Blocks-IPv4.csv");

    printf("Running program\n");
    // debug_search_address(root, "162.159.128.0");
    run(root);
    ip_trie_free(root, free);
    return 0;
}
