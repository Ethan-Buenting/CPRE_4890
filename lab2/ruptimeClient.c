#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    struct sockaddr_in serv_addr, cli_addr;
    char SERVER_IP[16] = "127.0.0.1";
    char message[128];

    //Set up the socket and define the address struct
    int step1 = socket(PF_INET, SOCK_STREAM, 0);

    cli_addr.sin_family = PF_INET;
    cli_addr.sin_port = htons(5000);
    cli_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    //Connect the client with the server
    int step2 = connect(step1, (struct sockaddr *) &cli_addr, sizeof(cli_addr));
    if(step2 != 0)
    {
        return 0;
    }

    //read the message sent by the server and print
    read(step1, message, 128);
    printf("\n%s\n", message);

    //close client's connection to the server
    close(step1);
    return 0;
}