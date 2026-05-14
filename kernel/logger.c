#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "logger.h"

#define LOG_COUNT 10
#define LOG_SIZE 128

static char logs[LOG_COUNT][LOG_SIZE];
static int log_index = 0;
static int log_total = 0;

void
klog(char *msg)
{
  int i;

  for(i = 0; i < LOG_SIZE - 1 && msg[i] != '\0'; i++){
    logs[log_index][i] = msg[i];
  }

  logs[log_index][i] = '\0';

  log_index = (log_index + 1) % LOG_COUNT;

  if(log_total < LOG_COUNT)
    log_total++;
}

void
print_logs(void)
{
  int i, index;

  printf("\n== KERNEL LOG BUFFER ==\n");

  for(i = 0; i < log_total; i++){
    index = (log_index - log_total + i + LOG_COUNT) % LOG_COUNT;
    printf("[%d] %s\n", i + 1, logs[index]);
  }

  printf("=============================\n");
}