
/*socket
 *bind
 *listen
 *accept
 *send/recv

*/

#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>  // 必须包含：定义了 struct sockaddr_in
#include <arpa/inet.h>   // 建议包含：提供了地址转换函数（如 inet_pton）
#include <string.h>
#include <unistd.h>
#include <signal.h>




#define SERVER_PORT 8888
#define BACKLOG 10





int main(int argc, char **argv){

    int iSocketServer;
    struct sockaddr_in tSocketServerAddr;
    struct sockaddr_in tSocketClientAddr;
    int iSocketClient;
    int iRet;
    socklen_t iAddrLen;
    int iClientNum = -1;


    int iRecvLen;
    unsigned char ucRecvBuf[1024];

    signal(SIGCHLD, SIG_IGN);//当子进程退出时，内核会自动回收子进程的资源，避免僵尸进程的产生



    iSocketServer = socket(AF_INET, SOCK_STREAM, 0);
    if(iSocketServer==-1){
        printf("socket error!");
        return -1;
    }

    tSocketServerAddr.sin_family = AF_INET;
    tSocketServerAddr.sin_port = htons(SERVER_PORT);  //将主机的字节序转换成网络的字节序 host to net, short(2字节)
    tSocketServerAddr.sin_addr.s_addr = INADDR_ANY;   //表示本机上所有的ip
    memset(tSocketServerAddr.sin_zero,0,8);


    iRet = bind(iSocketServer, (const struct sockaddr*)&tSocketServerAddr, sizeof(struct sockaddr));
    if(iRet == -1){
        printf("bind error!\n");
        return -1;
    }

    iRet=listen(iSocketServer,BACKLOG);
    if(iRet == -1){
        printf("listen error!\n");
        return -1;
    }

    while(1){
        iAddrLen = sizeof(struct sockaddr);
        iSocketClient = accept(iSocketServer,(struct sockaddr*)&tSocketClientAddr,&iAddrLen);
        if(iSocketClient!=-1){
            //将网络字节序的二进制 IP 地址转换为我们人类可读的字符串格式（点分十进制）
            iClientNum++;
            printf("Get connect from %d : %s\n", iClientNum, inet_ntoa(tSocketClientAddr.sin_addr));


            if(!fork()){
                //字进程的源码
                while(1){
                    //接受客户端发来的数据并显示出来
                    iRecvLen = recv(iSocketClient,ucRecvBuf,1023,0);
                    if(iRecvLen <= 0){
                        close(iSocketClient);
                        return -1;
                    }else{
                        ucRecvBuf[iRecvLen] = '\0'; 
                        printf("Get Msg From Client %d: %s\n",iClientNum, ucRecvBuf);
                    }
                }
            }
        }


    }
    close(iSocketServer);
    return 0;
}