#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BYTES_PER_LINE 16

int main(int argc, char *argv[]) {
    FILE *file;
    unsigned char buffer[BYTES_PER_LINE];
    size_t bytesRead;
    unsigned int offset = 0;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while ((bytesRead = fread(buffer, 1, BYTES_PER_LINE, file)) > 0) {
        size_t i;

        printf("%08x ", offset);

        for (i = 0; i < BYTES_PER_LINE; i++) {
            if (i < bytesRead) {
                printf("%02x ", buffer[i]);
            } else {
                printf("   ");
            }
        }

        printf("|");

        for (i = 0; i < bytesRead; i++) {
            if (isprint(buffer[i])) {
                printf("%c", buffer[i]);
            } else {
                printf(".");
            }
        }

        printf("|\n");

        offset += bytesRead;
    }

    fclose(file);

    return 0;
}
