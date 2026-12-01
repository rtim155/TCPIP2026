#include <stdio.h>      /* for printf() and fprintf() */
#include <sys/socket.h> /* for recv() and send() */
#include <unistd.h>     /* for close() */
#include "LibSer.h"

#define RCVBUFSIZE 32   /* Size of receive buffer */


void HandleTCPClient(int clntSocket)
{
    char echoBuffer[RCVBUFSIZE];        /* Buffer for echo string */
    int recvMsgSize;                    /* Size of received message */

    /* Receive message from client */
    if ((recvMsgSize = read(clntSocket, echoBuffer, RCVBUFSIZE)) < 0)
        DieWithError("read() failed");

    /* Send received string and receive again until end of transmission */
    while (recvMsgSize > 0)      /* zero indicates end of transmission */
    {
        /* Echo message back to client */
        if (write(clntSocket, echoBuffer, recvMsgSize) != recvMsgSize)
            DieWithError("write() failed");

        printf("Bytes sent : %d\n", recvMsgSize);
        /* See if there is more data to receive */
        if ((recvMsgSize = read(clntSocket, echoBuffer, RCVBUFSIZE)) < 0)
            DieWithError("read() failed");
    }

    close(clntSocket);    /* Close client socket */
    printf("client ended\n") ;
}
