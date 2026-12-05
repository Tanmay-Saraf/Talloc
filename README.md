# TALLOC
My own implementation of `malloc` written in C.

> **NOTE :** This allocator is built for learning purposes to explore low level memory management, not to outperform production allocators

## Limitations
- Uses a fixes size heap.
- heap_alloc runs in O(n)
- Not thread safe 

## Build & Run
1. Clone the repo:
   ```
    git clone https://github.com<your-username>/Talloc.git
    cd Talloc
2. Build the project using make 
   ```
   make
3. Run the executable
   ```
   ./talloc
4. Clean the build artifacts
   ```
   make clean