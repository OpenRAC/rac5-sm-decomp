/*
 * Isolated SN link, pinned (-O2 -G0). 480 bytes for a 464-byte body.
 * 109 differing words, first at +0x0.
 * Recover the common base for the paired 256-word banks and the
 * setup-state types.
 */
/* USA boot: select table banks and publish the active decoder setup. */
typedef struct {
    unsigned int header_units;
    unsigned int minimum_bits;
    unsigned int mode;
    unsigned int maximum_bits;
    unsigned int table;
    unsigned int scale;
    unsigned int bias;
} DecoderSetup;

extern unsigned int D_01FD3AE4, D_01EFB080, D_01EFC0D0;
extern unsigned int D_01EFB0A0[256], D_01EFB4A0[256];
extern unsigned int D_01EFB8A0[256], D_01EFBCA0[256];
extern unsigned int D_01FD3AD0, D_01FD3AD4, D_01FD3AD8, D_01FD3ADC;
extern unsigned int D_01FD3AE0, D_01FD3AE8, D_01FD3AEC;

static __inline__ void switch_banks(void)
{
    unsigned int *first, *second, tmp;
    int words;

    first = D_01EFBCA0;
    second = D_01EFB0A0;
    for (words = 256; words != 0; --words) {
        tmp = *second;
        *second++ = *first;
        *first++ = tmp;
    }
    first = D_01EFB4A0;
    second = D_01EFB8A0;
    for (words = 256; words != 0; --words) {
        tmp = *second;
        *second++ = *first;
        *first++ = tmp;
    }
}

void func_01EAB610(unsigned int flags, const unsigned int *size,
                    unsigned int unit_bytes, const void *caller_context,
                    const DecoderSetup *setup, unsigned int *payload_bytes)
{
    unsigned int bits;

    D_01FD3AE4 = 0;
    D_01EFB080 = *size;
    if (flags & 0x10000U) {
        if (D_01EFC0D0 != 1) {
            D_01EFC0D0 = 1;
            switch_banks();
        }
    } else if (D_01EFC0D0 != 0) {
        D_01EFC0D0 = 0;
        switch_banks();
    }

    D_01FD3AD0 = setup->scale;
    *payload_bytes = *size - unit_bytes * setup->header_units;
    D_01FD3AD4 = setup->bias;
    D_01FD3AE8 = setup->mode;
    D_01FD3AEC = setup->table;
    bits = setup->maximum_bits;
    if (bits < setup->minimum_bits)
        bits = setup->minimum_bits;
    D_01FD3AE0 = bits;
    D_01FD3AD8 = 1U << (bits & 31);
    D_01FD3ADC = D_01FD3AD8 - 1;
}
