#include "../src/parser.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

void testParseNULL(void)
{
    Table table = { 0 };
    assert(parseFile(NULL, &table) != 0);
    assert(parseFile(stderr, NULL) != 0);
    freeTable(&table);
}

void testParseRow(void)
{
    FILE* file = fopen("/tmp/test1.csv", "w");
    assert(file != NULL);

    fputs("dsad,11,2423.123\n", file);
    fclose(file);

    file = fopen("/tmp/test1.csv", "r");
    assert(file != NULL);

    Table table = { 0 };
    assert(parseFile(file, &table) == 0);
    assert(table.size == 1);
    assert(table.rows[0].size == 3);
    assert(table.rows[0].cells[0].type == TypeString);
    assert(table.rows[0].cells[1].type == TypeDouble);
    assert(table.rows[0].cells[2].type == TypeDouble);

    fclose(file);
    freeTable(&table);
}

void testParseRows(void)
{
    FILE* file = fopen("/tmp/test2.csv", "w");
    assert(file != NULL);

    fputs("col1,col2,col3\nsada,asdasd,asds9\n123asd,dasd,sadd3\n", file);
    fclose(file);

    file = fopen("/tmp/test2.csv", "r");
    assert(file != NULL);

    Table table = { 0 };
    assert(parseFile(file, &table) == 0);
    assert(table.size == 3);
    assert(table.rows[0].size == 3);
    assert(table.rows[1].size == 3);
    assert(table.rows[2].size == 3);
    assert(table.rows[2].cells[0].type == TypeString);

    fclose(file);
    freeTable(&table);
}

void testParseIncorrectStructure(void)
{
    FILE* file = fopen("/tmp/test3.csv", "w");
    assert(file != NULL);

    fputs("a,b,c\na,b\n", file);
    fclose(file);

    file = fopen("/tmp/test3.csv", "r");
    assert(file != NULL);

    Table table = { 0 };
    assert(parseFile(file, &table) != 0);

    fclose(file);
    freeTable(&table);
}

void testPrintTable(void)
{
    Table table = { 0 };

    assert(reallocTable(&table) == 0);
    assert(reallocRow(&table.rows[0], TypeString, "col1") == 0);
    assert(reallocRow(&table.rows[0], TypeString, "col") == 0);
    assert(reallocRow(&table.rows[0], TypeString, "col12") == 0);
    assert(reallocTable(&table) == 0);

    double temp1 = 2.5;
    assert(reallocRow(&table.rows[1], TypeString, "12345") == 0);
    assert(reallocRow(&table.rows[1], TypeString, "pp") == 0);
    assert(reallocRow(&table.rows[1], TypeDouble, &temp1) == 0);

    double temp2 = 12.0;
    assert(reallocTable(&table) == 0);
    assert(reallocRow(&table.rows[2], TypeString, "1ac") == 0);
    assert(reallocRow(&table.rows[2], TypeString, "a1") == 0);
    assert(reallocRow(&table.rows[2], TypeDouble, &temp2) == 0);

    FILE* file = fopen("/tmp/testPrint.txt", "w");
    assert(file != NULL);

    printTable(file, &table);
    fclose(file);
    freeTable(&table);

    file = fopen("/tmp/testPrint.txt", "r");
    assert(file != NULL);

    char line[100];
    // clang-format off
    fgets(line, sizeof(line), file); assert(strcmp(line, "+=======+=====+=======+\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "| col1  | col | col12 |\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "+=======+=====+=======+\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "| 12345 | pp  |   2.5 |\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "+-------+-----+-------+\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "| 1ac   | a1  |    12 |\n") == 0);
    fgets(line, sizeof(line), file); assert(strcmp(line, "+-------+-----+-------+\n") == 0);
    // clang-format on
    fclose(file);
}

int main(void)
{
    testParseNULL();
    testParseRow();
    testParseRows();
    testParseIncorrectStructure();

    testPrintTable();
    return 0;
}
