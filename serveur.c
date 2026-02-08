/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */

#include <unistd.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list/list.h"
#include "user.h"

#define PORT_FREESCORD 4321

/** Gérer toutes les communications avec le client renseigné dans
 * user, qui doit être l'adresse d'une struct user */
void *handle_client(void *user);
/** Créer et configurer une socket d'écoute sur le port donné en argument
 * retourne le descripteur de cette socket, ou -1 en cas d'erreur */
int create_listening_sock(uint16_t port);
void *repeteur(void *arg);




 int tube[2];
 struct list *users;
 
 int main(int argc, char *argv[])
{
    //creation d'une socket d'ecoute 
    int sock_ecoute = create_listening_sock(PORT_FREESCORD);
    
       if (pipe(tube) < 0) {
           perror("pipe");
           exit(1);
                        }
                        
       users = list_create();
       pthread_t  th_rpt;
    
    
       if (pthread_create(&th_rpt, NULL, repeteur, NULL) != 0) {
           perror("pthread_create repeteur");
           exit(1);
                    }
       pthread_t th_clt;
           while (1) {
             //accepte un nv client 
             struct user *user = user_accept(sock_ecoute);
             //ajoute le client à la liste des utilisateurs 
              list_add(users, user);
              if (pthread_create(&th_clt, NULL, handle_client, user) != 0) {
               perror("pthread_create");
               user_free(user);
                  }

           if(pthread_detach(th_clt) <0){
            perror("thread");
            exit(2);
                }
    
              }

       close(sock_ecoute);
        return 0;
}
/**************************************************************************/
void *handle_client(void *clt)
{
      struct user *cl = (struct user *)clt;
      char buf[1024];
      ssize_t n;
    while ((n = read(cl->sock, buf, sizeof(buf))) > 0) {
       // if (write(cl->sock, buf, n) < 0) {
         if(write(tube[1],buf,n)<0){
            perror("write");
            break;
                             }
    }
    list_remove_element(users, cl);
    user_free(cl);
    return NULL;
}
/***************************************************************/
int create_listening_sock(uint16_t port)
{

   //cree une socket TCP en IPV4
      int sock_l = socket(AF_INET, SOCK_STREAM, 0);
      if (sock_l < 0) {
        perror("socket");
        exit(2);
      }
     //attacher au port locale
      struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = htonl(INADDR_ANY)
      };
    
       
      socklen_t sl=sizeof(addr);
      int opt = 1;
      setsockopt(sock_l, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
      
       //bind de la socket a l adreesse locale 
        if (bind(sock_l, (struct sockaddr *)&addr, sl) < 0) {
           perror("bind");
           exit(1);
          }
    
       if (listen(sock_l, 128) < 0) {
           perror("listen");
           exit(2);
           }

         return sock_l;
}  
/*****************************************************************************/
void *repeteur(void *arg) {
    char buf[1024];
    ssize_t n;

    while ((n = read(tube[0], buf, sizeof(buf))) > 0) {
        //on récupère le socket de chaque utilisateur 
        size_t len = list_length(users);
        for (size_t i = 0; i < len; i++) {
            struct user *u = list_get(users, i);
            if (write(u->sock, buf, n) < 0) {
                perror("Erreur d'écriture vers un client");
            }
        }
    }

    return NULL;
}


