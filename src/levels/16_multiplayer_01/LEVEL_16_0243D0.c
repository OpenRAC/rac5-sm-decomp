/* RAC5 role
 * Symbol: func_0243D0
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
 * Evidence: func_023DB8 opens the movie whose name is in D_001DEB60,
 *   func_0230E0 tells whether one is open, func_0240A0 plays and closes it,
 *   and func_023E50 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001A1A74 holds the callback with its argument D_001A1A78. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0243D0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0243D0 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001E00A8;
extern unsigned char D_001A19D8;
extern unsigned char D_001A19D9;
extern unsigned char D_001A19DA;
extern unsigned char D_001A19DB;
extern unsigned char D_001A19DC;
extern int D_001A19E8;
extern unsigned char D_001A19ED;
extern unsigned char D_001A19EF;
extern unsigned char D_001A19F0;
extern void (*D_001A1A74)(int);
extern int D_001A1A78;
extern char D_001DEB60[];
extern char D_001DEA00[];

extern void func_023080(void);
extern int func_023DB8(void *p, int flag);
extern int func_0270A0(void);
extern int func_0230E0(char *p);
extern void func_024688(void);
extern void func_095168(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0951A0(int a);
extern int func_0240A0(void);
extern int func_023E50(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001E00A8->flag;
}

void func_0243D0(void)
{
    if (!Active()) {
        if (D_001A19D9 != 0) {
            func_023080();
            D_001A19F0 = 1;
        }
        return;
    }
    if (Active() && D_001A19F0 != 0) {
        func_023DB8(D_001DEB60, D_001A19DC);
        D_001A19F0 = 0;
        D_001A19D8 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_0270A0)(0);

            D_001A19EF = (active ^ 1) | (cancel != 0);
        } while (!func_0230E0(D_001DEA00) && D_001A19EF == 0);
        if (D_001A19EF != 0) {
            func_024688();
            D_001A19D9 = 0;
            D_001A19F0 = 1;
            return;
        }
    }
    if (D_001A19E8 != 0) {
        D_001A19E8--;
        if (D_001A19E8 == 0) {
            D_001A19E8 = 0;
        }
    }
    if (D_001A19D8 == 0) {
        return;
    }
    if (D_001A19DA != 0) {
        func_095168(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0951A0(4) != 0) {
            D_001A19DA = 0;
        }
        return;
    }
    if (D_001A1A74 != 0) {
        if (D_001A19DB != 0 && func_0230E0(D_001DEA00) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_023DB8(D_001DEB60, D_001A19DC);
            func_0240A0();
            if (D_001A19EF != 0) {
                func_023E50(D_001DEB60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_0230E0(D_001DEA00) != 0) {
            if (D_001A19ED != 0) {
                return;
            }
            D_001A1A74(D_001A1A78);
            D_001A19ED = 1;
        }
        if (D_001A19ED == 0) {
            func_024688();
            D_001A19D9 = 0;
            func_023DB8(D_001DEB60, D_001A19DC);
        }
    } else {
        func_023E50(D_001DEB60, 1);
        ReleaseBufferCache__Fv();
    }
}
