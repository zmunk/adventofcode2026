// Usage:
// #include "lib/utils.c"
// char *contents = (char*)malloc(1);
// contents = read_file("../inputs/day4.txt", contents);
char *read_file(char filename[], char *contents) {
    FILE* file = fopen(filename, "r");
    char buffer[150];
    contents[0] = '\0';
    while (fgets(buffer, sizeof(buffer), file)) {
        contents = (char*)realloc(contents, strlen(contents) + strlen(buffer) + 1);
        strcat(contents, buffer);
    }
    pclose(file);
    return contents;
}
