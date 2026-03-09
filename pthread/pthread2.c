#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>


//这个代码的问题是有可能，在打印的过程中输入新的数据，所以前面是老数据，后面是新数据
//所以要增加信号互斥量
static sem_t g_sem;

static char g_buf[1000];
//标记位
//static int g_hasData = 0;

static void *my_thread_func(void *data){
    while(1){
        //sleep(1);
        //等待通知
        //while(g_hasData == 0);
        sem_wait(&g_sem);

        //打印
        printf("recv: %s\n",g_buf);
        //g_hasData = 0;
    }
    return NULL;
}

int main(){
    pthread_t tid;
    int ret;

    sem_init(&g_sem, 0, 0);

    //创建接收线程
    ret = pthread_create(&tid, NULL, my_thread_func, NULL);

    if(ret){
        printf("pthread_create err!\n");
        return -1;
    }

    //主线程读取标准输入，发给“接收线程”
    while(1){
        fgets(g_buf, 1000, stdin);

        //通知接收线程
        //g_hasData = 1;
        sem_post(&g_sem);

    }
    return 0;
}

