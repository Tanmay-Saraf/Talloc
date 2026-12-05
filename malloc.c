#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stddef.h>
#include <stdbool.h>

#define todo \
    do \
    { \
        fprintf(stderr,"%s : %d : %s is not implemented yet\n" , __FILE__ , __LINE__ , __func__); \
        abort(); \
    }while(0)

typedef struct block{
    size_t size;
    struct block *left;
    struct block *right;
} block;

#define HEAP_CAP_BYTES 640000
#define HEAP_CAP_WORDS (HEAP_CAP_BYTES/(sizeof(max_align_t)))
#define HEAP_LIST_CAP 1024
#define META_DATA_SIZE ((sizeof(block) + sizeof(max_align_t) - 1)/sizeof(max_align_t))

static max_align_t heap[HEAP_CAP_WORDS] = {0};
static block *list_head = (block *)heap;
static bool initialized = false;

void heap_dump(){
    block *temp = list_head;
    while(temp){
        printf("start : %p , size : %zu\n" , (void *)temp , temp->size);
        temp = temp->right;
    }
}

void heap_init(){
    if(initialized)return ;
    list_head->size = HEAP_CAP_WORDS;
    list_head->left = NULL;
    list_head->right = NULL;
    initialized = true;
}

void *heap_alloc(size_t size_bytes){
    if(size_bytes == 0)return NULL;
    if(!initialized)heap_init();

    size_t size_words = (size_bytes + sizeof(max_align_t) - 1)/ sizeof(max_align_t);
    size_t required = size_words + META_DATA_SIZE;
    block *temp = list_head;

    while(temp && temp->size < required){
        temp = temp->right;
    }

    if(!temp)return NULL;
    block *next = temp->right;
    
    if(temp->size - required > META_DATA_SIZE){
        block *newPtr = (block *)((max_align_t *)temp + required);
        newPtr->size = temp->size - required;
        temp->right = newPtr;
        newPtr->left = temp;
        newPtr->right = next;
        if(next)next->left = newPtr; 
    }
    
    temp->size = 0;

    return (max_align_t *)temp + META_DATA_SIZE;
}

void heap_free(void *ptr){
    if(ptr == NULL)return ;
    max_align_t* aligned_ptr = (max_align_t *)ptr;
    assert(aligned_ptr >= heap && aligned_ptr < heap + HEAP_CAP_WORDS);

    block *real_ptr = (block *)(aligned_ptr - META_DATA_SIZE);
    
    assert(real_ptr->size == 0);

    block* prev = real_ptr->left;
    block* next = real_ptr->right;


    if(next){
        real_ptr->size = (max_align_t *)next - (max_align_t *)real_ptr;
    }else{
        real_ptr->size = heap + HEAP_CAP_WORDS - (max_align_t *)real_ptr;
    }

    if(prev && prev->size > 0){
        prev->size += real_ptr->size;
        prev->right = next;
        if(next)next->left = prev;
        real_ptr = prev;
    }

    if(next && next->size > 0){
        real_ptr->size += next->size;
        real_ptr->right = next->right;
        if(next->right)next->right->left = real_ptr;
    }

}

int main(){

    void *arr[10];
    for(int i = 1 ; i < 10 ; i++){
        arr[i] = heap_alloc(i);
    }

    heap_dump();

    for(int i = 1 ; i < 10 ; i++){
        if( i%2 == 0){
            heap_free(arr[i]);
        }
    }
    printf("\n-----------------------------------------------------\n");
    heap_dump();
    printf("\n-----------------------------------------------------\n");
    heap_free(arr[9]);

    heap_dump();
    return 0;
}