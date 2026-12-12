/* USA boot 0x01ECC060, 264 bytes.
 * Buffered write callback with a separate flush operation.
 * Measured 12 December 2026 (sdk991111sq, -O2 -G0 -fno-gcse, GNU assembler):
 * all 264 bytes are exact; 33 of 66 words without the option. The default
 * route gives 48 of 66.
 * Rebuilt tools; unaccepted witness. */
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
