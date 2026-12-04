/* USA LEVEL_01.REL at 0x0A1968, 184 bytes at each of 20 sites.
 * Adapted from the retained boot SYSTEM_BuildUploadVecs body. Four GPR
 * arguments provide the write cursor, VIF destination, input and count.
 * Pinned GCC and gnu-ee-trial link 152 bytes with 43 differing words, first
 * at +0x00. The typed copy emits lq/sq and the packed word copies recover
 * the unaligned transfers in the VIF header. Reopen when a qualified form
 * constructs the DMA tag in a register for the initial quadword store.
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
    U32u z;
    unsigned int i;
    U32u *p;

    z.v = 0;
    *(unsigned long long *)dl = (long long)(int)((count + 1u) | 0x10000000u);
    ((unsigned long long *)dl)[1] = 0;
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
