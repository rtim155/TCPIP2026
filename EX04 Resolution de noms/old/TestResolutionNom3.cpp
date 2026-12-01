#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main(void)
{
    struct addrinfo hints;
    struct addrinfo *result;

    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    int status = getaddrinfo(
        "vanstap2",
        "8080",
        &hints,
        &result
    );

    if (status != 0) {
        fprintf(stderr,
                "Erreur getaddrinfo : %s\n",
                gai_strerror(status));
        return EXIT_FAILURE;
    }

    struct sockaddr_in *adresse =
        (struct sockaddr_in *) result->ai_addr;

    char adresse_ip[INET_ADDRSTRLEN];

    if (inet_ntop(AF_INET,
                  &adresse->sin_addr,
                  adresse_ip,
                  sizeof(adresse_ip)) == NULL) {
        perror("inet_ntop");
        freeaddrinfo(result);
        return EXIT_FAILURE;
    }

    printf("Adresse IP : %s\n", adresse_ip);
    printf("Port : %u\n", ntohs(adresse->sin_port));

    freeaddrinfo(result);

    return EXIT_SUCCESS;
}


A
