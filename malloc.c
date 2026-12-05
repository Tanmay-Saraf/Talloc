#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdint.h>

#define todo \
    do \
    { \
        fprintf(stderr,"%s : %d : %s is not implemented yet\n" , __FILE__ , __LINE__ , __func__); \
        abort(); \
    }while(0)

#define HEAP_CAP_BYTES 640000
#define HEAP_CAP_WORDS (HEAP_CAP_BYTES/(sizeof(uintptr_t)))
#define HEAP_LIST_CAP 1024

static uintptr_t heap[HEAP_CAP_WORDS] = {0};

typedef struct{
    uintptr_t *start;
    size_t size;
} chunk;

typedef struct{
    chunk chunks[HEAP_LIST_CAP];
    size_t list_size;
} list;


list allocated_chunks;

list freed_chunks = {
    .chunks = {
        {
            heap,
            HEAP_CAP_WORDS,
        },
    },
    .list_size = 1,
};

void heap_dump(list *list_used){
    for(size_t i = 0 ; i < list_used->list_size ; i++){
        printf("start : %p , size : %zu\n" , (void *)list_used->chunks[i].start , list_used->chunks[i].size);
    }
}

void list_insert(list *list_used, uintptr_t *ptr , size_t size){
    assert(list_used->list_size < HEAP_LIST_CAP);
    list_used->chunks[list_used->list_size++] = (chunk){
        ptr,
        size,
    };
    for(size_t i =  list_used->list_size - 1 ; i > 0 ; i--){
        if(list_used->chunks[i].start < list_used->chunks[i-1].start){
            chunk temp = list_used->chunks[i];
            list_used->chunks[i] = list_used->chunks[i-1];
            list_used->chunks[i-1] = temp;
        }else break;
    }
}

void list_remove(list *list_used , int index){
    assert(index >= 0 && index < (int)list_used->list_size);
    for(size_t i =  index ; i < list_used->list_size-1 ; i++){
        list_used->chunks[i] = list_used->chunks[i+1];
    }
    list_used->list_size--;
}

void heap_merge(){
    if(freed_chunks.list_size > 1){
        size_t cnt = 0;
        for(size_t i = 1 ; i < freed_chunks.list_size ; i++){
            chunk *curr = &freed_chunks.chunks[cnt];
            if(curr->start + curr->size == freed_chunks.chunks[i].start){
                curr->size += freed_chunks.chunks[i].size;
            }else{
                freed_chunks.chunks[++cnt] = freed_chunks.chunks[i];
            }
        }
        freed_chunks.list_size = cnt + 1;
    }
}

void *heap_alloc(size_t size_bytes){
    if(size_bytes == 0)return NULL;
    size_t size_words = (size_bytes + sizeof(uintptr_t) - 1)/ sizeof(uintptr_t);
    heap_merge();
    for(size_t i = 0 ; i < freed_chunks.list_size ; i++){
        if(freed_chunks.chunks[i].size >= size_words){
            uintptr_t *result = freed_chunks.chunks[i].start;
            size_t tail_size = freed_chunks.chunks[i].size - size_words;
            list_insert(&allocated_chunks , result , size_words);
            list_remove(&freed_chunks , i);
            if(tail_size > 0)list_insert(&freed_chunks , result + size_words , tail_size);
            return result;
        }
    }
    return NULL;
}

int heap_find(uintptr_t *ptr){
    int l = 0;
    int r = allocated_chunks.list_size-1;

    while(l <= r){
        int mid = l + (r-l)/2;
        uintptr_t *temp = allocated_chunks.chunks[mid].start;

        if(temp == ptr){
            return mid;
        }else if(temp > ptr){
            r = mid-1;
        }else{
            l = mid+1;
        }
    }

    return -1;
}

void heap_free(void *ptr){
    if(ptr == NULL)return ;
    if(freed_chunks.list_size == HEAP_LIST_CAP)heap_merge();
    int index = heap_find(ptr);
    assert(index >= 0 && index < HEAP_LIST_CAP);
    list_insert(&freed_chunks , allocated_chunks.chunks[index].start , allocated_chunks.chunks[index].size);
    list_remove(&allocated_chunks , index);
}

int main(){

    void* p = heap_alloc(1);
    // heap_alloc(9);
    heap_free(p);
    heap_alloc(10);
    heap_dump(&allocated_chunks);
    printf("\n----------------------------\n");
    heap_dump(&freed_chunks);
    // void *root = heap_alloc(20);
    // void *arr[10];
    // for(int i = 1 ; i < 10 ; i++){
    //     void *p = heap_alloc(10);
    //     heap_free(p);
    //     // arr[i] = p;
    // }

    // heap_dump(&allocated_chunks);

    // for(int i = 1 ; i < 10 ; i++){
    //     if(i % 2 == 0)heap_free(arr[i]);
    // }

    // heap_free(root);
    // heap_dump(&allocated_chunks);
    // printf("\n----------------------\n");
    // heap_dump(&freed_chunks);

    return 0;
}