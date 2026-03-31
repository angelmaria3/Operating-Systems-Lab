#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main(){
	pid_t pid;
	pid=fork();
	if(pid==0){
		printf("PCCSL407 ");
	}
	else if(pid>0){
		wait(NULL);
		printf("operating systems lab\n");
	}
	else{
		printf("error occured");
		return -1;
	}
	return 0;
}
