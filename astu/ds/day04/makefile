#注释
#制定工程编译过程 倒推

a.out:main.o dlist.o
	#一个Tab
	gcc -o a.out main.o add.o

main.o:main.c
	gcc -c -o main.o main.c

add.o:add.c
	gcc -c -o add.o add.c

#伪目标
test01:
	ls -l

test02:
	pwd
