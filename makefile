out:display.o login.o  random.o  transaction.o create_acc.o input.o main.o save.o update_delete.o
	cc display.o login.o  random.o  transaction.o create_acc.o input.o main.o save.o update_delete.o -o out
main.o:main.c header.h
	cc -c main.c
login.o:login.c header.h
	cc -c login.c
random.o:random.c header.h
	cc -c random.c
transaction.o:transaction.c header.h
	cc -c transaction.c
create_acc.o:create_acc.c header.h
	cc -c create_acc.c 
input.o:input.c header.h
	cc -c input.c
save.o:save.c header.h
	cc -c save.c
update_delete.o:update_delete.c header.h
	cc -c update_delete.c
