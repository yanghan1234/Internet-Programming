#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>  // 必须包含：定义了 struct sockaddr_in
#include <arpa/inet.h>   // 建议包含：提供了地址转换函数（如 inet_pton）
#include <string.h>
#include <unistd.h>


/*socket
 *connect
 *send/recv
*/

#define SERVER_PORT 8888


int main(int argc,char **argv){

    int iSocketClient;
    struct sockaddr_in tSocketServerAddr;
    int iRet;
    unsigned char ucSendBuf[1024];
    int iSedLen;
    int iAddrLen;

    if(argc!=2){
        printf("Usage:\n");
        printf("%s <server_ip>\n",argv[0]);
        return -1;
    }

    iSocketClient = socket(AF_INET,SOCK_DGRAM,0);

    tSocketServerAddr.sin_family = AF_INET;
    tSocketServerAddr.sin_port = htons(SERVER_PORT);  //将主机的字节序转换成网络的字节序 host to net, short(2字节)
    //tSocketServerAddr.sin_addr.s_addr = INADDR_ANY;   //表示本机上所有的ip
    if(inet_aton(argv[1],&tSocketServerAddr.sin_addr)==0){
        printf("invalid server_ip\n");
        return -1;
    }
    
    memset(tSocketServerAddr.sin_zero,0,8);


#if 0
    iRet = connect(iSocketClient,(const struct sockaddr *)&tSocketServerAddr,sizeof(struct sockaddr));
    if(iRet==-1){
        printf("connect error");
        return -1;
    }
#endif
    while(1){
        if(fgets(ucSendBuf,1023,stdin)){

#if 0
            iSedLen = send(iSocketClient,ucSendBuf,strlen(ucSendBuf),0);
#else
            iAddrLen = sizeof(struct sockaddr);
            iSedLen = sendto(iSocketClient, ucSendBuf, strlen(ucSendBuf), 0,(const struct sockaddr *)&tSocketServerAddr, iAddrLen);
#endif  
            if(iSedLen <= 0){
                close(iSocketClient);
                return -1;
            }
        }

    }
    return 0;

}