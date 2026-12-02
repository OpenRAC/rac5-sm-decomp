/* USA boot 01EC614C.
 * Pinned -O2 -G0 links 172 section bytes with 37 differing words, first at
 * +0x0. The function starts four bytes late and spans 168 bytes.
 * The 32-byte threshold and both 16-byte alignment checks gate the wide copy.
 * Resolve the four-byte entry alignment and recover the per-quadword cursor
 * schedule before retrying.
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
    while (length-- != 0)
        *destination++ = *source++;
}

void *memcpy(void *destination, const void *source, unsigned int length)
{
    copy_forward(destination, source, length);
    return destination;
}
