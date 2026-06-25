#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <sys/socket.h>

int main()
{
    int sock_raw;
    struct sockaddr saddr;
    socklen_t saddr_size;

    unsigned char *buffer = (unsigned char *)malloc(65536);

    sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_UDP);

    if (sock_raw < 0)
    {
        perror("Socket Error");
        return 1;
    }

    printf("ROLL_NO=323506402225\n");
    printf("ASSIGNED_PROTOCOL=UDP\n\n");

    int packet_no = 0;

    while (packet_no < 20)
    {
        saddr_size = sizeof(saddr);

        int data_size = recvfrom(
            sock_raw,
            buffer,
            65536,
            0,
            &saddr,
            &saddr_size);

        if (data_size < 0)
        {
            perror("Recv Error");
            return 1;
        }

        struct iphdr *iph =
            (struct iphdr *)buffer;

        if (iph->protocol == 17)
        {
            struct sockaddr_in src, dst;

            memset(&src, 0, sizeof(src));
            src.sin_addr.s_addr = iph->saddr;

            memset(&dst, 0, sizeof(dst));
            dst.sin_addr.s_addr = iph->daddr;

            unsigned short iphdrlen =
                iph->ihl * 4;

            struct udphdr *udph =
                (struct udphdr *)(buffer + iphdrlen);

            packet_no++;

            printf("PACKET_NO=%d\n", packet_no);

            printf(
                "SRC_IP=%s\n",
                inet_ntoa(src.sin_addr));

            printf(
                "DST_IP=%s\n",
                inet_ntoa(dst.sin_addr));

            printf("PROTOCOL=UDP\n");
            printf("PROTOCOL_NO=%d\n",
                   iph->protocol);

            printf("TTL=%d\n",
                   iph->ttl);

            printf("PACKET_SIZE=%d\n",
                   data_size);

            printf("SRC_PORT=%d\n",
                   ntohs(udph->source));

            printf("DST_PORT=%d\n",
                   ntohs(udph->dest));

            printf("IP_VERSION=%d\n",
                   iph->version);

            printf("-----------------------\n");
        }
    }

    close(sock_raw);

    return 0;
}

