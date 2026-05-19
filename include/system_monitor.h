#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

void display_uptime();
void display_memory_usage();
void print_disk_usage();
void print_cpu_usage();
void print_network_usage();
void print_colored_usage(const char *label, double usage_percent);

#endif
