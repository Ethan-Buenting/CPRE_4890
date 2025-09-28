/* udp_forwarder.c
 *
 * Author:
 * Description: Forwards UDP packets from a source to a destination.
 *
 * Usage:
 *   Compile the program:
 *     make
 *   Run it:
 *     ./udp-forwarder <SERVER_IP> <SERVER_PORT> <DESTINATION_IP> <DESTINATION_PORT> <LOSS_RATE>
 *   Loss rate is the number of packets out of 1000 that are dropped.
 *
 * Tips:
 *   Check the man pages for any functions you're unsure of. Parameters,
 *   return values, and sometimes even examples are listed!
 *
 *   Check for errors, and abstract logically separate blocks into separate
 *   functions!
 */


#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>

/* main
 * The main entry point of your program */



int main(int argc, char **argv)
{
    // Good luck! Let you TA know if you have any questions.

    struct sockaddr_in server_addr, client_addr, source_addr;
    char buffer[4096];

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(argv[2]));
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(atoi(argv[4]));
    client_addr.sin_addr.s_addr = inet_addr(argv[3]);

    int lossRate = atoi(argv[5]);

    memset(&source_addr, 0, sizeof(source_addr));

    // Initialize the socket for both the source/server and server/destination connections
    int sockfd = socket(PF_INET, SOCK_DGRAM, 0);
    if(sockfd == -1) {
        printf("sockfd did not initialize\n");
        return -1;
    }

    // Bind the socket to the server IP for the middle of the connection
    int serverBind = bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));
    if(serverBind == -1) {
        printf("Bind failed\n");
        close(sockfd);
        return -1;
    }

    //Initialize the socklen_t for the recvfrom call, the int to simulate packetloss, and the random function
    socklen_t addr_len = sizeof(source_addr);
    srand(time(NULL));
    int lose;

    while(1)
    {
        //set the int to a random value to simulate packet loss
        lose = rand() % 1000;

        // Send data from the server to the client
        // Send must be performed before recvfrom is called
        int clientSend = sendto(sockfd, buffer, 4096, 0, (struct sockaddr *) &client_addr, sizeof(client_addr));
        if(clientSend == -1) {
            printf("sendto failed\n");
            close(sockfd);
            return -1;
        }

        // If the random lose is greater than the lossRate from the program call, drop the packet
        // The server recieves data from the source
        if(lose > lossRate) {
            int serverRecieve = recvfrom(sockfd, buffer, 4096, 0, (struct sockaddr *) &source_addr, &addr_len);
            if(serverRecieve == -1) {
                printf("recvfrom failed: %s\n", strerror(errno));
                close(sockfd);
                return -1;
            }
        }
    }
    
    close(sockfd);
    return 0;
}