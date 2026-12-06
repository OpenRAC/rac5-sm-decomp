/* USA FRONTEND.REL:0x001550, 696-byte C alternative (6 December 2026); no matching credit.
 * Movie playback per-frame update: readiness check, restart state machine, countdown, fade, and buffer cache playback/release.
 * pinned profile, default assembler: 704/696 bytes, 119 differing words.
 * Follows retail's control flow (the retained form does not): it returns when the cache is not ready, calls the release helpers when the playback flag is clear, and falls to the restart block when the started flag is clear. A small inline readiness helper used only in the second test gives retail's redundant ready test and its saved-register choices. Left: retail computes two global high halves once before the tests and reuses them, where this form loads them again in the later blocks (two extra words).
 * Reopen with a form that makes the two high-half loads common to both paths before the tests.
 */
struct Cache {
    char prefix[0x34];
    unsigned char ready;
};

extern struct Cache *D_0010BE50;
extern char D_0010A920[];
extern char D_0010A7C0[];
extern unsigned char D_00027D60;
extern unsigned char D_00027D61;
extern unsigned char D_00027D62;
extern unsigned char D_00027D63;
extern unsigned char D_00027D64;
extern unsigned char D_00027D75;
extern unsigned char D_00027D77;
extern unsigned char D_00027D78;
extern unsigned int D_00027D70;
extern void (*D_00027DFC)(int);
extern int D_00027E00;

extern void func_000478(void);
extern int func_0004D8(char *name);
extern int func_0011A8(void *name, int mode);
extern int func_0025B0(int unused);
extern void func_001808(void);
extern int func_001498(void);
extern int func_001240(int name, int mode);
extern void func_00AB70(int index, unsigned int value, unsigned char first,
                        unsigned char second, unsigned char third, int extra);
extern int func_00ABA8(int index);
extern unsigned int BufferCacheInUse__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int bytes);
extern void *GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ int is_ready(void) { return D_0010BE50->ready != 0; }
void func_001550(void)
{
    if (D_0010BE50->ready == 0) {
        if (D_00027D61) {
            func_000478();
            D_00027D78 = 1;
        }
        return;
    }
    if (is_ready() && D_00027D78) {
        func_0011A8(D_0010A920, D_00027D64);
        D_00027D78 = 0;
        D_00027D60 = 1;
        do {
            unsigned char ready = D_0010BE50->ready;
            int pressed = func_0025B0(0);
            D_00027D77 = (ready ^ 1) | (pressed != 0);
        } while (!func_0004D8(D_0010A7C0) && !D_00027D77);
        if (D_00027D77) {
            func_001808();
            D_00027D78 = 1;
            D_00027D61 = 0;
            return;
        }
    }

    if (D_00027D70 && --D_00027D70 == 0)
        D_00027D70 = 0;

    if (!D_00027D60)
        return;
    if (D_00027D62) {
        func_00AB70(4, 0xff000000, 0x10, 0x10, 0x25, 1);
        if (func_00ABA8(4))
            D_00027D62 = 0;
        return;
    }
    if (D_00027DFC) {
        char *name = D_0010A7C0;
        if (D_00027D63 && func_0004D8(name) && D_0010BE50->ready) {
            if (BufferCacheInUse__Fv() == 0xffffffffu)
                AllocateBufferCache__FUi(0x200000);
            if (GetBufferCachePtr__Fv()) {
                func_0011A8(D_0010A920, D_00027D64);
                func_001498();
                if (D_00027D77)
                    func_001240((int)D_0010A920, 1);
                ReleaseBufferCache__Fv();
            }
            return;
        }
        if (func_0004D8(name) && !D_00027D75) {
            D_00027DFC(D_00027E00);
            D_00027D75 = 1;
        }
        if (!D_00027D75) {
            func_001808();
            D_00027D61 = 0;
            func_0011A8(D_0010A920, D_00027D64);
        }
        return;
    }
    func_001240((int)D_0010A920, 1);
    ReleaseBufferCache__Fv();
}
