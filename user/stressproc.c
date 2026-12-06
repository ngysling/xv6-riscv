#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define PROC_ITERS 100
#define PROC_COUNT 10

void
launchHungryProc()
{
  int pid = fork();
  if (pid == 0) {
    for (int i = 0; i < PROC_ITERS * 2; i++) {
      pause(1);
    }
    exit(0);
  }
}

void
launchLongProc()
{
  int pid = fork();
  if (pid == 0) {
    for (int i = 0; i < PROC_ITERS; i++)
      ;
    for (int i = 0; i < PROC_ITERS; i++) {
      pause(2);
    }
    exit(0);
  }
}

int
main(int argc, char *argv[])
{
  launchHungryProc();
  for (int i = 0; i < PROC_COUNT; i++) {
    launchLongProc();
  }
  int pid = 0;
  while (pid >= 0)
    pid = wait(0);
  exit(0);
}
