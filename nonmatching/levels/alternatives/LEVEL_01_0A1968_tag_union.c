/* USA LEVEL_01.REL at 0x0A1968, 184 bytes.
 * The tag union combines the two DMA tag halves into a quadword. Pinned
 * GCC and gnu-ee-trial link 176 bytes with 46 differing words and first
 * difference +0x00 at all 20 reviewed sites. The compiler stages the tag
 * on the stack and emits a quadword load and store. Reopen with a proven
 * compiler form for constructing the tag directly in a register.
 * No matching credit.
 */

typedef unsigned int QW __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    QW q;
} QWdata;

typedef struct {
    unsigned int v;
} __attribute__((packed)) U32u;

QWdata *func_0A1968(QWdata *dl, unsigned int addr,
                    VEC4 *src, unsigned int count)
{
    union {
        QW value;
        struct {
            unsigned long long low;
            unsigned long long high;
        } halves;
    } header;
    U32u z;
    unsigned int i;
    U32u *p;

    z.v = 0;
    header.halves.low = (count + 1) | 0x10000000u;
    header.halves.high = 0;
    dl->q = header.value;
    dl++;
    p = (U32u *)dl;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    ((unsigned int *)dl)[3] = (count << 16) | (addr | 0x6C000000);
    dl++;
    for (i = 0; i < count; i++) {
        *(QW *)dl = *(QW *)&src[i];
        dl++;
    }
    return dl;
}
