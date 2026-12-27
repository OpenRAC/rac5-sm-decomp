/* RAC5 role
 * Symbol: func_025BA8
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
 * Scope: SCES_550.19, LEVEL_09.REL + 0x025CB0
 */

/* FRONTEND.REL:0x001598 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00218B28;
extern unsigned char D_001DDCD0;
extern unsigned char D_001DDCD1;
extern unsigned char D_001DDCD2;
extern unsigned char D_001DDCD3;
extern unsigned char D_001DDCD4;
extern int D_001DDCE0;
extern unsigned char D_001DDCE5;
extern unsigned char D_001DDCE7;
extern unsigned char D_001DDCE8;
extern void (*D_001DDD6C)(int);
extern int D_001DDD70;
extern char D_002175E0[];
extern char D_00217480[];

extern void func_024790(void);
extern int func_0254C8(void *p, int flag);
extern int func_0284B0(int a);
extern int func_0247F0(char *p);
extern void func_025E60(void);
extern void func_0A32B0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A32E8(int a);
extern int func_0257B0(void);
extern int func_025560(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00218B28->flag;
}

void func_025BA8(void)
{
    if (!Active()) {
        if (D_001DDCD1 != 0) {
            func_024790();
            D_001DDCE8 = 1;
        }
        return;
    }
    if (Active() && D_001DDCE8 != 0) {
        func_0254C8(D_002175E0, D_001DDCD4);
        D_001DDCE8 = 0;
        D_001DDCD0 = 1;
        do {
            int active = Active();
            int cancel = func_0284B0(0);

            D_001DDCE7 = (active ^ 1) | (cancel != 0);
        } while (!func_0247F0(D_00217480) && D_001DDCE7 == 0);
        if (D_001DDCE7 != 0) {
            func_025E60();
            D_001DDCD1 = 0;
            D_001DDCE8 = 1;
            return;
        }
    }
    if (D_001DDCE0 != 0) {
        D_001DDCE0--;
        if (D_001DDCE0 == 0) {
            D_001DDCE0 = 0;
        }
    }
    if (D_001DDCD0 == 0) {
        return;
    }
    if (D_001DDCD2 != 0) {
        func_0A32B0(4, 0xFF000000, 0x13, 0x13, 0x1F, 1);
        if (func_0A32E8(4) != 0) {
            D_001DDCD2 = 0;
        }
        return;
    }
    if (D_001DDD6C != 0) {
        if (D_001DDCD3 != 0 && func_0247F0(D_00217480) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0254C8(D_002175E0, D_001DDCD4);
            func_0257B0();
            if (D_001DDCE7 != 0) {
                func_025560(D_002175E0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_0247F0(D_00217480) != 0) {
            if (D_001DDCE5 != 0) {
                return;
            }
            D_001DDD6C(D_001DDD70);
            D_001DDCE5 = 1;
        }
        if (D_001DDCE5 == 0) {
            func_025E60();
            D_001DDCD1 = 0;
            func_0254C8(D_002175E0, D_001DDCD4);
        }
    } else {
        func_025560(D_002175E0, 1);
        ReleaseBufferCache__Fv();
    }
}
