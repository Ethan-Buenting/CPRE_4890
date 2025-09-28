#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// struct sockaddr_in
// {
//     sa_family_t sin_family;
//     in_port_t sin_port;
//     struct in_addr sin_addr;
// };

int main()
{
    struct sockaddr_in serv_addr, cli_addr;
    char message[128];
    int messageLength = sizeof(cli_addr);
    char IP_ADDRESS[16] = "127.0.0.1";

    //File is opened to read the uptime
	FILE *fp = fopen("/proc/uptime", "r");
    if(!fp) {
        perror("Error opening /proc/uptime");
        return 1;
    }
    double uptime;
    if(fscanf(fp, "%lf", &uptime) != 1)
    {
        perror("Error reading uptime");
        fclose(fp);
        return 1;
    }
	fclose(fp);

    //Calculate the uptime of the server and up it and the ip into an address
    int hours = (int)uptime / 3600;
    int minutes = ((int)uptime % 3600 )/ 60;
    int seconds = (int)uptime % 60;
	sprintf(message, "%s\nUPTIME: %d:%d:%d", IP_ADDRESS, hours, minutes, seconds);

    // Step 1: Set up the socket and define the server address struct
    int s = socket(PF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = PF_INET; //AF_INET??
    serv_addr.sin_port = htons(5000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Step 2: Bind the server to a port
    int b = bind(s, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    if(b != 0)
    {
        printf("bind failed\n");
        return 0;
    }
    
    // Step 3: Sets the server up to listen for client connection
    int listen_var = listen(s, 10);

    printf("Listening :)\n");

    while(1)
    {
        //Accepts the socket connection with the client
        int step4 = accept(s, (struct sockaddr *) &cli_addr, &messageLength);
        if(step4 == -1) {
            printf("accept didn't work");
            return -1;
        }

        //Not needed because I didn't write anything from client to server
        
        // int step5 = read(step4, message, 128);
        // if(step5 < 0) {
        //     printf("Server Step 5 failed\n");
        //     return 0;
        // } else {
        //     printf("Hope work");
        // }

        //Writes the message to the socket
        int step6 = write(step4, message, 128);

        //Closes socket connection with client
        int step7 = close(step4);
        printf("message sent\n");
    }

    close(s);
    return 0;
}