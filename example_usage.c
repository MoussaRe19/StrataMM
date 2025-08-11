/*
 * Memory Manager Usage Example
 */

#include "strata/memory_manager.h"
#include <stdio.h>
#include <string.h>

int main()
{
    printf("Memory Manager Example\n");
    printf("======================\n");
    
    // Initialize memory manager
    if (memory_manager_init_default() != MEMORY_SUCCESS) {
        printf("Failed to initialize memory manager\n");
        return 1;
    }
    
    printf("Memory manager initialized\n");
    
    // Allocate some memory
    void *ptr1 = MEM_MALLOC(1024);
    void *ptr2 = MEM_CALLOC(100, sizeof(int));
    
    if (ptr1 && ptr2) {
        printf("Allocated memory successfully\n");
        
        // Use the memory
        strcpy((char*)ptr1, "Hello, Memory Manager!");
        printf("Written to allocated memory: %s\n", (char*)ptr1);
        
        // Show statistics
        printf("\nMemory Statistics:\n");
        memory_print_stats(stdout);
    }
    
    // Free memory
    MEM_FREE(ptr1);
    MEM_FREE(ptr2);
    
    printf("\nMemory freed\n");
    
    // Final statistics
    printf("\nFinal Statistics:\n");
    memory_print_stats(stdout);
    
    // Cleanup
    memory_manager_cleanup();
    printf("\nMemory manager cleaned up\n");
    
    return 0;
}