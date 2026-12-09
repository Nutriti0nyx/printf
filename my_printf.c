#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>

void my_bzero(char * str, int l){
    for (int i = 0; i<l; i++){
        str[i] = 0;
    }
}

char* my_malloc(int size){
    char* buff = malloc(size);
    if (buff == NULL) {
        write(2, "malloc error", strlen("malloc error"));
        return NULL;
    }

    my_bzero(buff, size);
    return buff;
}

char * decTo(long valeur, int base){
    if (!valeur){
        char * str = my_malloc(2);
        str[0] = '0';
        str[1] = 0;
        return str;
    }
    char * strTemp = my_malloc(11);
    int index = 0;
    while (valeur!=0){
        strTemp[index] = valeur%base + '0';
        if (strTemp[index] > '9'){
            strTemp[index] += 39;
        }
        valeur/=base;
        index++;
    }
    strTemp[index] = 0;
    int strTempLen = strlen(strTemp);
    char * str = malloc(strTempLen+1);
    for (int i = 0, j = strTempLen-1; i<strTempLen; i++, j--){
        str[i] = strTemp[j];
    }
    str[strlen(strTemp)] = 0;
    free(strTemp);
    return str;
}

int print(char* str, int freeAlloc){
    if (str == NULL){
        write(1, "(null)", 6);
        return 1;
    }
    int compteur = 0;
    for (int i = 0; i<strlen(str);i++){
        write(1, &(char){str[i]}, 1);
        compteur++;
    };
    if (freeAlloc){
        free(str);
    }
    return compteur;    
}

int my_printf(char* restrict str, ...){
    va_list arguments;
    va_start(arguments,str);
    bool pourcent = false;
    int compteur = 0;
    for (int i = 0; i<strlen(str); i++){
        if (pourcent){
            pourcent = false;
            if (str[i] == '%'){
                write(1, &(char){'%'}, 1);
                compteur++;
            } else {
                if (str[i] == 'd'||str[i] == 'i'){
                    int argumentInt = va_arg(arguments, int);
                    if (argumentInt<0){
                        write(1, &(char){'-'}, 1);
                        compteur++;
                        argumentInt *= -1;
                    }
                    compteur += print(decTo(argumentInt,10), 1);
                } else if (str[i] == 'u'){
                    compteur += print(decTo((unsigned int)va_arg(arguments, int),10), 1);
                } else if (str[i] == 'o'){
                    compteur += print(decTo((unsigned int)va_arg(arguments, int),8), 1);
                } else if (str[i] == 'x'){
                    compteur += print(decTo((unsigned int)va_arg(arguments, int),16), 1);
                } else if (str[i] == 'c'){
                    write(1, &(char){va_arg(arguments, int)}, 1);
                    compteur++;
                } else if (str[i] == 's'){
                    compteur += print(va_arg(arguments, char*), 0);
                } else if (str[i] == 'p'){
                    write(1, &(char){'0'}, 1);
                    write(1, &(char){'x'}, 1);
                    compteur += print(decTo((uintptr_t)va_arg(arguments, char*),16), 1) + 2;
                } else {
                    char * erreur = "\nErreur argument\n";
                    for (int j = 0; j<strlen(erreur);j++){
                        write(1, &(char){erreur[j]}, 1);
                    }
                    return 0;
                }
            }
        }else{
            if (str[i] == '%'){
                pourcent = true;
            } else {
                write(1, &str[i], 1);
                compteur++;
            }
        }
    }
    return compteur;
}

int main(){
    //printf("%c", NULL);
    my_printf("%s",NULL);
}