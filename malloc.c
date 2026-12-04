#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define todo \
    do \
    { \
        fprintf(stderr,"%s : %s is not implemented yet\n" , __FILE__ , __func__); \
        abort(); \
    }while(0)

#define HEAP_CAP 640000

static char heap[HEAP_CAP] = {0};
static size_t heap_size = 0;

void *heap_alloc(size_t size){
    assert(size <= HEAP_CAP - heap_size);
    void *result = (void *)(heap+heap_size);
    heap_size += size;
    return result;
}

void heap_free(void *ptr){
    (void)ptr;
    todo;
}

int main(){
    printf("%p\n",(void *)heap);
    
    for(int i = 0 ; i < 10 ; i++){
        void *p = heap_alloc(2);
        printf("%p\n",p);
    }

    return 0;
}