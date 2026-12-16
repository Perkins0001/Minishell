#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include "fragmenta.h"

void tratar(char* s);
void admisiones(char** arg);
void ejecutar(char** args);
int main(){
    char entrada[100];
    int r;
    r = 0;
    while(1){
        r = r + 1;
        printf("\nminishell\\> ");
        fflush(stdout);
        scanf("%[^\n]",entrada);
        getchar();//para eliminar el \n
        if(strcmp(entrada,"exit")==0){
            exit(0);
        }
        else{
            tratar(entrada);
        }
    }
}

void tratar(char* s){
    char** args;
    pid_t pid;
    args = fragmenta(s);
    pid = fork();
    if(pid == 0){//hijo
        admisiones(args);
        ejecutar(args);
    }
    else if(pid > 0){
        waitpid(pid,NULL,0);
    }
    else if(pid < 0){
        perror("\nERROR AL CREAR EL HIJO\n");
        exit(EXIT_FAILURE);
    }
}

void admisiones(char** arg){
    for(int i = 0;(arg[i] != NULL);i = i + 1){
        if (strcmp(arg[i],"|")==0){
            char** arg2;
            pid_t pid1,pid2;
            arg[i] = NULL;
            arg2 = (char** )&arg [i + 1];
            int tuberia[2];
            pipe(tuberia);
            if (pipe(tuberia) == -1) {
                perror("\nERROR AL CREAR LA TUBERÍA\n");
                exit(EXIT_FAILURE);
            }
            pid1 = fork();
            if(pid1 == 0){//hijo1
                close(tuberia[0]);
                dup2(tuberia[1],1);
                close(tuberia[1]);
                ejecutar(arg);
                perror("\nERROR AL EJECUTAR EL PROGRAMA\n");
                exit(EXIT_FAILURE);
            }
            else if(pid1 > 0){//padre
                pid2 = fork();
                if(pid2 == 0){//hijo2
                   close(tuberia[1]);
                   dup2(tuberia[0],0);
                   close(tuberia[0]);
                   ejecutar(arg2);
                   perror("\nERROR AL EJECUTAR EL PROGRAMA\n");
                   exit(EXIT_FAILURE);
                }
                else if(pid2 > 0){//padre
                    close(tuberia[0]);
                    close(tuberia[1]);
                    waitpid(pid1,NULL,0);
                    waitpid(pid2,NULL,0);
                    exit(0);
                }
                else{//error
                    perror("\nERROR AL CREAR EL HIJO\n");
                    exit(EXIT_FAILURE);
                }
            }
            else{//error
                perror("\nERROR AL CREAR EL HIJO\n");
                exit(EXIT_FAILURE);
            }
        }
        else if(strcmp(arg[i],"<")==0){
            int fd;
            fd = open(arg[i+1],O_RDONLY);
            if(fd == -1){//error
                perror("\nERROR AL ABRIR EL ARCHIVO\n");
                exit(EXIT_FAILURE);
            }
            else{
                dup2(fd,0);
                close(fd);
                free(arg[i]);
                arg[i] = NULL;
                arg[i + 1] = NULL;
                i = i + 1;
            }
        }
        else if(strcmp(arg[i],">")==0){
            int fd;
            fd = open (arg[i + 1], O_CREAT|O_WRONLY|O_TRUNC, 0600);
            dup2(fd, 1);
            close (fd);
            free (arg[i]);
            arg[i] = NULL;
            free (arg[i + 1]);
            arg[i + 1] = NULL;
            i = i + 1;
        }
        else if(strcmp(arg[i],">>")==0){
            int fd;
            fd = open (arg[i + 1], O_CREAT|O_RDWR|O_APPEND, 0600);
            dup2(fd, 1);
            close (fd);
            free (arg[i]);
            arg[i] = NULL;
            free (arg[i + 1]);
            arg[i + 1] = NULL;
            i = i + 1;
        }
    }
}

void ejecutar(char** args){
    execvp(args[0],args);
    perror("\nERROR AL EJECUTAR EL PROGRAMA\n");
    exit(EXIT_FAILURE);
}




