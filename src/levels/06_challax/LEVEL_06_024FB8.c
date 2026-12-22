/* RAC5 role
 * Symbol: func_024FB8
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
 * Evidence: func_0248D8 opens the movie whose name is in D_0021CBE0,
 *   func_023C00 tells whether one is open, func_024BC0 plays and closes it,
 *   and func_024970 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001E2E6C holds the callback with its argument D_001E2E70. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x024FB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x024FB8 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0021E128;
extern unsigned char D_001E2DD0;
extern unsigned char D_001E2DD1;
extern unsigned char D_001E2DD2;
extern unsigned char D_001E2DD3;
extern unsigned char D_001E2DD4;
extern int D_001E2DE0;
extern unsigned char D_001E2DE5;
extern unsigned char D_001E2DE7;
extern unsigned char D_001E2DE8;
extern void (*D_001E2E6C)(int);
extern int D_001E2E70;
extern char D_0021CBE0[];
extern char D_0021CA80[];

extern void func_023BA0(void);
extern int func_0248D8(void *p, int flag);
extern int func_027A30(void);
extern int func_023C00(char *p);
extern void func_025270(void);
extern void func_0A07D0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A0808(int a);
extern int func_024BC0(void);
extern int func_024970(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0021E128->flag;
}

void func_024FB8(void)
{
    if (!Active()) {
        if (D_001E2DD1 != 0) {
            func_023BA0();
            D_001E2DE8 = 1;
        }
        return;
    }
    if (Active() && D_001E2DE8 != 0) {
        func_0248D8(D_0021CBE0, D_001E2DD4);
        D_001E2DE8 = 0;
        D_001E2DD0 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_027A30)(0);

            D_001E2DE7 = (active ^ 1) | (cancel != 0);
        } while (!func_023C00(D_0021CA80) && D_001E2DE7 == 0);
        if (D_001E2DE7 != 0) {
            func_025270();
            D_001E2DD1 = 0;
            D_001E2DE8 = 1;
            return;
        }
    }
    if (D_001E2DE0 != 0) {
        D_001E2DE0--;
        if (D_001E2DE0 == 0) {
            D_001E2DE0 = 0;
        }
    }
    if (D_001E2DD0 == 0) {
        return;
    }
    if (D_001E2DD2 != 0) {
        func_0A07D0(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A0808(4) != 0) {
            D_001E2DD2 = 0;
        }
        return;
    }
    if (D_001E2E6C != 0) {
        if (D_001E2DD3 != 0 && func_023C00(D_0021CA80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0248D8(D_0021CBE0, D_001E2DD4);
            func_024BC0();
            if (D_001E2DE7 != 0) {
                func_024970(D_0021CBE0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_023C00(D_0021CA80) != 0) {
            if (D_001E2DE5 != 0) {
                return;
            }
            D_001E2E6C(D_001E2E70);
            D_001E2DE5 = 1;
        }
        if (D_001E2DE5 == 0) {
            func_025270();
            D_001E2DD1 = 0;
            func_0248D8(D_0021CBE0, D_001E2DD4);
        }
    } else {
        func_024970(D_0021CBE0, 1);
        ReleaseBufferCache__Fv();
    }
}
