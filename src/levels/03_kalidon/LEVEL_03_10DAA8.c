/* USA LEVEL_03.REL copy of the accepted boot source src/boot/TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc.c (boot 0x01E8D940),
   placed at 0x10DAA8..+592. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
/* 0x01E8D940 -- Decompress a TJZIP stream: raw-data blocks and dictionary codes are
 * copied to the destination while updating a CRC, the read callback is installed
 * for the parsers, and the thread yields with DelayThread(0x320) when about
 * 0x168000 timer ticks pass. Returns the decompressed length, or 0 when the
 * source and destination cursors cross. Observed body 592 bytes (0x01E8D940-
 * 0x01E8DB90, no alignment word). Measured 28 November 2026: FULL_EXACT under the
 * default pinned route and gnu-ee-trial. */

typedef unsigned char u8;

extern u8 *(*D_0021F404)(u8 *lim);
extern u8 *D_0021F408;
extern unsigned D_00230040[];

extern unsigned long long GetTimerSystemTime(void);
extern void DelayThread(unsigned int micros);
extern unsigned func_10D538(u8 **src, u8 **dst, unsigned *crc);
extern void func_10D8E8(u8 **src, u8 **dst, unsigned *crc);
extern int abs(int);

unsigned TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(u8 *src, u8 *dst, unsigned srcLen,
    unsigned *crc, u8 *callbackAt, u8 *(*callback)(u8 *))
{
    u8 *srcStart;
    u8 *dstStart;
    int backwards;
    long t;
    unsigned n;
    unsigned i;
    u8 *q;

    srcStart = src;
    dstStart = dst;
    backwards = src < dst;
    *crc = 0;
    D_0021F408 = callbackAt;
    D_0021F404 = callback;
    func_10D8E8(&src, &dst, crc);
    t = GetTimerSystemTime();
    while ((unsigned)abs(src - srcStart) < srcLen) {
        if ((long)GetTimerSystemTime() > t + 0x168000) {
            DelayThread(0x320);
            t = GetTimerSystemTime();
        }
        n = func_10D538(&src, &dst, crc);
        if (n != 3 && (unsigned)abs(src - srcStart) < srcLen) {
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    *dst = *src;
                    *crc = (*crc >> 8) ^ D_00230040[*src ^ (*crc & 0xFF)];
                    src++;
                    q = src;
                    if (D_0021F404 != 0) {
                        if (D_0021F408 != 0 && q >= D_0021F408 - 0x20) {
                            D_0021F408 = D_0021F404(D_0021F408);
                        }
                    }
                    dst++;
                }
            } else {
                func_10D8E8(&src, &dst, crc);
            }
        }
        if (backwards != (src < dst)) {
            return 0;
        }
    }
    *crc = ~*crc;
    return abs(dst - dstStart);
}
