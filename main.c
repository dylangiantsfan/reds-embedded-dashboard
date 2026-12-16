// Description: A main executable for testing
// purposes
#include <fcntl.h>   
#include <unistd.h>  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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


    char writeBuffer[5] = "ATI\r";
    size_t length=strlen(writeBuffer);
    ssize_t bytesWritten=0;
    size_t totalWritten=0;

    // Multiple calls to write() are neccesary because 
    // write can be interrupted before reading all
    // requested bytes.
    while(totalWritten!=length){
        bytesWritten=write(fd,writeBuffer+totalWritten,length-totalWritten);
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

    char readBuffer[256];
    size_t totalRead=0;
    ssize_t bytesRead=0;
    bool found=false;

    while(true){
        // Reserve one byte so we can add a null 
        // terminator at the end
        bytesRead=read(fd,readBuffer+totalRead,(sizeof(readBuffer)-1)-totalRead);

        if(bytesRead==-1){
            perror("Read failure!");
            close(fd);
            return EXIT_FAILURE;
        }

        if(bytesRead==0){
            fprintf(stderr,"Something went wrong, read returned 0 bytes\n");
            close(fd);
            return EXIT_FAILURE;
        }
        
        // memchr only searches the newly received bytes, so we don't have
        // to search the entire buffer on every read
        if(memchr(readBuffer+totalRead,'>',bytesRead)!=NULL){
            found=true;
        }

        totalRead+=bytesRead;

        if(found){
            break;
        }

        if(totalRead==sizeof(readBuffer)-1){
            fprintf(stderr,"Something went wrong, the > character was"
            " not encountered in the response\n");
            close(fd);
            return EXIT_FAILURE;
        }

    }

    readBuffer[totalRead]='\0';
    printf("Response: %s\n",readBuffer);

    if(close(fd)==-1){
        perror("Close failure!");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}