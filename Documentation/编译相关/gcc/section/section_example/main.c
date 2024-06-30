#include<stdio.h>
#include "header.h"
extern struct header __header;

int main(int argc, char const *argv[])
{
  /* code */
  printf("a %d, b %d \n", __header.a, __header.b);
  return 0;
}
