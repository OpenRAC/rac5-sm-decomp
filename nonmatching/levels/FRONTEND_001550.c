/* USA FRONTEND.REL:0x001550. Movie playback update.
 * Default GNU EE link: 700/696 bytes, first difference +0x4.
 * Recover the readiness and restart block layout before retrying the named imports.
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

void func_001550(void)
{
    if (!D_0010BE50->ready) {
        if (D_00027D61) {
            func_000478();
            D_00027D78 = 1;
        }
        return;
    }

    if (D_00027D78) {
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
    if (!D_00027DFC)
        return;

    if (!D_00027D63) {
        func_001240((int)D_0010A920, 1);
        ReleaseBufferCache__Fv();
        return;
    }

    if (!func_0004D8(D_0010A7C0) || !D_0010BE50->ready) {
        if (func_0004D8(D_0010A7C0) && !D_00027D75) {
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

    if (BufferCacheInUse__Fv() == 0xffffffffu)
        AllocateBufferCache__FUi(0x200000);
    if (GetBufferCachePtr__Fv()) {
        func_0011A8(D_0010A920, D_00027D64);
        func_001498();
        if (D_00027D77)
            func_001240((int)D_0010A920, 1);
        ReleaseBufferCache__Fv();
    }
}
