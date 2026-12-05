extern unsigned int strlen(const char *s);

void func_01CA60(char *src, char *dst)
{
    unsigned int len;
    unsigned int i;

    len = strlen(src);
    i = 0;
    while (i < len && src[i] != 0) {
        if (src[i] == ':') {
            dst[i] = 0;
            break;
        }
        dst[i] = src[i];
        i++;
    }
    dst[len - 1] = 0;
}
