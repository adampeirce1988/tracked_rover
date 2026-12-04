
#ifndef ESP_METRICS_H
#define ESP_METRICS_H

#include <stdint.h>


// ========================================
// Loop performance
// ========================================

void record_loop_time();

uint32_t average_loop_time();
uint32_t fastest_loop_time();
uint32_t longest_loop_time();


// ========================================
// Processor information
// ========================================

uint32_t fetch_cpu_frequency();
float fetch_cpu_temperature();
uint8_t fetch_cpu0_utilisation();
uint8_t fetch_cpu1_utilisation();


// ========================================
// Memory health
// ========================================

uint32_t free_heap();
uint32_t min_free_heap();
uint32_t largest_free_mem_block();
uint8_t mem_fragmentation();


#endif
