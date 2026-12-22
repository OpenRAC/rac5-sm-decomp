/* RAC5 role
 * Symbol: func_023A18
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
 * Evidence: func_023400 opens the movie whose name is in D_001DEEE0,
 *   func_022728 tells whether one is open, func_0236E8 plays and closes it,
 *   and func_023498 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001A2EF4 holds the callback with its argument D_001A2EF8. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x023A18; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x023A18 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001E0428;
extern unsigned char D_001A2E58;
extern unsigned char D_001A2E59;
extern unsigned char D_001A2E5A;
extern unsigned char D_001A2E5B;
extern unsigned char D_001A2E5C;
extern int D_001A2E68;
extern unsigned char D_001A2E6D;
extern unsigned char D_001A2E6F;
extern unsigned char D_001A2E70;
extern void (*D_001A2EF4)(int);
extern int D_001A2EF8;
extern char D_001DEEE0[];
extern char D_001DED80[];

extern void func_0226C8(void);
extern int func_023400(void *p, int flag);
extern int func_026650(void);
extern int func_022728(char *p);
extern void func_023CD0(void);
extern void func_094178(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0941B0(int a);
extern int func_0236E8(void);
extern int func_023498(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001E0428->flag;
}

void func_023A18(void)
{
    if (!Active()) {
        if (D_001A2E59 != 0) {
            func_0226C8();
            D_001A2E70 = 1;
        }
        return;
    }
    if (Active() && D_001A2E70 != 0) {
        func_023400(D_001DEEE0, D_001A2E5C);
        D_001A2E70 = 0;
        D_001A2E58 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_026650)(0);

            D_001A2E6F = (active ^ 1) | (cancel != 0);
        } while (!func_022728(D_001DED80) && D_001A2E6F == 0);
        if (D_001A2E6F != 0) {
            func_023CD0();
            D_001A2E59 = 0;
            D_001A2E70 = 1;
            return;
        }
    }
    if (D_001A2E68 != 0) {
        D_001A2E68--;
        if (D_001A2E68 == 0) {
            D_001A2E68 = 0;
        }
    }
    if (D_001A2E58 == 0) {
        return;
    }
    if (D_001A2E5A != 0) {
        func_094178(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0941B0(4) != 0) {
            D_001A2E5A = 0;
        }
        return;
    }
    if (D_001A2EF4 != 0) {
        if (D_001A2E5B != 0 && func_022728(D_001DED80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_023400(D_001DEEE0, D_001A2E5C);
            func_0236E8();
            if (D_001A2E6F != 0) {
                func_023498(D_001DEEE0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_022728(D_001DED80) != 0) {
            if (D_001A2E6D != 0) {
                return;
            }
            D_001A2EF4(D_001A2EF8);
            D_001A2E6D = 1;
        }
        if (D_001A2E6D == 0) {
            func_023CD0();
            D_001A2E59 = 0;
            func_023400(D_001DEEE0, D_001A2E5C);
        }
    } else {
        func_023498(D_001DEEE0, 1);
        ReleaseBufferCache__Fv();
    }
}
