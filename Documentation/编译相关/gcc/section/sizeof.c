#include <stdio.h>

struct clk {
	struct clk_core	*core;
	struct device *dev;
	const char *dev_id;
	const char *con_id;
	unsigned long min_rate;
	unsigned long max_rate;
	unsigned int exclusive_count;
};

int main(int argc, char const *argv[])
{

	struct clk *clk;
  printf("sizeof clkp %d, charp %d ,\
	 voidp %d, sizeof clk %d, *clk %d\n", 
        sizeof(struct clk*), 
        sizeof(char*),
        sizeof(void *),
        sizeof(struct clk),
				sizeof(*clk)
				);

  return 0;
}
