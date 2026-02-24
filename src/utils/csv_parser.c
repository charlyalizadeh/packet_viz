#include "../../include/utils/csv_parser.h"

unsigned int csv_width(const char *line, char sep) {
    unsigned int width;
    size_t i;

    width = 0;
    i = 0;
    while(line[i] != '\0') {
        if(line[i] == sep)
            width++;
        i++;
    }

    return width + 1;
}
int csv_parse_line(const char *line, char sep, int width,
                   char ***line_parsed_ptr) {
    size_t i;
    size_t j;
    size_t k;
    size_t start, end, len;
    int is_in_quote;
    int strip_quote;
    char **line_parsed;

    if(!*line_parsed_ptr)
        *line_parsed_ptr = malloc((width + 1) * sizeof(char *));
    line_parsed = *line_parsed_ptr;
    if(!line_parsed)
        return EXIT_FAILURE;
    line_parsed[width] = NULL;
    is_in_quote = 0;
    i = 0;
    j = 0;
    k = 0;
    strip_quote = 0;
    while(k < width) {
        if(line[i] == '"') {
            is_in_quote = !is_in_quote;
            strip_quote = 1;
        }
        if(!is_in_quote && (line[i] == sep || line[i] == '\0')) {
            start = j;
            end = i;
            if(strip_quote) {
                start++;
                end -= 2;
            }
            len = end - start;
            line_parsed[k] = malloc(len + 1);
            if(!line_parsed[k])
                return EXIT_FAILURE;
            strncpy(line_parsed[k], line + start, len);
            line_parsed[k][len] = '\0';
            j = i + 1;
            k++;
            strip_quote = 0;
        }
        if(line[i] == '\0')
            break;
        i++;
    }

    return EXIT_SUCCESS;
}
int csv_parse_file(void *dst, const char *path, char sep,
                   int (*f)(void *, char **, size_t, size_t, void *),
                   void *arg) {
    FILE *fileptr;
    char *line;
    char **line_parsed;
    size_t width;
    ssize_t nread;
    size_t size;
    size_t line_nb;

    fileptr = fopen(path, "r");
    if(!fileptr)
        return EXIT_FAILURE;
    line = NULL;
    line_parsed = NULL;
    nread = 0;
    size = 0;
    line_nb = 0;
    width = 0;
    while((nread = getline(&line, &size, fileptr)) != -1) {
        if(line_nb == 0)
            width = csv_width(line, sep);
        if(csv_parse_line(line, sep, width, &line_parsed) == EXIT_FAILURE) {
            free(line);
            free_str_array(line_parsed);
            fclose(fileptr);
            return EXIT_FAILURE;
        }
        if(f(dst, line_parsed, width, line_nb, arg) == EXIT_FAILURE) {
            free(line);
            free_str_array(line_parsed);
            fclose(fileptr);
            return EXIT_FAILURE;
        }
        for(size_t i = 0; line_parsed[i] != NULL; i++)
            free(line_parsed[i]);
        line_nb++;
    }
    free(line);
    free(line_parsed);
    fclose(fileptr);

    return EXIT_SUCCESS;
}
