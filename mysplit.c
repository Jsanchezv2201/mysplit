#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <linux/limits.h>

void
usage(void)
{
    fprintf(stderr, "usage: mysplit N file\n");
    exit(EXIT_FAILURE);
}

long
tonumber(char *s)
{
    char *endptr;
    long n;

    errno = 0;
    n = strtol(s, &endptr, 10);
    if (errno != 0 || *endptr != '\0' || n <= 0) {
        return -1;
    }
    return n;
}

int
main(int argc, char *argv[])
{
    FILE *input, *output;
    long n;
    int count = 0;
    char output_name[PATH_MAX];
    char *buffer;
    size_t bytes_read;
    int ret;

    if (argc != 3) {
        usage();
    }

    n = tonumber(argv[1]);
    if (n == -1) {
        fprintf(stderr, "mysplit: invalid value for N\n");
        exit(EXIT_FAILURE);
    }

    input = fopen(argv[2], "rb");
    if (input == NULL) {
        fprintf(stderr, "mysplit: cannot open file '%s': %s\n", 
                argv[2], strerror(errno));
        exit(EXIT_FAILURE);
    }

    buffer = malloc(n);
    if (buffer == NULL) {
        fprintf(stderr, "mysplit: out of memory\n");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    while ((bytes_read = fread(buffer, 1, n, input)) > 0) {
        ret = snprintf(output_name, sizeof(output_name), 
                      "%03d%s", count, argv[2]);
        
        if (ret < 0 || ret >= (int)sizeof(output_name)) {
            fprintf(stderr, "mysplit: output filename too long\n");
            free(buffer);
            fclose(input);
            exit(EXIT_FAILURE);
        }

        output = fopen(output_name, "wb");
        if (output == NULL) {
            fprintf(stderr, "mysplit: cannot create file '%s': %s\n", 
                    output_name, strerror(errno));
            free(buffer);
            fclose(input);
            exit(EXIT_FAILURE);
        }

        if (fwrite(buffer, 1, bytes_read, output) != bytes_read) {
            fprintf(stderr, "mysplit: write failed on '%s': %s\n", 
                    output_name, strerror(errno));
            fclose(output);
            free(buffer);
            fclose(input);
            exit(EXIT_FAILURE);
        }

        if (fclose(output) != 0) {
            fprintf(stderr, "mysplit: close failed on '%s': %s\n", 
                    output_name, strerror(errno));
            free(buffer);
            fclose(input);
            exit(EXIT_FAILURE);
        }

        count++;
    }

    if (ferror(input)) {
        fprintf(stderr, "mysplit: read failed on '%s': %s\n", 
                argv[2], strerror(errno));
        free(buffer);
        fclose(input);
        exit(EXIT_FAILURE);
    }

    free(buffer);
    fclose(input);
    return EXIT_SUCCESS;
}
