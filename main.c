#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

long long startSeconds = 0;
long long startNanoseconds = 0;
long long endSeconds = 0;
long long endNanoseconds = 0;

void startTimer(){
    struct timespec now;
    timespec_get(&now, TIME_UTC);
    startSeconds = (long long)now.tv_sec;
    startNanoseconds = (long long)now.tv_nsec;
}

double endTimer(){
    struct timespec now;
    timespec_get(&now, TIME_UTC);
    endSeconds = (long long)now.tv_sec;
    endNanoseconds = (long long)now.tv_nsec;
    long long diff = endSeconds - startSeconds;
    long long diffNano = endNanoseconds - startNanoseconds;
    return (double)diff + ((double)diffNano / 1000000000.0);
}


int main(){

    int BASE_REALLOC = 8;
    int START_REALLOC = BASE_REALLOC;
    int BASE = 4;
    int START = BASE;
    int REPS_REALLOC = 10000;
    int REPS = 100;

    printf("Running all tests with %i trials in each test.\n\n", REPS);

    printf("--- Calloc Tests ---\n");
    for(int size = START; size <= START * 524288; size *= BASE){
        char** p = (char**)calloc(REPS, sizeof(char*));
        startTimer();
        for(int k=0;k<REPS;k++){
            p[k] = (char*)calloc(size, 1);
        }
        printf("Size %i: %f\n", size, endTimer());
        for(int k=0;k<REPS;k++){
            free(p[k]);
        }
    }
    
    printf("\n--- Free Tests ---\n");
    for(int size = START; size <= START * 524288; size *= BASE){
        char** p = (char**)calloc(REPS, sizeof(char*));
        for(int k=0;k<REPS;k++){
            p[k] = (char*)calloc(size, 1);
        }
        startTimer();
        for(int k=0;k<REPS;k++){
            free(p[k]);
        }
        printf("Size %i: %f\n", size, endTimer());
    }

    printf("\n--- Realloc and Free Tests ---\n");

    int i = 1, j = 1;
    for(int start = START_REALLOC; start <= START_REALLOC * 32768; start *= BASE_REALLOC){
        j = 1;
        for(int end = START_REALLOC; end <= START_REALLOC * 32768; end *= BASE_REALLOC){
            char** p = (char**)calloc(REPS_REALLOC, sizeof(char*));
            for(int k=0;k<REPS_REALLOC;k++){
                p[k] = (char*)calloc(start, 1);
            }
            startTimer();
            for(int k=0;k<REPS_REALLOC;k++){
                p[k] = (char*)realloc(p[k], end);
                free(p[k]); // optional, though for lots of big pointers it will crash
            }
            printf("%i^%i->%i^%i: %8f    ", BASE_REALLOC, i, BASE_REALLOC, j, endTimer());
            j++;
        }
        printf("\n");
        i++;
    }
    printf("\n");

    return 0;
}
