extern void *memcpy(void *destination, const void *source, unsigned int size);
extern unsigned int strlen(const char *string);
extern int sprintf(char *destination, const char *format, ...);

/* Build the NUL-separated argument strings for the HDD module load. */
int func_01EBDC90(char *arguments, int option_o, int option_n)
{
    char *cursor;

    memcpy(arguments, "-o", sizeof("-o"));
    cursor = arguments + (strlen(arguments) + 1);
    sprintf(cursor, "%d", option_o);
    cursor += strlen(cursor) + 1;
    memcpy(cursor, "-n", sizeof("-n"));
    cursor += strlen(cursor) + 1;
    sprintf(cursor, "%d", option_n);
    cursor += strlen(cursor);

    return cursor - arguments + 1;
}
