/* RAC5 role
 * Symbol: func_0265C8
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
 * Evidence: func_025ED8 opens the movie whose name is in D_0024A660,
 *   func_025200 tells whether one is open, func_0261C0 plays and closes it,
 *   and func_025F70 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_0020D0EC holds the callback with its argument D_0020D0F0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0265C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0265C8 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0024BBA8;
extern unsigned char D_0020D050;
extern unsigned char D_0020D051;
extern unsigned char D_0020D052;
extern unsigned char D_0020D053;
extern unsigned char D_0020D054;
extern int D_0020D060;
extern unsigned char D_0020D065;
extern unsigned char D_0020D067;
extern unsigned char D_0020D068;
extern void (*D_0020D0EC)(int);
extern int D_0020D0F0;
extern char D_0024A660[];
extern char D_0024A500[];

extern void func_025118(void);
extern int func_025ED8(void *p, int flag);
extern int func_0290F0(void);
extern int func_025200(char *p);
extern void func_026880(void);
extern void func_0AB210(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0AB248(int a);
extern int func_0261C0(void);
extern int func_025F70(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0024BBA8->flag;
}

void func_0265C8(void)
{
    if (!Active()) {
        if (D_0020D051 != 0) {
            func_025118();
            D_0020D068 = 1;
        }
        return;
    }
    if (Active() && D_0020D068 != 0) {
        func_025ED8(D_0024A660, D_0020D054);
        D_0020D068 = 0;
        D_0020D050 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_0290F0)(0);

            D_0020D067 = (active ^ 1) | (cancel != 0);
        } while (!func_025200(D_0024A500) && D_0020D067 == 0);
        if (D_0020D067 != 0) {
            func_026880();
            D_0020D051 = 0;
            D_0020D068 = 1;
            return;
        }
    }
    if (D_0020D060 != 0) {
        D_0020D060--;
        if (D_0020D060 == 0) {
            D_0020D060 = 0;
        }
    }
    if (D_0020D050 == 0) {
        return;
    }
    if (D_0020D052 != 0) {
        func_0AB210(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0AB248(4) != 0) {
            D_0020D052 = 0;
        }
        return;
    }
    if (D_0020D0EC != 0) {
        if (D_0020D053 != 0 && func_025200(D_0024A500) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_025ED8(D_0024A660, D_0020D054);
            func_0261C0();
            if (D_0020D067 != 0) {
                func_025F70(D_0024A660, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025200(D_0024A500) != 0) {
            if (D_0020D065 != 0) {
                return;
            }
            D_0020D0EC(D_0020D0F0);
            D_0020D065 = 1;
        }
        if (D_0020D065 == 0) {
            func_026880();
            D_0020D051 = 0;
            func_025ED8(D_0024A660, D_0020D054);
        }
    } else {
        func_025F70(D_0024A660, 1);
        ReleaseBufferCache__Fv();
    }
}
