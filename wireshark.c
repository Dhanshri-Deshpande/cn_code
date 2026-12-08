
#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

struct ethernet
{
    unsigned char dest[6], src[6];
    unsigned short type;
};

struct ip
{
    unsigned char vhl, tos;
    unsigned short len, id, off;
    unsigned char ttl, protocol;
    unsigned short checksum;
    unsigned int src, dest;
};

struct tcp
{
    unsigned short sport, dport;
    unsigned int seq, ack;
};

struct udp
{
    unsigned short sport, dport, len, checksum;
};

int main()
{
    FILE *fp;
    unsigned char packet[65536];
    uint32_t global[6];
    uint32_t ts_sec, ts_usec, caplen, len;
    struct ethernet *eth;
    struct ip *ip;
    struct tcp *tcp;
    struct udp *udp;
    unsigned int offset;

    fp = fopen("capture.pcap", "rb");

    if(fp == NULL)
    {
        printf("Cannot open file\n");
        return 1;
    }

    fread(global, 4, 6, fp);

    printf("PACKET ANALYSIS\n");

    while(fread(&ts_sec, 4, 1, fp) == 1)
    {
        fread(&ts_usec, 4, 1, fp);
        fread(&caplen, 4, 1, fp);
        fread(&len, 4, 1, fp);

        if(caplen > sizeof(packet))
            break;

        if(fread(packet, 1, caplen, fp) != caplen)
            break;

        if(caplen < 14)
            continue;

        eth = (struct ethernet *)packet;

        printf("\n--- ETHERNET HEADER ---\n");

        printf("Source MAC: ");
        for(int i = 0; i < 6; i++)
            printf("%02X ", eth->src[i]);

        printf("\nDestination MAC: ");
        for(int i = 0; i < 6; i++)
            printf("%02X ", eth->dest[i]);

        printf("\nType: %04X\n", ntohs(eth->type));

        if(ntohs(eth->type) != 0x0800)
            continue;

        if(caplen < 34)
            continue;

        ip = (struct ip *)(packet + 14);

        offset = 14 + (ip->vhl & 15) * 4;

        printf("\n--- IP HEADER ---\n");
        printf("Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->src));
        printf("Destination IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->dest));
        printf("TTL: %d\n", ip->ttl);
        printf("Protocol: %d\n", ip->protocol);
        printf("IP Length: %d\n", ntohs(ip->len));

        if((ip->vhl >> 4) != 4 || offset > caplen)
            continue;

        if(ip->protocol == 6 && caplen >= offset + 20)
        {
            tcp = (struct tcp *)(packet + offset);

            printf("\n--- TCP HEADER ---\n");
            printf("Source Port: %d\n", ntohs(tcp->sport));
            printf("Destination Port: %d\n", ntohs(tcp->dport));
            printf("Sequence Number: %u\n", ntohl(tcp->seq));
            printf("Acknowledgment: %u\n", ntohl(tcp->ack));
        }
        else if(ip->protocol == 17 && caplen >= offset + 8)
        {
            udp = (struct udp *)(packet + offset);

            printf("\n--- UDP HEADER ---\n");
            printf("Source Port: %d\n", ntohs(udp->sport));
            printf("Destination Port: %d\n", ntohs(udp->dport));
            printf("UDP Length: %d\n", ntohs(udp->len));
        }
    }

    fclose(fp);

    return 0;
}
