#include<stdio.h>
#include<unistd.h>
int main(){
	pid_t pid;
	pid=fork();
	if(pid==0){
		printf("child process\n");
		printf("parent pid:%d\n",getppid());
		printf("child pid:%d\n",getpid());
	}
	else if(pid>0){
		printf("parent process\n");
                printf("parent pid:%d\n",getpid());
                printf("child pid:%d\n",pid());
        }
	else{
		printf("error occured\n");
		return -1;
	}
	for(;;);
	return 0;
}
