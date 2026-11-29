/* USA SCUS_976.15 boot: SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui, 0x01E84D00.
 * Observed body: 184 bytes (it fills its interval).
 * Measured 29 November 2026: compiled 168 bytes versus 184 retail under pinned
 * (0 of 46 words equal at the same positions); independent SN link: 30 of 184 bytes
 * equal, first difference at byte 0, same under gnu-ee-trial. Profiles tried: pinned.
 * Not exact; no complete-program gate, promotion or C matching credit.
 * Reconstructed from the retail boot. It writes a chain header quadword (count
 * plus one quadwords, id 1), then an unpack header quadword (three zero words and
 * a word made of the count in the high half, the 0x6C unpack command and the
 * destination address), then copies count quadwords from the vector array, and
 * returns the advanced write pointer.
 * Source shapes that mattered: the three zero words are copied unaligned from one
 * zeroed stack word (a packed 4-byte struct), which reproduces the lwl/lwr/swl/swr
 * sequence; the last word of the unpack header is a plain aligned word store.
 * Remaining difference: retail builds the 128-bit chain header in a register with
 * a chain of 64-bit shifts and ors and stores it with one quadword store, and keeps
 * a copy of the count in a scratch register before that; here the header is two
 * doubleword stores. The pinned cc1 refuses 128-bit computed values. Reopen when a
 * source shape that makes the pinned compiler compute a TImode value in registers
 * is found.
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

QWdata *SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(QWdata *dl, unsigned int addr,
                                                    VEC4 *src, unsigned int count) {
    U32u z;
    unsigned int i;
    U32u *p;

    z.v = 0;
    *(unsigned long long *)dl = (count + 1) | 0x10000000;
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
