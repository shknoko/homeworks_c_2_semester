#include "parser.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

int parseFile(FILE* inputFile, Table* table)
{
    if (inputFile == NULL || table == NULL) {
        return 1;
    }

    size_t bufLength = 0;

    char* string = NULL;
    ssize_t length = 0;
    while ((length = getline(&string, &bufLength, inputFile)) != -1) {
        if (reallocTable(table) != 0) {
            free(string);
            return 1;
        }

        if (length > 0 && string[length - 1] == '\n') {
            string[length - 1] = '\0';
        }

        if (parseStr(string, &(table->rows[table->size - 1])) != 0) {
            free(string);
            return 1;
        }

        if (table->size > 1 && table->rows[table->size - 1].size != table->rows[0].size) {
            free(string);
            return 1;
        }
    }

    free(string);
    return !feof(inputFile);
}

int parseStr(char* string, Row* output)
{
    if (string == NULL || output == NULL) {
        return 1;
    }

    while (string != NULL) {

        char* token = strsep(&string, ",");
        char* endptr = token;

        double value = strtod(token, &endptr);

        if (endptr == token || *endptr != '\0') {
            if (reallocRow(output, TypeString, token) != 0) {
                return 1;
            }
        } else {
            if (reallocRow(output, TypeDouble, &value) != 0) {
                return 1;
            }
        }
    }

    return 0;
}

int calculateWidths(Table* table)
{
    if (table == NULL || table->size == 0 || table->rows == NULL || table->rows[0].size == 0) {
        return 1;
    }

    size_t* temp = calloc(table->rows[0].size, sizeof(size_t));

    if (temp == NULL) {
        return 1;
    }

    table->columnsWidths = temp;

    for (size_t i = 0; i < table->size; i++) {
        for (size_t col = 0; col < table->rows[0].size; col++) {
            size_t currentMax = table->columnsWidths[col];
            Cell cell = table->rows[i].cells[col];

            size_t length;
            if (cell.type == TypeString) {
                length = strlen(cell.data.string);
            } else {
                length = (size_t)snprintf(NULL, 0, "%.6g", cell.data.value);
            }

            table->columnsWidths[col] = (currentMax > length) ? currentMax : length;
        }
    }

    return 0;
}

void printTable(FILE* outputFile, Table* table)
{
    if (table == NULL || table->size == 0 || outputFile == NULL || calculateWidths(table) != 0) {
        return;
    }

    printSeparator(table->columnsWidths, table->rows[0].size, outputFile, '=');

    for (size_t col = 0; col < table->rows[0].size; col++) {
        Cell cell = table->rows[0].cells[col];
        if (cell.type == TypeString) {
            fprintf(outputFile, "| %-*s ", (int)table->columnsWidths[col], cell.data.string);
        } else {
            fprintf(outputFile, "| %-*.6g ", (int)table->columnsWidths[col], cell.data.value);
        }
    }
    fprintf(outputFile, "|\n");

    printSeparator(table->columnsWidths, table->rows[0].size, outputFile, '=');

    for (size_t i = 1; i < table->size; i++) {
        for (size_t col = 0; col < table->rows[0].size; col++) {
            Cell cell = table->rows[i].cells[col];
            if (cell.type == TypeString) {
                fprintf(outputFile, "| %-*s ", (int)table->columnsWidths[col], cell.data.string);
            } else {
                fprintf(outputFile, "| %*.6g ", (int)table->columnsWidths[col], cell.data.value);
            }
        }
        fprintf(outputFile, "|\n");

        printSeparator(table->columnsWidths, table->rows[0].size, outputFile, '-');
    }
}

int printSeparator(const size_t* columnWidths, size_t columnsWidthsSize, FILE* outputFile, char separator)
{
    if (columnWidths == NULL || outputFile == NULL) {
        return 1;
    }

    fprintf(outputFile, "+");

    for (size_t i = 0; i < columnsWidthsSize; i++) {
        for (size_t j = 0; j < columnWidths[i] + 2; j++) {
            fprintf(outputFile, "%c", separator);
        }
        fprintf(outputFile, "+");
    }
    fprintf(outputFile, "\n");

    return 0;
}

void freeTable(Table* table)
{
    if (table == NULL) {
        return;
    }

    if (table->rows != NULL) {
        for (size_t i = 0; i < table->size; i++) {
            freeRow(&(table->rows[i]));
        }
        free(table->rows);
    }

    free(table->columnsWidths);
}

void freeRow(Row* row)
{
    if (row == NULL) {
        return;
    }
    if (row->cells != NULL) {
        for (size_t i = 0; i < row->size; i++) {
            freeCell(&(row->cells[i]));
        }
        free(row->cells);
    }
}

void freeCell(Cell* cell)
{
    if (cell == NULL) {
        return;
    }

    if (cell->type == TypeString && cell->data.string != NULL) {
        free(cell->data.string);
    }
}

int initCell(Cell* cell, FieldType type, const void* data)
{
    if (cell == NULL || data == NULL) {
        return 1;
    }

    cell->type = type;
    if (type == TypeString) {
        char* copy = strdup((const char*)data);
        if (copy == NULL) {
            return 1;
        }
        cell->data.string = copy;
    } else {
        cell->data.value = *(const double*)data;
    }

    return 0;
}

int reallocRow(Row* row, FieldType type, const void* data)
{
    if (row == NULL || data == NULL) {
        return 1;
    }

    Cell* temp = realloc(row->cells, (row->size + 1) * sizeof(Cell));
    if (temp == NULL) {
        return 1;
    }

    row->cells = temp;
    if (initCell(&row->cells[row->size], type, data) != 0) {
        return 1;
    }

    row->size++;
    return 0;
}

int reallocTable(Table* table)
{
    if (table == NULL) {
        return 1;
    }

    Row* temp = realloc(table->rows, (table->size + 1) * sizeof(Row));
    if (temp == NULL) {
        return 1;
    }
    table->size++;
    table->rows = temp;
    table->rows[table->size - 1].cells = NULL;
    table->rows[table->size - 1].size = 0;

    return 0;
}
