/* Copy ASCII text to dst in lowercase and return the byte after its NUL. */
extern unsigned int strlen(const char *);

char *func_01C9C0(const char *src, char *dst)
{
    unsigned int n = strlen(src) + 1;
    unsigned int i;

    for (i = 0; i < n - 1 && src[i] != 0; i++) {
        unsigned char c = src[i];
        if ((unsigned int)(c - 'A') < 26) {
            dst[i] = c + 0x20;
        } else {
            dst[i] = c;
        }
    }
    dst[n - 1] = 0;
    return &dst[n];
}
