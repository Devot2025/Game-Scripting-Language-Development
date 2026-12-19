nasm -f elf64 -DLINUX memory.asm -o memory.o
gcc -shared -o libmemory.so memory.o