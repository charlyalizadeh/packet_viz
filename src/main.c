#include <sys/socket.h>
#include <linux/if_packet.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <stdio.h>
#include "../include/download.h"

#define MAX_PACKET_SIZE 65535


void run() {
    int packet_socket;
    ssize_t len;
    char buffer[MAX_PACKET_SIZE + 1];
    char src_str[INET_ADDRSTRLEN], dst_str[INET_ADDRSTRLEN];
    struct iphdr* ip;
    struct tcphdr* tcp;

    packet_socket = socket(AF_INET, SOCK_RAW, 6);
    if(packet_socket == -1) {
        perror("ERROR socket: ");
    }
    while(1) {
        len = recv(packet_socket, buffer, sizeof(buffer), 0);
        // Get IP heaer
        ip = (struct iphdr*)(buffer);
        // Get TCP header
        tcp = (struct tcphdr*)(buffer + ip->ihl * 4); // IHL is the size of the IP header in 32 bits word (so in 4 bytes)
        if(!inet_ntop(AF_INET, &ip->saddr, src_str, INET_ADDRSTRLEN)) {
            perror("ERROR:");
        }
        if(!inet_ntop(AF_INET, &ip->daddr, dst_str, INET_ADDRSTRLEN)) {
            perror("ERROR:");
        }
        printf("Received packet %s(%d) -> %s(%d)\n", src_str, ntohs(tcp->source), dst_str, ntohs(tcp->dest));
    }
}

int main() {
    int result = download_MaxMind();
    printf("%d\n", result);
    //run();
}
