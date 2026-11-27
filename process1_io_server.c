#include <server_io.h>
void sigchld_handler(int sig)
{
    while (waitpid(-1, NULL, WNOHANG) > 0);
}
int get_maxfd(int *arr, int n){
    int m = arr[0];
    for(int i=1;i<n;i++){
        if(arr[i]>m)
            m = arr[i];
    }
    return m+1;
}

int server_start(void){
    int server_sock;
    int client_sock;
    struct sockaddr_in client_addr;
    socklen_t addrlen;
    char response[1500];
    int recvlen;
    char cip[16];
    time_t tp;
    char time_buf[1024];
    char * msg = "Please tryagain.\n";
    pid_t pid;
    fd_set set,oset;
    int readynum;
    int fds[1024];
    int fdnum = 0;
    int fd;
    server_sock = net_initializer(_SERVER_IP,_SERVER_PORT);
    signal(SIGCHLD, sigchld_handler);
    FD_ZERO(&set);
    FD_SET(server_sock,&set);
    fds[0] = server_sock;
    fdnum++;
    printf("process1_io_server (192.168.163.128) ACCEPINT...\n");
    while(1){
        oset = set;
        readynum = select(get_maxfd(fds,fdnum),&oset,NULL,NULL,NULL);
        if(readynum > 0){
            for(int i=0;i<fdnum;i++){
                fd = fds[i];
                if(FD_ISSET(fd,&oset) == 1){
                    if(fd == server_sock){
                        addrlen = sizeof(client_addr);
                        if((client_sock = accept(server_sock,(struct sockaddr*)&client_addr,&addrlen))>0){
                        FD_SET(client_sock,&set);
                        fds[fdnum++] = client_sock;
                        bzero(cip,16);
                        inet_ntop(AF_INET,&client_addr.sin_addr.s_addr,cip,16);
                        printf("process_server (192.168.163.128) ouput:connect success,cip %s cport %d\n",cip,ntohs(client_addr.sin_port));
                        first_response(client_sock,cip);
                    }else{
                        perror("server_start accept call failed");
                    }
                }else{
                    pid = fork();
                    if(pid>0){
                        FD_CLR(fd,&set);
                        close(fd);
                        fds[i] = fds[fdnum-1];
                        fdnum--;
                        i--;
                    }else if(pid == 0){
                        bzero(response,sizeof(response));
                        while((recvlen = recv(fd,response,sizeof(response),0))>0){
                            response[strlen(response)-1]='\0';
                            if(strcmp(response,"time")==0){
                                tp = time(NULL);
                                bzero(time_buf,sizeof(time_buf));
                                ctime_r(&tp,time_buf);
                                send(fd,time_buf,strlen(time_buf),MSG_NOSIGNAL);
                            }else{
                                send(fd,msg,strlen(msg),MSG_NOSIGNAL);
                            }
                        }
                        if(recvlen == 0){
                            printf("client exit,close client_sock = %d child %d exit\n",fd,getpid());
                            close(fd);
                            exit(0);
                        }else{
                            perror("server_start:recv call failed");
                            close(fd);
                            exit(0);
                        }
                    }else{
                        perror("fork call failed");
                        exit(0);
                    }
                }
            }

        }
    }

    }
}


int main(void){
    server_start();
}
