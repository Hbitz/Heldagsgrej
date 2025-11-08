#ifndef __STORAGE_H__
#define __STORAGE_H__

#include <stdlib.h>
#include <stdio.h>

#define MAX_ENTRIES 10
#define MAX_ENTRY_LEN 32

typedef struct {
    char** entries; 
    int count;
} TempStorage;

void TempStorage_Init(TempStorage* storage);

void TempStorage_Add(TempStorage* storage, const char* timestamp, float temp);

void TempStorage_ClearStorage(TempStorage* storage);

#endif // __STORAGE_H__
