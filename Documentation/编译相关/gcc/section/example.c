#include<unistd.h>
#include<stdint.h>
#include<stdio.h>

typedef void (*myown_call)(void);

extern myown_call _myown_start;
extern myown_call _myown_end;

#define _init __attribute__((unused, section(".myown")))
#define func_init(func) myown_call _fn_##func _init = func

static void mspec1(void)
{
  write(1, "~_~\n", 4);
}

static void mypec2(void)
{
  write(1, "@_@\n", 4);
}

static void mypec3(void)
{
  write(1, "^_~\n", 4);
}

func_init(mspec1);
func_init(mypec2);
func_init(mypec3);

void do_initcalls(void)
{
  myown_call *call_prt = &_myown_start;

  do{
    fprintf(stderr, "call_prt: %p\n", call_prt);
    (*call_prt)();
    ++call_prt;
  }while (call_prt < &_myown_end);
  
}

int main(int argc, char const *argv[])
{
  do_initcalls();
  return 0;
}
