#include<stdio.h>
#include<stdlib.h>

struct T1
{
  const char *a;
};


int main(int argc, char const *argv[])
{
  /* code */
  char *c1 = "xxxxx";
  char *c2 = "2xxxx";

  struct T1 *x = malloc(sizeof(struct T1));
  x->a = c1;
  printf(" %s \n", x->a);
  x->a = c2;
  printf(" %s \n", x->a);
  return 0;
}
