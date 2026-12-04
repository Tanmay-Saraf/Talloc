#include <stdio.h>
#include <stdlib.h>

#define todo \
    do \
    { \
        fprintf(stderr,"%s : %s is not implemented yet\n" , __FILE__ , __func__); \
        abort(); \
    }while(0);
    
void *heap_alloc(size_t size){
    (void)size;
    todo
}

void heap_free(void *ptr){
    (void)ptr;
    todo
}

int main(){
    void *p = heap_alloc(2);
    (void)p;
}