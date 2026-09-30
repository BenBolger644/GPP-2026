# C++ PRACTICAL_02: Pointers Notes

Game Programming I, Labsheet 2

## Makefile commands and how to run

## Compile .exe's
make

## Clean .exe's
make clean

## Run .exe
src/example.exe

## Exercises

### Ex1: Declare and Initialize a pointer
'p' stores the address of 'a'.
'&a' and 'p' print the same address
'*p' gives the value stored in there (10)
![ex1 gdb](GDB_Screenshots/ex1_gdb.png)

### Ex2: Modify a variable using a pointer
'*pb = 30;' writes 30 into 'b' by using the pointer.
'b' then changed without being used directly.
![ex2 gdb](GDB_Screenshots/ex2_gdb.png)

### Ex3: Dynamic Memory
'new int[5]' creates 5 ints.
They were then printed to screen
I set the pointer to 'nullptr' afterwards to avoid a dangling pointer
![ex3 gdb](GDB_Screenshots/ex3_gdb.png)

### Ex4: Pointer Arithmetic
'pArr + 1' moves foward by 'sizeof(int)', which is 4 bytes here.
'*(pArr + i)' reads the element 'i' aswell.
![ex4 gdb](GDB_Screenshots/ex4_gdb.png)

### Ex5: Pointer to Variable
'px' stores the address of 'x' and printing shows this.
*px shows me the value at x.
Note: I realize now that I was meant to step through this with GDB, I ended up stepping through all of my exercises with GDb as you can see with the screenshots supplied, not just this one
![ex5 gdb](GDB_Screenshots/ex5_gdb.png)

## GDB commands I used
- break main
- break {Number}
- next
- run
- continue
- print
- layout split
- layout regs
- layout src

## What I learned
- Reinforced my understand of '&' gives you an address while '*' gives you a value
- Pointer simply stores the address in its own variable
Every 'new' needs a matching 'delete'
- Pointer arithmetic moves by the size of the type such as 'sizeof(int)

## Problems I encountered and Fixed
- GDB was returning a libstdc++ error. I fixed it by compiling with '-static'. This is due to my environment variables on my personal computer, they worked before but stopped working during this labsheet
- used '==' instead of '=' with '*pb == 30'. this was returning an error that I simply couldn't spot for ages. I know the difference but I have learned to be more careful when typing fast (quality over speed)
- Done a bit more research on make files, as I struggled with this part quite a lot and struggled to recall some of the stuff we had learnt (eg. CXX and CXXFLAGS). I got it working in the end.