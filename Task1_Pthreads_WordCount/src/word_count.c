#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_LEN 100

typedef struct {
    char word[MAX_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int wordCount = 0;

char *text;
long size;
int threads;

pthread_mutex_t lock;

void cleanWord(char *w) {
    char temp[MAX_LEN];
    int j = 0;

    for (int i = 0; w[i] != '\0'; i++) {
        if (isalnum((unsigned char)w[i])) {
            temp[j++] = tolower((unsigned char)w[i]);
        }
    }

    temp[j] = '\0';
    strcpy(w, temp);
}

void addWord(char *w) {
    cleanWord(w);

    if (strlen(w) == 0) return;

    pthread_mutex_lock(&lock);

    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, w) == 0) {
            words[i].count++;
            pthread_mutex_unlock(&lock);
            return;
        }
    }

    strcpy(words[wordCount].word, w);
    words[wordCount].count = 1;
    wordCount++;

    pthread_mutex_unlock(&lock);
}

void *worker(void *arg) {
    int id = *(int *)arg;

    long start = id * size / threads;
    long end = (id + 1) * size / threads;

    if (start > 0) {
        while (start < size && !isspace((unsigned char)text[start - 1])) {
            start++;
        }
    }

    if (end < size) {
        while (end < size && !isspace((unsigned char)text[end])) {
            end++;
        }
    }

    char word[MAX_LEN];
    int k = 0;

    for (long i = start; i < end; i++) {
        if (isspace((unsigned char)text[i])) {
            word[k] = '\0';
            addWord(word);
            k = 0;
        } else {
            if (k < MAX_LEN - 1) {
                word[k++] = text[i];
            }
        }
    }

    word[k] = '\0';
    addWord(word);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <thread_count>\n", argv[0]);
        return 1;
    }

    threads = atoi(argv[2]);

    if (threads <= 0) {
        printf("Invalid thread count\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "r");

    if (!f) {
        printf("File not found\n");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);

    text = malloc(size + 1);

    if (!text) {
        printf("Memory allocation failed\n");
        fclose(f);
        return 1;
    }

    fread(text, 1, size, f);
    text[size] = '\0';
    fclose(f);

    pthread_t t[threads];
    int ids[threads];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < threads; i++) {
        ids[i] = i;
        pthread_create(&t[i], NULL, worker, &ids[i]);
    }

    for (int i = 0; i < threads; i++) {
        pthread_join(t[i], NULL);
    }

    FILE *out = fopen("6CS005_Portfolio/Task1_Pthreads_WordCount/output/result.txt", "w");

    for (int i = 0; i < wordCount; i++) {
        fprintf(out, "%s : %d\n", words[i].word, words[i].count);
    }

    fclose(out);

    pthread_mutex_destroy(&lock);
    free(text);

    printf("Done! Check output/result.txt\n");

    return 0;
}
