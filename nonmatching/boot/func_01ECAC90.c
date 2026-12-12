/* USA boot 0x01ECAC90, 264 bytes.
 * Buffered write callback with a separate flush operation.
 * Measured 12 December 2026 (sdk991111sq, -O2 -G0 -fno-gcse, GNU assembler):
 * all 264 bytes are exact; 33 of 66 words without the option. The default
 * route gives 48 of 66.
 * Rebuilt tools; unaccepted witness. */
extern int write(int fd, const void *buffer, int size);

extern unsigned char D_01FE3048[128];
extern int D_01EFEAC0;
extern unsigned char *D_01EFEAC4;

int func_01ECAC90(int fd, const unsigned char *source, unsigned int size, int flush)
{
    unsigned int i;
    if (flush == 1) {
        int result = write(fd, D_01FE3048, D_01EFEAC0);
        D_01EFEAC0 = 0;
        D_01EFEAC4 = D_01FE3048;
        return result;
    }

    for (i = 0; i < size; i++) {
        *D_01EFEAC4 = source[i];
        D_01EFEAC4++;
        if (++D_01EFEAC0 >= 128) {
            int result = write(fd, D_01FE3048, D_01EFEAC0);
            D_01EFEAC4 = D_01FE3048;
            D_01EFEAC0 = 0;
            if (result == 0)
                return 0;
        }
    }
    return i;
}
