#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../include/system_monitor.h"

int main() {
   while(1) {
      system("clear");

      printf("Linux System Health Monitor\n\n");

      display_uptime();
      display_memory_usage();
      print_disk_usage();
      print_cpu_usage();
      print_network_usage();

      sleep(2);
   }

   return 0;

}
