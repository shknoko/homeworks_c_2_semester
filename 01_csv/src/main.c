#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[])
{
    const char* inputFilename;
    const char* outputFilename;

    if (argc == 1) {
        inputFilename = "input.csv";
        outputFilename = "output.txt";
    } else if (argc == 2) {
        inputFilename = argv[1];
        outputFilename = "output.txt";
    } else {
        inputFilename = argv[1];
        outputFilename = argv[2];
    }

    if (strcmp(inputFilename, outputFilename) == 0) {
        return 1;
    }

    FILE* inputFile = fopen(inputFilename, "r");
    FILE* outputFile = fopen(outputFilename, "w");

    if (inputFile == NULL || outputFile == NULL) {
        if (outputFile != NULL) {
            fclose(outputFile);
        } else if (inputFile != NULL) {
            fclose(inputFile);
        }
        return 1;
    }

    Table table = { 0 };

    if (parseFile(inputFile, &table) != 0) {
        freeTable(&table);
        fclose(outputFile);
        fclose(inputFile);
        return 1;
    }

    printTable(outputFile, &table);

    freeTable(&table);
    fclose(outputFile);
    fclose(inputFile);
    return 0;
}
