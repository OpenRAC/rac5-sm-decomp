/* RAC5 role
 * Symbol: func_026938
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
 * Evidence: func_026258 opens the movie whose name is in D_0022FE60,
 *   func_025580 tells whether one is open, func_026540 plays and closes it,
 *   and func_0262F0 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001F3F6C holds the callback with its argument D_001F3F70. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x026938; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x026938 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_002313A8;
extern unsigned char D_001F3ED0;
extern unsigned char D_001F3ED1;
extern unsigned char D_001F3ED2;
extern unsigned char D_001F3ED3;
extern unsigned char D_001F3ED4;
extern int D_001F3EE0;
extern unsigned char D_001F3EE5;
extern unsigned char D_001F3EE7;
extern unsigned char D_001F3EE8;
extern void (*D_001F3F6C)(int);
extern int D_001F3F70;
extern char D_0022FE60[];
extern char D_0022FD00[];

extern void func_025498(void);
extern int func_026258(void *p, int flag);
extern int func_029648(void);
extern int func_025580(char *p);
extern void func_026BF0(void);
extern void func_0A6000(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A6038(int a);
extern int func_026540(void);
extern int func_0262F0(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_002313A8->flag;
}

void func_026938(void)
{
    if (!Active()) {
        if (D_001F3ED1 != 0) {
            func_025498();
            D_001F3EE8 = 1;
        }
        return;
    }
    if (Active() && D_001F3EE8 != 0) {
        func_026258(D_0022FE60, D_001F3ED4);
        D_001F3EE8 = 0;
        D_001F3ED0 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029648)(0);

            D_001F3EE7 = (active ^ 1) | (cancel != 0);
        } while (!func_025580(D_0022FD00) && D_001F3EE7 == 0);
        if (D_001F3EE7 != 0) {
            func_026BF0();
            D_001F3ED1 = 0;
            D_001F3EE8 = 1;
            return;
        }
    }
    if (D_001F3EE0 != 0) {
        D_001F3EE0--;
        if (D_001F3EE0 == 0) {
            D_001F3EE0 = 0;
        }
    }
    if (D_001F3ED0 == 0) {
        return;
    }
    if (D_001F3ED2 != 0) {
        func_0A6000(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A6038(4) != 0) {
            D_001F3ED2 = 0;
        }
        return;
    }
    if (D_001F3F6C != 0) {
        if (D_001F3ED3 != 0 && func_025580(D_0022FD00) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_026258(D_0022FE60, D_001F3ED4);
            func_026540();
            if (D_001F3EE7 != 0) {
                func_0262F0(D_0022FE60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025580(D_0022FD00) != 0) {
            if (D_001F3EE5 != 0) {
                return;
            }
            D_001F3F6C(D_001F3F70);
            D_001F3EE5 = 1;
        }
        if (D_001F3EE5 == 0) {
            func_026BF0();
            D_001F3ED1 = 0;
            func_026258(D_0022FE60, D_001F3ED4);
        }
    } else {
        func_0262F0(D_0022FE60, 1);
        ReleaseBufferCache__Fv();
    }
}
