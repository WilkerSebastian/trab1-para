#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_SEQ_LENGTH 100
#define DNA_CHARS "ACGT"
#define NUM_SAMPLES 100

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

// função de para ordenar o array de amostras
int compareStrings(const void* a, const void* b) {
    return strcmp((char*)a, (char*)b);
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

char* cloneString(char* string) {

    int size = strlen(string) + 1;

    char* newString = (char*)malloc(size);

    strcpy(newString, string);

    return newString;

}

int main(int argc, char** argv) {
    
    MPI_Init(&argc, &argv);

    int worldRank;
    int worldSize;

    MPI_Comm_rank(MPI_COMM_WORLD, &worldRank);
    MPI_Comm_size(MPI_COMM_WORLD, &worldSize);

    char **localDna = NULL;

    int elementsProcess;
    
    if (worldRank == 0) {

        char **dna = NULL;

        int size;

        dna = inputDna(&size);

        if (size > 0 && size % worldSize != 0) {

            printf("o numero total de elementos %d deve ser um multiplo do numero de processos %d\n", size, worldSize);
           
            MPI_Abort(MPI_COMM_WORLD, 1);

        }

        elementsProcess = (size > 0) ? size / worldSize : 0;

        MPI_Bcast(&elementsProcess, 1, MPI_INT, 0, MPI_COMM_WORLD);

        for (int i = 1; i < worldSize; ++i) 
            for (int j = 0; j < elementsProcess; ++j) {

                char* dnaIndex = dna[i * elementsProcess + j];

                MPI_Send(dnaIndex, strlen(dnaIndex) + 1, MPI_CHAR, i, 0, MPI_COMM_WORLD);

            }
        
        localDna = (char**)malloc(elementsProcess * sizeof(char*));

        for (int i = 0; i < elementsProcess; ++i) 
            localDna[i] = cloneString(dna[i]);
        
        for(int i = 0; i < size; i++) free(dna[i]);
            free(dna);

    } 
    else { 

        MPI_Bcast(&elementsProcess, 1, MPI_INT, 0, MPI_COMM_WORLD);

        localDna = (char**)malloc(elementsProcess * sizeof(char*));

        for (int i = 0; i < elementsProcess; ++i) {

            char buffer[MAX_SEQ_LENGTH + 1];

            MPI_Recv(
                buffer, MAX_SEQ_LENGTH + 1, 
                MPI_CHAR, 
                0, 
                0, 
                MPI_COMM_WORLD, 
                MPI_STATUS_IGNORE
            );
           
            localDna[i] = cloneString(buffer);

        }

    }

    MPI_Barrier(MPI_COMM_WORLD);

    double startTime = MPI_Wtime();

    int currentElement = elementsProcess;

    MPI_Comm currentComm = MPI_COMM_WORLD;

    int currentRank = worldRank;
    int currentSize = worldSize;

    while (currentSize > 1) {
        
        qsort(localDna, currentElement, sizeof(char*), compare_dna);
        
        char pivot[MAX_SEQ_LENGTH + 1];

        char localSamples[NUM_SAMPLES][MAX_SEQ_LENGTH + 1];

        if (currentElement > 0) {

            for (int i = 0; i < NUM_SAMPLES; i++) {

                int index = (i * currentElement) / NUM_SAMPLES;

                strcpy(localSamples[i], localDna[index]);

            }

        } else 
            for (int i = 0; i < NUM_SAMPLES; i++) localSamples[i][0] = '\0';
        

        char (*samples)[MAX_SEQ_LENGTH + 1] = NULL;

        int nSamples = NUM_SAMPLES * currentSize;

        if (currentRank == 0) 
            samples = malloc(nSamples * (MAX_SEQ_LENGTH + 1));
        
        MPI_Gather(localSamples, NUM_SAMPLES * (MAX_SEQ_LENGTH + 1), MPI_CHAR, 
                   samples, NUM_SAMPLES * (MAX_SEQ_LENGTH + 1), MPI_CHAR, 
                   0, currentComm);

        if (currentRank == 0) {

            qsort(samples, nSamples, MAX_SEQ_LENGTH + 1, compareStrings);

            strcpy(pivot, samples[nSamples / 2]);

            free(samples);

        }
        
        MPI_Bcast(pivot, MAX_SEQ_LENGTH + 1, MPI_CHAR, 0, currentComm);

        int countLess = 0;

        while (countLess < currentElement && strcmp(localDna[countLess], pivot) < 0) 
            countLess++;
        
        int midPoint = currentSize / 2;

        int pRank = currentRank < midPoint ? currentRank + midPoint : currentRank - midPoint;

        int sendCount = currentRank < midPoint ? currentElement - countLess : countLess;

        int recvCount;
        
        MPI_Sendrecv(
            &sendCount, 1, MPI_INT, pRank, 0, 
            &recvCount, 1, MPI_INT, pRank, 0, 
            currentComm, MPI_STATUS_IGNORE);

        char** recvBuffer = (char**)malloc(recvCount * sizeof(char*));
        
        if (currentRank < midPoint) {

            for (int i = 0; i < sendCount; i++) 
                MPI_Send(
                    localDna[countLess + i], 
                    strlen(localDna[countLess + i]) + 1, 
                    MPI_CHAR, 
                    pRank, 
                    1, 
                    currentComm
                );

            for (int i = 0; i < recvCount; i++) {

                recvBuffer[i] = (char*)malloc(MAX_SEQ_LENGTH + 1);

                MPI_Recv(
                    recvBuffer[i], 
                    MAX_SEQ_LENGTH + 1, 
                    MPI_CHAR, 
                    pRank, 
                    1, 
                    currentComm, 
                    MPI_STATUS_IGNORE
                );
            
            }

        } 
        else {

            for (int i = 0; i < recvCount; i++) {
                recvBuffer[i] = (char*)malloc(MAX_SEQ_LENGTH + 1);
                MPI_Recv(
                    recvBuffer[i],
                    MAX_SEQ_LENGTH + 1, 
                    MPI_CHAR, 
                    pRank, 
                    1, 
                    currentComm, MPI_STATUS_IGNORE);
            }

            for (int i = 0; i < sendCount; i++) 
                MPI_Send(
                    localDna[i], 
                    strlen(localDna[i]) + 1, 
                    MPI_CHAR, 
                    pRank, 
                    1, 
                    currentComm
                );

        }
        
        int keptCount = currentRank < midPoint ? countLess : currentElement - countLess;
        
        int elementCount = keptCount + recvCount;

        char** newLocalDna = (char**)malloc(elementCount * sizeof(char*));

        if (currentRank < midPoint) {

            for(int i = 0; i < keptCount; i++) 
                newLocalDna[i] = localDna[i];

            for(int i = 0; i < recvCount; i++) 
                newLocalDna[keptCount + i] = recvBuffer[i];

            for(int i = keptCount; i < currentElement; i++) 
              free(localDna[i]);

        } 
        else {

            for(int i = 0; i < keptCount; i++) 
                newLocalDna[i] = localDna[countLess + i];

            for(int i = 0; i < recvCount; i++) 
                newLocalDna[keptCount + i] = recvBuffer[i];

            for(int i = 0; i < countLess; i++) 
                free(localDna[i]);

        }
        
        free(localDna);
        free(recvBuffer);

        localDna = newLocalDna;
        currentElement = elementCount;

        int color = currentRank < midPoint ? 0 : 1;

        MPI_Comm newComm;

        MPI_Comm_split(currentComm, color, currentRank, &newComm);
        
        if (currentComm != MPI_COMM_WORLD) 
            MPI_Comm_free(&currentComm);

        currentComm = newComm;

        MPI_Comm_rank(currentComm, &currentRank);
        MPI_Comm_size(currentComm, &currentSize);

    }

    if (currentElement > 0) 
        qsort(localDna, currentElement, sizeof(char*), compare_dna);
    
    double endTime = MPI_Wtime();

    double elapsed = endTime - startTime;
    double maxElapsed;

    MPI_Reduce(&elapsed, &maxElapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    
    // pra gravar log de desempenho
    if (worldRank == 0) {

        FILE *log = fopen("performace.txt", "w");

        fprintf(log, "%f", maxElapsed);
        
        fclose(log);
        
    }

    for (int i = 0; i < worldSize; ++i) {

        MPI_Barrier(MPI_COMM_WORLD);

        if (worldRank == i) 
            for (int j = 0; j < currentElement; j++) 
                printf("%s\n", localDna[j]);
        
    }

    for (int i = 0; i < currentElement; i++) 
        free(localDna[i]);

    free(localDna);

    if (currentComm != MPI_COMM_WORLD) 
        MPI_Comm_free(&currentComm);

    MPI_Finalize();

    return 0;

}