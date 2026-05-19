#include <stdio.h>
#include "../include/system_monitor.h"
#include <string.h>
#include <sys/statvfs.h>

#define COLOR_RED "\033[1;31m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_GREEN "\033[1;32m"
#define COLOR_RESET "\033[0m"

#define WARNING_THRESHOLD 60
#define CRITICAL_THRESHOLD 80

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

   double usage_percent = ((double)used_memory / total_memory) * 100;

   print_colored_usage("Memory Usage", usage_percent);
}

void print_disk_usage() {
   struct statvfs disk;

   if (statvfs("/", &disk) != 0) {
      perror("statvfs");
      return;
   }

   unsigned long total = disk.f_blocks * disk.f_frsize;
   unsigned long free = disk.f_bfree * disk.f_frsize;
   unsigned long used = total - free;

   double usage_percent = ((double)used / total) * 100;

   print_colored_usage("Disk Usage", usage_percent);
}

void print_cpu_usage() {
   FILE *file = fopen("/proc/stat", "r");

   if (file == NULL) {
      perror("fopen");
      return;
   }

   char cpu[5];
   unsigned long user, nice, system, idle;

   fscanf(file, "%s %lu %lu %lu %lu", cpu, &user, &nice, &system, &idle);

   fclose(file);

   unsigned long total = user + nice + system + idle;
   double usage_percent = ((double)(total - idle) / total) * 100;

   print_colored_usage("CPU Usage", usage_percent);
}

void print_network_usage() {
   FILE *file = fopen("/proc/net/dev", "r");

   if (file == NULL) {
      perror("fopen");
      return;
   }

   char line[256];

   fgets(line, sizeof(line), file);
   fgets(line, sizeof(line), file);

   while(fgets(line, sizeof(line), file)) {
      char interface[32];
      unsigned long rx_bytes;
      unsigned long tx_bytes;

      char *colon = strchr(line, ':');

      if (colon == NULL) {
         continue;
      }

      *colon = '\0';

      sscanf(line, " %31s", interface);

      sscanf(colon + 1,
            " %lu %*lu %*lu %*lu %*lu %*lu %*lu %*lu %lu",
            &rx_bytes,
            &tx_bytes);

      if (strcmp(interface, "lo") != 0) {
            printf("Network Interface: %s\n", interface);
            printf("   Received: %lu bytes\n", rx_bytes);
            printf("   Sent: %lu bytes\n", tx_bytes);
      }
   }

   fclose(file);
}

void print_colored_usage(const char *label, double usage_percent) {
   if (usage_percent >= CRITICAL_THRESHOLD) {
      printf(COLOR_RED "%s: %.2f%%\n" COLOR_RESET, label, usage_percent);
   } else if (usage_percent >= WARNING_THRESHOLD) {
      printf(COLOR_YELLOW "%s: %.2f%%\n" COLOR_RESET, label, usage_percent);
   } else {
      printf(COLOR_GREEN "%s: %.2f%%\n" COLOR_RESET, label, usage_percent);
   }
}
