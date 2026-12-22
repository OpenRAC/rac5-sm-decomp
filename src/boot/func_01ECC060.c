/* RAC5 role
 * Symbol: func_01ECC060
 * Name: WriteBuffered
 * Kind: descriptive
 * Subsystem: C library / Formatted output
 * Confidence: high
 * Behavior: Collects output bytes in a 128-byte buffer and writes them to the
 *   descriptor whenever it is full. With the flush argument set to 1, writes
 *   what is left instead and returns the write result. Otherwise returns the
 *   number of bytes taken, or 0 when a write returns 0.
 * Evidence: _vfiprintf_r calls this body for every piece of formatted text. The
 *   count and the cursor are kept between calls.
 * Scope: SCUS_976.15, BOOT 0x01ECC060, one placement
 */

/* USA boot 0x01ECC060, 264 bytes. The same code stands twice in the boot
 * program, once for each formatter.
 */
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
