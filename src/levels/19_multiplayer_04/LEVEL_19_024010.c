/* RAC5 role
 * Symbol: func_024010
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
 * Evidence: func_0239F8 opens the movie whose name is in D_001DECE0,
 *   func_022D20 tells whether one is open, func_023CE0 plays and closes it,
 *   and func_023A90 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001A2BF4 holds the callback with its argument D_001A2BF8. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x024010; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x024010 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001E0228;
extern unsigned char D_001A2B58;
extern unsigned char D_001A2B59;
extern unsigned char D_001A2B5A;
extern unsigned char D_001A2B5B;
extern unsigned char D_001A2B5C;
extern int D_001A2B68;
extern unsigned char D_001A2B6D;
extern unsigned char D_001A2B6F;
extern unsigned char D_001A2B70;
extern void (*D_001A2BF4)(int);
extern int D_001A2BF8;
extern char D_001DECE0[];
extern char D_001DEB80[];

extern void func_022CC0(void);
extern int func_0239F8(void *p, int flag);
extern int func_026C48(void);
extern int func_022D20(char *p);
extern void func_0242C8(void);
extern void func_0949F8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_094A30(int a);
extern int func_023CE0(void);
extern int func_023A90(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001E0228->flag;
}

void func_024010(void)
{
    if (!Active()) {
        if (D_001A2B59 != 0) {
            func_022CC0();
            D_001A2B70 = 1;
        }
        return;
    }
    if (Active() && D_001A2B70 != 0) {
        func_0239F8(D_001DECE0, D_001A2B5C);
        D_001A2B70 = 0;
        D_001A2B58 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_026C48)(0);

            D_001A2B6F = (active ^ 1) | (cancel != 0);
        } while (!func_022D20(D_001DEB80) && D_001A2B6F == 0);
        if (D_001A2B6F != 0) {
            func_0242C8();
            D_001A2B59 = 0;
            D_001A2B70 = 1;
            return;
        }
    }
    if (D_001A2B68 != 0) {
        D_001A2B68--;
        if (D_001A2B68 == 0) {
            D_001A2B68 = 0;
        }
    }
    if (D_001A2B58 == 0) {
        return;
    }
    if (D_001A2B5A != 0) {
        func_0949F8(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_094A30(4) != 0) {
            D_001A2B5A = 0;
        }
        return;
    }
    if (D_001A2BF4 != 0) {
        if (D_001A2B5B != 0 && func_022D20(D_001DEB80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0239F8(D_001DECE0, D_001A2B5C);
            func_023CE0();
            if (D_001A2B6F != 0) {
                func_023A90(D_001DECE0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_022D20(D_001DEB80) != 0) {
            if (D_001A2B6D != 0) {
                return;
            }
            D_001A2BF4(D_001A2BF8);
            D_001A2B6D = 1;
        }
        if (D_001A2B6D == 0) {
            func_0242C8();
            D_001A2B59 = 0;
            func_0239F8(D_001DECE0, D_001A2B5C);
        }
    } else {
        func_023A90(D_001DECE0, 1);
        ReleaseBufferCache__Fv();
    }
}
