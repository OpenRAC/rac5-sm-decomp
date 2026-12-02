/* USA boot 01EC61F8.
 * Pinned -O2 -G0 links 244 of 252 bytes with 60 differing words, first at
 * +0x8.
 * Only an overlapping destination above the source takes the backwards byte
 * loop. Retry after recovering the direction branch and the two forward copy
 * cursors.
 */
typedef unsigned int CopyQuadword __attribute__((mode(TI)));
typedef unsigned long long CopyDoubleword;

/* The wide path assumes the alignment checked here and the target copy ABI. */
static inline void copy_forward(unsigned char *destination, const unsigned char *source,
                                unsigned int length)
{
    if (length >= 32 && (((unsigned int)destination | (unsigned int)source) & 15) == 0) {
        do {
            *(CopyQuadword *)destination = *(const CopyQuadword *)source;
            *(CopyQuadword *)(destination + 16) = *(const CopyQuadword *)(source + 16);
            destination += 32;
            source += 32;
            length -= 32;
        } while (length >= 32);

        while (length >= 8) {
            *(CopyDoubleword *)destination = *(const CopyDoubleword *)source;
            destination += 8;
            source += 8;
            length -= 8;
        }
    }
    --length;
    while ((int)length != -1) {
        *destination++ = *source++;
        --length;
    }
}

void *memmove(void *destination, const void *source, unsigned int length)
{
    unsigned char *out = destination;
    const unsigned char *in = source;

    if ((unsigned int)in < (unsigned int)out &&
        (unsigned int)out < (unsigned int)in + length) {
        out += length;
        in += length;
        --length;
        while ((int)length != -1) {
            *--out = *--in;
            --length;
        }
    } else {
        copy_forward(out, in, length);
    }
    return destination;
}
