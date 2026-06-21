#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  setraw(1);

  exit(0);
}