#include <stdio.h>
#include "../include/system_monitor.h"

int main() {
   display_message();
   display_uptime();
   display_memory_usage();
   print_disk_usage();
   print_cpu_usage();

   return 0;

}
