
int parse_literal(char *inp, char *literal) {
    int i = 0;
    while (literal[i] != '\0') {
        if (inp[i] != literal[i]) {

            char *received = malloc(i + 2);
            received[i + 1] = '\0';
            strncpy(received, inp, i + 1);

            printf("Failed to parse literal\n");
            printf("Expected: '%s'\n", literal);
            printf("Received: '%s'\n", received);

            free(received);

            exit(1);
        }
        i++;
    }
    return i;
}

int getsize(char *inp, char *end) {
    int i = 0;
    while (true) {
        int j = 0;
        while (end[j]) {
            if (inp[i] == end[j]) return i;
            j++;
        }
        i++;
    }
    return i;
}

int parse(char *inp, char **buf, char *end) {
    int size = getsize(inp, end);
    *buf = realloc(*buf, (size + 1) * sizeof(char));
    (*buf)[size] = '\0';
    for (int i = 0; i < size; i++)
        (*buf)[i] = inp[i];
    return size;
}

int parse_int(char *inp, int *num, char *end) {
    char *buf = malloc(0);
    int ind = parse(inp, &buf, end);
    (*num) = atoi(buf);
    free(buf);
    return ind;
}
