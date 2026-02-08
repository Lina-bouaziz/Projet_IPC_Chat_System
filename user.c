/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */
#include "user.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>

/** accepter une connection TCP depuis la socket d'écoute sl et retourner un
 * pointeur vers un struct user, dynamiquement alloué et convenablement
 * initialisé */
struct user *user_accept(int sl)
{       
        //allouer la struct user
	struct user *user = malloc(sizeof(struct user));
	//allocation pour stocker l'adresse du client 
        user->address = malloc(sizeof(struct sockaddr_in));
          if (!user->address) {
            perror("malloc sockaddr");
            exit(2);
               }
               
      user->addr_len = sizeof(struct sockaddr_in);
     //accepter la connexion
      user->sock = accept(sl, user->address, &user->addr_len);
      if (user->sock < 0) {
        perror("accept");
        exit(2);
        }

      return user;
}


void user_free(struct user *user)
{
   close(user->sock); 
   //Libérer la mémoire allouée pour address
   free(user->address);
   free(user);
}
