// Description: A main executable for testing
// purposes
#include <fcntl.h>   
#include <unistd.h>  
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
    if(argc!=2){
        fprintf(stderr, "Usage: %s <device_path>\n",argv[0]);
        return EXIT_FAILURE;
    }
    int fd=open(argv[1],O_RDWR);
    if(fd==-1){
        perror("Open failure!");
        return EXIT_FAILURE;
    }
    printf("File descriptor %d was opened!\n",fd);
    if(close(fd)==-1){
        perror("Close failure!");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}