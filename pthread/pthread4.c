#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <string.h>


//前一个版本的代码是有问题的，在打印的过程中输入新的数据，所以前面是老数据，后面是新数据
//所以要增加信号互斥量

static pthread_mutex_t g_tMutex = PTHREAD_MUTEX_INITIALIZER;
//条件变量
static pthread_cond_t g_tConVar = PTHREAD_COND_INITIALIZER;


//static sem_t g_sem;

static char g_buf[1000];

static char tem_buf[1000];
//标记位
//static int g_hasData = 0;

static void *my_thread_func(void *data){
    while(1){
        //sleep(1);
        //等待通知
        //while(g_hasData == 0);
        //sem_wait(&g_sem);

        //获得互斥量
        pthread_mutex_lock(&g_tMutex);
        pthread_cond_wait(&g_tConVar,&g_tMutex);

        //打印
        //pthread_mutex_lock(&g_tMutex);
        printf("recv: %s\n",g_buf);
        pthread_mutex_unlock(&g_tMutex);
        //g_hasData = 0;
    }
    return NULL;
}

int main(){
    pthread_t tid;
    int ret;

    //sem_init(&g_sem, 0, 0);

    //创建接收线程
    ret = pthread_create(&tid, NULL, my_thread_func, NULL);

    if(ret){
        printf("pthread_create err!\n");
        return -1;
    }

    //主线程读取标准输入，发给“接收线程”
    while(1){
        //每一个要使用fgets的人呢 都需要获得这个锁的钥匙
        fgets(tem_buf, 1000, stdin);
        pthread_mutex_lock(&g_tMutex);
        //fgets(g_buf, 1000, stdin);
        memcpy(g_buf,tem_buf,1000);
        //通知接收线程
        pthread_cond_signal(&g_tConVar);
        pthread_mutex_unlock(&g_tMutex);

        //通知接收线程
        //g_hasData = 1;
        //sem_post(&g_sem);

    }
    return 0;
}

