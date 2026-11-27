/*********************************************************************************************************
 > File Name: server_io.h
 > Author: 科林明伦
 > Mail: 778646113@qq.com
 > Created Time: 2026年11月23日  星期一 18时18分06秒
*********************************************************************************************************/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <signal.h>
#include <time.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/wait.h>
#include <sys/select.h>
#include <sys/socket.h>
#define _SERVER_IP "192.168.163.128"
#define _SERVER_PORT 8080
#define _BACKLOG_ 128

int get_maxfd(int *,int);

int net_initializer(char * ip,int port){
    int server_sock;
    struct sockaddr_in server_addr;
    if((server_sock = socket(AF_INET,SOCK_STREAM,0))==-1)
        perror("net_initializer socket call failed");
    bzero(&server_addr,sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if(!ip)
        server_addr.sin_addr.s_addr = INADDR_ANY;
    else
        inet_pton(AF_INET,ip,&server_addr.sin_addr.s_addr);
    if((bind(server_sock,(struct sockaddr *)&server_addr,sizeof(server_addr)))==-1)
        perror("net_initiliazer bind call failed");
    listen(server_sock,_BACKLOG_);
    return server_sock;
}

int first_response(int sock,char * cip){
    char response[1500];
    bzero(response,sizeof(response));
    sprintf(response,"Hi,[%s] connect server success.\n",cip);
    send(sock,response,strlen(response),0);
    return 0;
}
