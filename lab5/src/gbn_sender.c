#include "pkt_utils.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>

#define WINDOW_SIZE 3
#define TOTAL_PACKETS 13

/* Sends the 26 bytes of the alphabet over the socket described by sockfd to
 * dest. Also, introduces bit error at the rate of ber. */
void gbn_send_alphabet_to(int sockfd, struct sockaddr_in dest, double ber) {
    printf("\n---------Beginning subroutine---------\n");

    packet_t packet[TOTAL_PACKETS], sendPacket, response;
    int acknowledged = 0, next = 0, numbSent = 0;
    char alphabet[13][2] = {
        {'A', 'B'},
        {'C', 'D'},
        {'E', 'F'},
        {'G', 'H'},
        {'I', 'J'},
        {'K', 'L'},
        {'M', 'N'},
        {'O', 'P'},
        {'Q', 'R'},
        {'S', 'T'},
        {'U', 'V'},
        {'W', 'X'},
        {'Y', 'Z'}
    };

    for(int i = 0; i < TOTAL_PACKETS; i++) {
        pkt_build(&packet[i], PKT_TYPE_DATA, alphabet[i], i);
        printf("Building packet: ");
        pkt_print(&packet[i]);
    }

    while(acknowledged < TOTAL_PACKETS) {
        while (next < acknowledged + WINDOW_SIZE && next < TOTAL_PACKETS) {
            sendPacket = packet[next];
            introduce_bit_error(sendPacket.bytes, PKT_SIZE, ber);
            sendto(sockfd, sendPacket.bytes, PKT_SIZE, 0, (struct sockaddr *)&dest, sizeof(dest));
            numbSent++;
            printf("Sent packet: ");
            pkt_print(&sendPacket);
            next++;
        }

        recvfrom(sockfd, response.bytes, PKT_SIZE, 0, NULL, NULL);
        response = pkt_ntoh(response);
        printf("recieved response");
        pkt_print(&response);

        if(response.type == PKT_TYPE_ACK) {
            printf("ACK(%d)\n", response.sequence_number);
            acknowledged = response.sequence_number;
        } else {
            printf("NAK(%d)\n", acknowledged);
            next = acknowledged;
        }
    }

    printf("Attemps: %d\n", numbSent);
    printf("All done\n");
}