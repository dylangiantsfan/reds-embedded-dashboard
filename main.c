// Description: A main executable for testing
// purposes
#include <fcntl.h>   
#include <unistd.h>  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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


    char buffer[64] = "ATI\r";
    size_t length=strlen(buffer);
    ssize_t bytesWritten=0;
    size_t totalWritten=0;

    // Multiple calls to write() are neccesary because 
    // write can be interrupted before reading all
    // requested bytes.
    while(totalWritten!=length){
        bytesWritten=write(fd,buffer+totalWritten,length-totalWritten);
        if(bytesWritten==-1){
            perror("Write failure!");
            close(fd);
            return EXIT_FAILURE;
        }
        if(bytesWritten==0){
            fprintf(stderr,"Something went wrong, bytes stopped being written "
                "before the command was finished\n");
            close(fd);
            return EXIT_FAILURE;
        }
        totalWritten+=bytesWritten;
    }
    printf("%zu bytes were written!\n",totalWritten);
    if(close(fd)==-1){
        perror("Close failure!");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}