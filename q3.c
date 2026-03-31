#include<stdio.h>
#include<time.h>
#include<unistd.h>
int main(){
        time_t t;
        pid_t pid;
        pid=getpid();
        time(&t);
        printf("PID : %d\n",pid);
        printf("Current system time: %s\n",ctime(&t));
        for(;;);
        return 0;
}
