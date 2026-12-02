/* Buffered write callback with a separate flush operation. */
extern int write(int fd, const void *buffer, int size);

extern unsigned char D_01FE30C8[128];
extern int D_01EFEAC8;
extern unsigned char *D_01EFEACC;

int func_01ECC060(int fd, const unsigned char *source, unsigned int size, int flush)
{
    unsigned int i;
    if (flush == 1) {
        int result = write(fd, D_01FE30C8, D_01EFEAC8);
        D_01EFEAC8 = 0;
        D_01EFEACC = D_01FE30C8;
        return result;
    }

    for (i = 0; i < size; i++) {
        *D_01EFEACC = source[i];
        D_01EFEACC++;
        if (++D_01EFEAC8 >= 128) {
            int result = write(fd, D_01FE30C8, D_01EFEAC8);
            D_01EFEACC = D_01FE30C8;
            D_01EFEAC8 = 0;
            if (result == 0)
                return 0;
        }
    }
    return i;
}
