#include <stdio.h>
#include "../include/system_monitor.h"
#include <string.h>

void display_message() {
   printf("Linux System Health Monitor\n");

}

void display_uptime() {
   FILE *file = fopen("/proc/uptime", "r");

   if (file == NULL) {
      printf("Could not read uptime.\n");
      return;
   }

   double uptime_seconds;

   fscanf(file, "%lf", &uptime_seconds);

   fclose(file);

   int hours = (int)uptime_seconds / 3600;
   int minutes = (int)uptime_seconds % 3600 / 60;

   printf("System Uptime: %d hours, %d minutes\n", hours, minutes);

}

void display_memory_usage() {
   FILE *file = fopen("/proc/meminfo", "r");

   if (file == NULL) {
      printf("Could not read memory info.\n");
      return;
   }

   char label[50];
   long value;

   long total_memory = 0;
   long available_memory = 0;

   while (fscanf(file, "%49s %ld %*s", label, &value) == 2) {

      if (strcmp(label, "MemTotal:") == 0) {
         total_memory = value;
      }

      if (strcmp(label, "MemAvailable:") == 0) {
         available_memory = value;
      }
   }

   fclose(file);

   long used_memory = total_memory - available_memory;

   double memory_percent = ((double)used_memory / total_memory) * 100;

   printf("Memory Usage: %.2f%%\n", memory_percent);
}
