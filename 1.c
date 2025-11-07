#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(){
int fd;
pid_t pid;

pid=fork();
if(pid<0){
    perror("Fork failed\n");
}
if(pid==0){

fd=open("input.txt",O_WRONLY | O_CREAT| O_TRUNC,0644);
if(fd<0){
    perror("OPen failed\n");
}
dup2(fd,1);
close(fd);
 execlp("ls","ls","/","-l", (char*) NULL);
 perror("Exec Failed");

}
else{
    wait(NULL);
    printf("Output written to input.txt\n");
}
return 0;
}