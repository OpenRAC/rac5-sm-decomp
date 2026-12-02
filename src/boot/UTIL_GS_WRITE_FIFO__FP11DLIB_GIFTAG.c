/* DLIB_GIFTAG storage view derived from the retail tag loads and packet copy. */
typedef unsigned long long u64;
typedef unsigned int QW __attribute__((mode(TI)));
typedef union {
    u64 low_doubleword;
    unsigned short low_halfword;
    QW quadword;
} DLIB_GIFTAG;

void UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG(DLIB_GIFTAG *tag) {
    int done = 0;
    int n;
    int i;
    while (done != 1) {
        u64 t = tag->low_doubleword;
        if ((t & 0x0C00000000000000ULL) == 0) {
            n = (int)((t & 0x7FFF) * (t >> 60) + 1);
        } else {
            n = (tag->low_halfword & 0x7FFF) + 1;
        }
        {
            DLIB_GIFTAG *src = tag;
            for (i = 0; i < n; i++) {
                *(volatile QW *)0x10006000 = src[i].quadword;
            }
        }
        if (tag->low_doubleword & 0x8000) {
            done = 1;
        } else {
            tag = (DLIB_GIFTAG *)((char *)tag + n * 16);
        }
    }
}
