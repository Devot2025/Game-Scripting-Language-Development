nasm -f win64 -DWINDOWS memory.asm -o memory.obj
gcc -shared -o -libmemory.dll memory.obj