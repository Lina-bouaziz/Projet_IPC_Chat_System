/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */
#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <poll.h>
#include "buffer/buffer.h"
#include "utils.h"

#define PORT_FREESCORD 4321

/** se connecter au serveur TCP d'adresse donnée en argument sous forme de
 * chaîne de caractère et au port donné en argument
 * retourne le descripteur de fichier de la socket obtenue ou -1 en cas
 * d'erreur. */
int connect_serveur_tcp(char *adresse, uint16_t port);

int main(int argc, char *argv[])
{
       if (argc != 2) {
            perror("npmbre d'args  invalide");
            exit(2);
    }

      
       //on demande la connexion 
           int cst = connect_serveur_tcp(argv[1], PORT_FREESCORD);
              if (cst < 0) {
               exit(2);
                   }
                   
            int f1=0;  //stdin entree
            int f2=cst; // socket 
            
            struct pollfd fds[2] = {
               { .fd = f1, .events = POLLIN },     
               { .fd = f2, .events = POLLIN }   
                                  };
    
    
           char buf[2048]; //pour les echanges
           ssize_t n;
           int nb_ouverts =2;
           
    
          while(nb_ouverts > 0 && poll(fds, 2, -1) >0){
             //si l'utilisateur tape quelque chosze
                 if (fds[0].revents & (POLLIN | POLLHUP)) {      
             //lit depuis le terminal les messages entrer par l'utilisateur 
                 if((n = read(f1, buf, sizeof(buf))) == 0) {
                   printf("tube1 fermé en ecriture\n");
                   close(f1);
                   nb_ouverts--;
                   }else{
               // Envoi au serveur les octest lus 
                  if (write(cst, buf, n) < 0) {
                  perror("write");
                  break;
                                     }
                        }

                                                           }

         // Si le serveur a envoyé quelque chose
                 if (fds[1].revents & (POLLIN | POLLHUP)) {
          // le serveur repond au client , donc lit la reponse 
                  if((n = read(f2, buf, sizeof(buf))) == 0) {
                   printf("serveur déconnecter\n");
                   close(f2);
                   nb_ouverts--;
                    }else{
               // on affiche la réponse du serveur
                    if (write(1, buf, n) < 0) {
                    perror("write");
                    break;
                           }
                                        }
                                                         }
           }
    close(cst);
    return 0;
   } 



int connect_serveur_tcp(char *adresse, uint16_t port)
{

// Création de la socket client
  int sock_clt = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_clt  < 0) {
        perror("socket");
        return -1;
    }
//On fait l'innitialisation de l'adresse distante 
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port)
    };

    if (inet_pton(AF_INET, adresse, &addr.sin_addr) != 1) {
        perror("inet_pton");
        return -1;
    }
    
    socklen_t sl = sizeof(addr);
    // demande de la Connexion au serveur
    if (connect(sock_clt, (struct sockaddr *)&addr, sl) < 0) {
        perror("connect");
        return -1;
    }

    return sock_clt;
}
