#pragma once
#include <stdio.h>

typedef enum FieldType {
    TypeString,
    TypeDouble
} FieldType;

typedef struct Cell {
    FieldType type;
    union {
        double value;
        char* string;
    } data;
} Cell;

typedef struct Row {
    Cell* cells;
    size_t size;
} Row;

typedef struct Table {
    Row* rows;
    size_t size;
    size_t* columnsWidths;
} Table;

int parseFile(FILE*, Table*);
int parseStr(char* string, Row* output);
int calculateWidths(Table*);

void printTable(FILE*, Table*);
int printSeparator(const size_t*, size_t, FILE*, char);

void freeTable(Table*);
void freeRow(Row*);
void freeCell(Cell*);

int initCell(Cell*, FieldType, const void*);
int reallocRow(Row*, FieldType, const void*);
int reallocTable(Table*);
