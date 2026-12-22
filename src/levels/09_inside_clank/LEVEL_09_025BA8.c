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
 * Evidence: func_0254C8 opens the movie whose name is in D_002175E0,
 *   func_0247F0 tells whether one is open, func_0257B0 plays and closes it,
 *   and func_025560 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001DDD6C holds the callback with its argument D_001DDD70. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x025BA8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x025BA8 */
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
extern int func_0284B0(void);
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
            int cancel = ((int (*)(int a))func_0284B0)(0);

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
        func_0A32B0(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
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
