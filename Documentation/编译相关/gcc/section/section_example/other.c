#include "header.h"
static const struct header other_header \
  __attribute__((__section__("__header"))) \
  = {1,2};