
int getsize(char *inp, char end) {
    int i = 0;
    while (inp[i] != end) i++;
    return i;
}

int parse(char *inp, char **buf, char end) {
    int size = getsize(inp, end);

    *buf = realloc(*buf, (size + 1) * sizeof(char));
    (*buf)[size] = '\0';

    for (int i = 0; i < size; i++)
        (*buf)[i] = inp[i];

    return size;

}

int parse_literal(char *inp, char *literal) {
    int i = 0;
    while (literal[i] != '\0') {
        assert(inp[i] == literal[i]);
        i++;
    }
    return i;

}

int parse_number(char *inp, int *num, char end) {
    char *buf = malloc(0);
    int ind = parse(inp, &buf, end);
    (*num) = atoi(buf);
    free(buf);
    return ind;
}

