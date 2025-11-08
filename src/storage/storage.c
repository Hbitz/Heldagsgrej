#include "storage.h"
#include <string.h>

void TempStorage_Init(TempStorage* storage) {
    storage->entries = malloc(sizeof(char*) * MAX_ENTRIES);
    storage->count = 0;
}

void TempStorage_Add(TempStorage* storage, const char* timestamp, float temp) {
    if (storage->count >= MAX_ENTRIES) return;

    storage->entries[storage->count] = malloc(MAX_ENTRY_LEN);
    snprintf(storage->entries[storage->count], MAX_ENTRY_LEN, "%s - %.2f°C", timestamp, temp);
    storage->count++;
}

void TempStorage_ClearStorage(TempStorage* storage) {
    if (!storage || !storage->entries) return;

    for (int i = 0; i < storage->count; i++) {
        free(storage->entries[i]);
    }

    free(storage->entries);
    storage->entries = NULL;
    storage->count = 0;
}
