/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */
#include "buffer.h"

#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>



struct buffer {

	int fd;
        char *buf;   //tableau de caractére 
        size_t size; //taille du tampon 
        size_t pos;
        size_t len;
        int last_char;
        int eof;   //fin du fichier 
       
     
	/* autres champs, à vous */
};

buffer *buff_create(int fd, size_t buffsz)
{
	buffer *buff=malloc(sizeof(struct buffer));
	buff ->buf=malloc(buffsz);
	
        buff->fd = fd;
        buff->size = buffsz;
        buff->pos=0;
        buff->len =0;
        buff->eof = 0;
        buff->last_char = -1;
        
    return buff;
}
/*************************************************************/
int buff_getc(buffer *b)
{
	if (b->last_char != -1) {
        int c = b->last_char;
        b->last_char = -1;
        return c;
    }

    if (b->pos >= b->len) {
        ssize_t r = read(b->fd, b->buf, b->size);
        if (r <= 0) {
            b->eof = 1;
            return EOF;
        }
        b->len = r;
        b->pos = 0;
    }

    return b->buf[b->pos++];
}
/*************************************************************/
int buff_ungetc(buffer *b, int c)
{  
       b->last_char=c;
       return c; 
}
/*************************************************************/
void buff_free(buffer *b)
{
	free(b->buf);
	free(b);
}
/*************************************************************/
int buff_eof(const buffer *buff)
{
	 return buff->eof;
}
/*************************************************************/
int buff_ready(const buffer *buff)
{
	return (buff->last_char != -1|| buff->pos < buff->len);
}
/*************************************************************/
char *buff_fgets(buffer *b, char *dest, size_t size)
{
	 size_t i = 0;
    int c;

    while (i < size - 1) {
        c = buff_getc(b);
        if (c == EOF) break;
        dest[i++] = c;
        if (c == '\n') break;
    }

    if (i == 0 && c == EOF)
        return NULL;

    dest[i] = '\0';
    return dest;
}
/*************************************************************/
char *buff_fgets_crlf(buffer *b, char *dest, size_t size)
{
	size_t i = 0;
    int c;

    while (i < size - 1) {
        c = buff_getc(b);
        if (c == EOF) break;

        dest[i++] = c;

        if (i >= 2 && dest[i - 2] == '\r' && dest[i - 1] == '\n')
            break;
    }

    if (i == 0 && c == EOF)
        return NULL;

    dest[i] = '\0';
    return dest;
}
