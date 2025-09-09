#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>


pthread_mutex_t mutex;


int global_var=0;

void* func(void* arg){
    
    int argval = *((int*)arg);
    free(arg);
    
    
    int ret = pthread_mutex_lock(&mutex);       // trying to lock the mutex
    
    if(ret == EOWNERDEAD ){
        printf("previous thread that acquired the lock on this mutex died\n");
        
        pthread_mutex_consistent(&mutex);       // if this line is not used, any further attempts to lock the mutex will fail
        
        printf("the mutex has been set to consistent state again\n");
    }
    else if(ret != 0){
        printf("mutex locking failed\n");
        return NULL;
    }
    
    // critical section
    global_var++;
    if(argval==0)pthread_exit(NULL);
    
    printf("current value of global variable is %d\n",global_var);
    pthread_mutex_unlock(&mutex);
    
    return NULL;
    
}


int main(int argc, char **argv){
	
    
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setrobust(&attr, PTHREAD_MUTEX_ROBUST);
    
    pthread_mutex_init(&mutex,&attr);
    
    
    pthread_t thread[3];
    
    for(int i=0; i<3; i++){
        
        int* a = calloc(1, sizeof(int));
        *a =i;
            
        pthread_create(&thread[i], NULL, &func, (void*)a);
        sleep(1);
    }
    for(int i=0; i<3; i++){
            
        pthread_join(thread[i], NULL);
        
    }
    
    
    pthread_mutexattr_destroy(&attr);
    pthread_mutex_destroy(&mutex);
    
    
	return 0;
}
