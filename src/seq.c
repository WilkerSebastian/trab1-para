#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_SEQ_LENGTH 100
#define DNA_CHARS "ACGT"

void generate_dna_sequence(char* seq, int length) {

    for (int i = 0; i < length; i++) {
        seq[i] = DNA_CHARS[rand() % 4];
    }

    seq[length] = '\0';

}

int compare_dna(const void* a, const void* b) {
    char** str_a = (char**)a;
    char** str_b = (char**)b;
    return strcmp(*str_a, *str_b);
}

void sequential_sort(char** data, int n) {
    qsort(data, n, sizeof(char*), compare_dna);
}

char** inputDna(int* size) {

    int n = 10;

    char** dna = (char**)malloc(n * sizeof(char*));

    (*size) = 0;

    char c = '\0';

    int i = 0;

    char buffer[MAX_SEQ_LENGTH];

    while (c != EOF) {

        if (*size >= n) {

            n *= 2;

            char **new_dna = (char**)realloc(dna, n * sizeof(char*));

            dna = new_dna;

        }

        c = getchar();   

        if (c == '\n' || c == EOF) {

            buffer[i] = '\0';

            dna[*size] = (char*)malloc(strlen(buffer) + 1);

            strcpy(dna[*size], buffer);

            (*size)++;

            i = 0;

            if (c == EOF)
                break;

        }
        else  {

            buffer[i] = c;
            i++;

        }

    }

    return dna;

}

int main(int argc, char const *argv[]) {
    
    int size;

    char **dna = NULL;

    dna = inputDna(&size);

    clock_t start, end;
    double cpuTime;

    start = clock();

    sequential_sort(dna, size);

    end = clock();

    cpuTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    FILE *log = fopen("performace.txt", "w");

    fprintf(log, "%f", cpuTime);
        
    fclose(log);

    for (size_t i = 0; i < size; i++)
        printf("%s\n", dna[i]);

    for (int i = 0; i < size; i++) 
        free(dna[i]); 

    free(dna); 

    return 0;

}
