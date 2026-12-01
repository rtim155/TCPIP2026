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
    struct addrinfo *current;

    memset(&hints, 0, sizeof(hints));

    /*
     * AF_UNSPEC : accepte IPv4 et IPv6.
     * SOCK_STREAM : recherche une adresse utilisable avec TCP.
     */
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo("localhost", NULL, &hints, &result);

    if (status != 0) {
        fprintf(stderr,
                "Erreur getaddrinfo : %s\n",
                gai_strerror(status));
        return EXIT_FAILURE;
    }

    for (current = result;
         current != NULL;
         current = current->ai_next) {

        char adresse[INET6_ADDRSTRLEN];
        void *adresse_binaire;

        if (current->ai_family == AF_INET) {
            struct sockaddr_in *ipv4 =
                (struct sockaddr_in *) current->ai_addr;

            adresse_binaire = &ipv4->sin_addr;

            printf("IPv4 : ");
        }
        else if (current->ai_family == AF_INET6) {
            struct sockaddr_in6 *ipv6 =
                (struct sockaddr_in6 *) current->ai_addr;

            adresse_binaire = &ipv6->sin6_addr;

            printf("IPv6 : ");
        }
        else {
            continue;
        }

        if (inet_ntop(current->ai_family,
                      adresse_binaire,
                      adresse,
                      sizeof(adresse)) == NULL) {
            perror("inet_ntop");
            continue;
        }

        printf("%s\n", adresse);
    }

    freeaddrinfo(result);

    return EXIT_SUCCESS;
}
