/* USA SCUS_976.15 boot: dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata, 0x01E93E78.
 * Observed body: 60 bytes (the 72 byte interval ends with 12 bytes after the last
 * return: one zero word, a lone store to the list cursor and another zero word,
 * which are not claimed).
 * Measured 29 November 2026: compiled 44 bytes versus 60 retail under pinned (0 of
 * 15 words equal at the same positions; independent SN link: 7 of 60 bytes equal,
 * first difference at byte 2, same under gnu-ee-trial; the tail that advances the list is the
 * same).
 * Not exact; no complete-program gate, promotion or C matching credit.
 * Reconstructed from the retail boot. It writes a DMA call tag (0x50000000 in the
 * first word, the target address in the second word, the rest zero) at the
 * pending tag slot of the display list, then makes the current write position the
 * new pending tag slot and advances the position by 0x10 bytes.
 * Remaining difference: retail builds the 128-bit tag in a register with a chain
 * of 64-bit shifts and ors and stores it with one quadword store; here it is two
 * doubleword stores. The pinned cc1 refuses every 128-bit (TImode) computed value
 * ("unsupported wide integer operation"), and a quadword assembled in a stack
 * temporary adds a frame and loads. Reopen when a source shape that makes the
 * pinned compiler compute a TImode value in registers is found.
 */
typedef struct {
    char pad0[4];
    unsigned char *cur;
    unsigned long long *tag;
} DLIB_DISPLIST;

typedef struct {
    unsigned int w[4];
} QWdata;

void dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata(DLIB_DISPLIST *displist,
                                                       QWdata *data) {
    unsigned long long *t = displist->tag;

    t[0] = 0x50000000ULL | ((unsigned long long)(unsigned int)data << 32);
    t[1] = 0;
    displist->tag = (unsigned long long *)displist->cur;
    displist->cur = displist->cur + 0x10;
}
