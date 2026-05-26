#include <stdint.h>

#define MAX_SYMBOL_LEN 100
typedef int32_t commandData;
typedef char[MAX_SYMBOL_LEN] SymbolName


typedef struct
{
    int ic;
    commandData *commands;
    size_t size;
} CodeSection;

typedef struct
{
    int ic;
    commandData data[100];
} DataSection;

typedef struct{

    SymbolName name;
    int value;
    int attribute; //todo: change to ENUM
    
} SymbolTableRow;

typedef struct
{
    SymbolTableRow *prows;
} Table;