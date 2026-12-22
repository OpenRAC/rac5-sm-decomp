/* RAC5 role
 * Symbol: func_001550
 * Name: UpdateMovieRequest
 * Kind: inferred
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Steps the requested movie once per frame. While the active byte
 *   of the shared state is clear it only closes an open movie and marks it for
 *   reopening. Otherwise it opens a marked movie again and waits until it is
 *   open, counts down a delay and waits for a fade. Without a completion
 *   callback it then plays the movie and releases the buffer cache. With a
 *   callback it plays the movie in the buffer cache when the flag for that is
 *   set; in the other case it calls the callback once, or opens the movie
 *   again when none is open. Returns nothing.
 * Evidence: func_0011A8 opens the movie whose name is in D_0010A920,
 *   func_0004D8 tells whether one is open, func_001498 plays and closes it,
 *   and func_001240 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00027DFC holds the callback with its argument D_00027E00. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x001550; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x001550 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0010BE50;
extern unsigned char D_00027D60;
extern unsigned char D_00027D61;
extern unsigned char D_00027D62;
extern unsigned char D_00027D63;
extern unsigned char D_00027D64;
extern int D_00027D70;
extern unsigned char D_00027D75;
extern unsigned char D_00027D77;
extern unsigned char D_00027D78;
extern void (*D_00027DFC)(int);
extern int D_00027E00;
extern char D_0010A920[];
extern char D_0010A7C0[];

extern void func_000478(void);
extern int func_0011A8(void *p, int flag);
extern int func_0025B0(int a);
extern int func_0004D8(char *p);
extern void func_001808(void);
extern void func_00AB70(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_00ABA8(int a);
extern int func_001498(void);
extern int func_001240(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0010BE50->flag;
}

void func_001550(void)
{
    if (!Active()) {
        if (D_00027D61 != 0) {
            func_000478();
            D_00027D78 = 1;
        }
        return;
    }
    if (Active() && D_00027D78 != 0) {
        func_0011A8(D_0010A920, D_00027D64);
        D_00027D78 = 0;
        D_00027D60 = 1;
        do {
            int active = Active();
            int cancel = func_0025B0(0);

            D_00027D77 = (active ^ 1) | (cancel != 0);
        } while (!func_0004D8(D_0010A7C0) && D_00027D77 == 0);
        if (D_00027D77 != 0) {
            func_001808();
            D_00027D61 = 0;
            D_00027D78 = 1;
            return;
        }
    }
    if (D_00027D70 != 0) {
        D_00027D70--;
        if (D_00027D70 == 0) {
            D_00027D70 = 0;
        }
    }
    if (D_00027D60 == 0) {
        return;
    }
    if (D_00027D62 != 0) {
        func_00AB70(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_00ABA8(4) != 0) {
            D_00027D62 = 0;
        }
        return;
    }
    if (D_00027DFC != 0) {
        if (D_00027D63 != 0 && func_0004D8(D_0010A7C0) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0011A8(D_0010A920, D_00027D64);
            func_001498();
            if (D_00027D77 != 0) {
                func_001240(D_0010A920, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_0004D8(D_0010A7C0) != 0) {
            if (D_00027D75 != 0) {
                return;
            }
            D_00027DFC(D_00027E00);
            D_00027D75 = 1;
        }
        if (D_00027D75 == 0) {
            func_001808();
            D_00027D61 = 0;
            func_0011A8(D_0010A920, D_00027D64);
        }
    } else {
        func_001240(D_0010A920, 1);
        ReleaseBufferCache__Fv();
    }
}
