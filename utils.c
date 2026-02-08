/*Lina Bouaziz 12309752
je déclare qu'il s'agit de mon propre travail.
Ce travail a été réalisé intégralement par un être humain. */
#include <string.h>



char *crlf_to_lf(char *line_with_crlf)
{
    size_t len=	strlen(line_with_crlf);
        //on verifie que la chaine fini par \r\n
       if( line_with_crlf[len -2] == '\r' && line_with_crlf[len-1]== '\n'){
          //on remplace /r par /n  et on met fin a la chaine 
          line_with_crlf[len-2]='\n';
          line_with_crlf[len -1]= '\0';
          return line_with_crlf;
              }
       return NULL;
}



char *lf_to_crlf(char *line_with_lf)
{
	size_t len=strlen(line_with_lf);
	//on verifie que le dernier caractere est \n 
	if( len >= 1 && line_with_lf[len-1]=='\n'){
	       line_with_lf[len] = '\0'; 
	       size_t i;
	       //on decale tous les caractere vers la droite 
	       for(i=len;i>0;--i){
	           line_with_lf[i] =line_with_lf[i-1];
	                      }
	        line_with_lf[len+1] = '\0';
	        line_with_lf[len-1] = '\r';  
	        return line_with_lf;
	  }
	  return NULL;
}
