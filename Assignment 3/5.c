#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 4
#define READ_BLOCK 128

typedef struct {
    char **data;
    size_t count;
    size_t limit;
} TextBuffer;

void die(const char *msg) {
    fprintf(stderr, "Fatal error: %s\n", msg);
    exit(1);
}

void initTextBuffer(TextBuffer *tb) {
    tb->count = 0;
    tb->limit = START_CAPACITY;
    tb->data = (char **)malloc(tb->limit * sizeof(char *));
    if (!tb->data) die("Could not allocate buffer");
}

void growIfNeeded(TextBuffer *tb, size_t need) {
    if (tb->limit >= need) return;

    size_t newLimit = tb->limit;
    while (newLimit < need) newLimit *= 2;

    char **newData = realloc(tb->data, newLimit * sizeof(char *));
    if (!newData) die("Reallocation failed");

    tb->data = newData;
    tb->limit = newLimit;
}

void addLineAt(TextBuffer *tb, size_t pos, const char *text) {
    if (pos > tb->count) return;

    growIfNeeded(tb, tb->count + 1);

    if (pos < tb->count) {
        memmove(&tb->data[pos + 1], &tb->data[pos],
                (tb->count - pos) * sizeof(char *));
    }

    char *copy = malloc(strlen(text) + 1);
    if (!copy) die("Could not allocate memory for text");
    strcpy(copy, text);

    tb->data[pos] = copy;
    tb->count++;
}

void removeLine(TextBuffer *tb, size_t pos) {
    if (pos >= tb->count) return;

    free(tb->data[pos]);

    if (pos + 1 < tb->count) {
        memmove(&tb->data[pos], &tb->data[pos + 1],
                (tb->count - pos - 1) * sizeof(char *));
    }

    tb->count--;
}

void showBuffer(const TextBuffer *tb) {
    for (size_t i = 0; i < tb->count; i++) {
        printf("%4zu: %s\n", i + 1, tb->data[i]);
    }
}

void compressMemory(TextBuffer *tb) {
    if (tb->limit == tb->count) return;

    char **shrunk = realloc(tb->data, tb->count * sizeof(char *));
    if (!shrunk) die("Shrink failed");

    tb->data = shrunk;
    tb->limit = tb->count;
}

void clearBuffer(TextBuffer *tb) {
    for (size_t i = 0; i < tb->count; i++) {
        free(tb->data[i]);
    }

    free(tb->data);
    tb->data = NULL;
    tb->count = tb->limit = 0;
}

char *readDynamic(FILE *fp) {
    if (!fp) return NULL;

    size_t cap = READ_BLOCK;
    size_t len = 0;

    char *buf = malloc(cap);
    if (!buf) die("Could not allocate reading buffer");

    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n') break;

        if (len + 1 >= cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if (!tmp) { free(buf); die("read buffer realloc failed"); }
            buf = tmp;
        }

        buf[len++] = (char)c;
    }

    if (len == 0 && c == EOF) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    return realloc(buf, len + 1);
}

int saveText(const TextBuffer *tb, const char *fname) {
    FILE *fp = fopen(fname, "w");
    if (!fp) return -1;

    for (size_t i = 0; i < tb->count; i++) {
        fprintf(fp, "%s\n", tb->data[i]);
    }

    fclose(fp);
    return 0;
}

int loadText(TextBuffer *tb, const char *fname) {
    FILE *fp = fopen(fname, "r");
    if (!fp) return -1;

    for (size_t i = 0; i < tb->count; i++) {
        free(tb->data[i]);
    }

    tb->count = 0;

    char *line;
    while ((line = readDynamic(fp)) != NULL) {
        growIfNeeded(tb, tb->count + 1);
        tb->data[tb->count++] = line;
    }

    fclose(fp);
    return 0;
}