/* RAC5 role
 * Symbol: func_0215C8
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
 * Evidence: func_020FB0 opens the movie whose name is in D_00181A60,
 *   func_0202D8 tells whether one is open, func_021298 plays and closes it,
 *   and func_021048 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001532EC holds the callback with its argument D_001532F0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0215C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0215C8 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00182FA8;
extern unsigned char D_00153250;
extern unsigned char D_00153251;
extern unsigned char D_00153252;
extern unsigned char D_00153253;
extern unsigned char D_00153254;
extern int D_00153260;
extern unsigned char D_00153265;
extern unsigned char D_00153267;
extern unsigned char D_00153268;
extern void (*D_001532EC)(int);
extern int D_001532F0;
extern char D_00181A60[];
extern char D_00181900[];

extern void func_020278(void);
extern int func_020FB0(void *p, int flag);
extern int func_023BE0(void);
extern int func_0202D8(char *p);
extern void func_021880(void);
extern void func_0945E0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_094618(int a);
extern int func_021298(void);
extern int func_021048(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00182FA8->flag;
}

void func_0215C8(void)
{
    if (!Active()) {
        if (D_00153251 != 0) {
            func_020278();
            D_00153268 = 1;
        }
        return;
    }
    if (Active() && D_00153268 != 0) {
        func_020FB0(D_00181A60, D_00153254);
        D_00153268 = 0;
        D_00153250 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_023BE0)(0);

            D_00153267 = (active ^ 1) | (cancel != 0);
        } while (!func_0202D8(D_00181900) && D_00153267 == 0);
        if (D_00153267 != 0) {
            func_021880();
            D_00153251 = 0;
            D_00153268 = 1;
            return;
        }
    }
    if (D_00153260 != 0) {
        D_00153260--;
        if (D_00153260 == 0) {
            D_00153260 = 0;
        }
    }
    if (D_00153250 == 0) {
        return;
    }
    if (D_00153252 != 0) {
        func_0945E0(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_094618(4) != 0) {
            D_00153252 = 0;
        }
        return;
    }
    if (D_001532EC != 0) {
        if (D_00153253 != 0 && func_0202D8(D_00181900) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_020FB0(D_00181A60, D_00153254);
            func_021298();
            if (D_00153267 != 0) {
                func_021048(D_00181A60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_0202D8(D_00181900) != 0) {
            if (D_00153265 != 0) {
                return;
            }
            D_001532EC(D_001532F0);
            D_00153265 = 1;
        }
        if (D_00153265 == 0) {
            func_021880();
            D_00153251 = 0;
            func_020FB0(D_00181A60, D_00153254);
        }
    } else {
        func_021048(D_00181A60, 1);
        ReleaseBufferCache__Fv();
    }
}
