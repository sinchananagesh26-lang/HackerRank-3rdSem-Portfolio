
#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* readline();
char* ltrim(char*);
char* rtrim(char*);

int parse_int(char*);

#define TABLE_SIZE 20011

typedef struct Node {
    char* key;
    int count;
    struct Node* next;
} Node;

// Hash function
unsigned long hashFunction(char* str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % TABLE_SIZE;
}

// Matching Strings function
int* matchingStrings(int stringList_count, char** stringList,
                     int queries_count, char** queries,
                     int* result_count) {

    Node* table[TABLE_SIZE] = {NULL};

    *result_count = queries_count;

    int* result = malloc(queries_count * sizeof(int));

    if (result == NULL) {
        return NULL;
    }

    // Count occurrences of each string
    for (int i = 0; i < stringList_count; i++) {

        unsigned long index = hashFunction(stringList[i]);

        Node* current = table[index];

        while (current != NULL) {

            if (strcmp(current->key, stringList[i]) == 0) {
                current->count++;
                break;
            }

            current = current->next;
        }

        if (current == NULL) {

            Node* newNode = malloc(sizeof(Node));

            newNode->key = malloc(strlen(stringList[i]) + 1);

            strcpy(newNode->key, stringList[i]);

            newNode->count = 1;
            newNode->next = table[index];

            table[index] = newNode;
        }
    }

    // Find frequency of each query
    for (int i = 0; i < queries_count; i++) {

        unsigned long index = hashFunction(queries[i]);

        Node* current = table[index];

        result[i] = 0;

        while (current != NULL) {

            if (strcmp(current->key, queries[i]) == 0) {
                result[i] = current->count;
                break;
            }

            current = current->next;
        }
    }

    // Free allocated memory
    for (int i = 0; i < TABLE_SIZE; i++) {

        Node* current = table[i];

        while (current != NULL) {

            Node* temp = current;
            current = current->next;

            free(temp->key);
            free(temp);
        }
    }

    return result;
}

int main()
{
    FILE* fptr = fopen(getenv("OUTPUT_PATH"), "w");

    int stringList_count = parse_int(ltrim(rtrim(readline())));

    char** stringList = malloc(stringList_count * sizeof(char*));

    for (int i = 0; i < stringList_count; i++) {
        char* stringList_item = readline();
        *(stringList + i) = stringList_item;
    }

    int queries_count = parse_int(ltrim(rtrim(readline())));

    char** queries = malloc(queries_count * sizeof(char*));

    for (int i = 0; i < queries_count; i++) {
        char* queries_item = readline();
        *(queries + i) = queries_item;
    }

    int res_count;

    int* res = matchingStrings(
        stringList_count,
        stringList,
        queries_count,
        queries,
        &res_count
    );

    for (int i = 0; i < res_count; i++) {
        fprintf(fptr, "%d", *(res + i));

        if (i != res_count - 1) {
            fprintf(fptr, "\n");
        }
    }

    fprintf(fptr, "\n");

    fclose(fptr);

    free(res);

    for (int i = 0; i < stringList_count; i++) {
        free(stringList[i]);
    }

    for (int i = 0; i < queries_count; i++) {
        free(queries[i]);
    }

    free(stringList);
    free(queries);

    return 0;
}

char* readline() {
    size_t alloc_length = 1024;
    size_t data_length = 0;

    char* data = malloc(alloc_length);

    if (data == NULL) {
        return NULL;
    }

    while (true) {
        char* cursor = data + data_length;

        char* line = fgets(cursor, alloc_length - data_length, stdin);

        if (!line) {
            break;
        }

        data_length += strlen(cursor);

        if (data_length < alloc_length - 1 ||
            data[data_length - 1] == '\n') {
            break;
        }

        alloc_length <<= 1;

        char* temp = realloc(data, alloc_length);

        if (!temp) {
            free(data);
            return NULL;
        }

        data = temp;
    }

    if (data_length > 0 && data[data_length - 1] == '\n') {
        data[data_length - 1] = '\0';
    }

    return data;
}

char* ltrim(char* str) {
    if (!str) {
        return NULL;
    }

    while (*str && isspace((unsigned char)*str)) {
        str++;
    }

    return str;
}

char* rtrim(char* str) {
    if (!str) {
        return NULL;
    }

    if (!*str) {
        return str;
    }

    char* end = str + strlen(str) - 1;

    while (end >= str && isspace((unsigned char)*end)) {
        end--;
    }

    *(end + 1) = '\0';

    return str;
}

int parse_int(char* str) {
    char* endptr;

    int value = strtol(str, &endptr, 10);

    if (endptr == str || *endptr != '\0') {
        exit(EXIT_FAILURE);
    }

    return value;
}
