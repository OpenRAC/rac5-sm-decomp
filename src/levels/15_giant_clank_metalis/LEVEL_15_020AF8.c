/* RAC5 role
 * Symbol: func_020AF8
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
 * Evidence: func_0204E0 opens the movie whose name is in D_00177FE0,
 *   func_01F808 tells whether one is open, func_0207C8 plays and closes it,
 *   and func_020578 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00148BEC holds the callback with its argument D_00148BF0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x020AF8, LEVEL_21.REL + 0x020AF8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x020AF8 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00179528;
extern unsigned char D_00148B50;
extern unsigned char D_00148B51;
extern unsigned char D_00148B52;
extern unsigned char D_00148B53;
extern unsigned char D_00148B54;
extern int D_00148B60;
extern unsigned char D_00148B65;
extern unsigned char D_00148B67;
extern unsigned char D_00148B68;
extern void (*D_00148BEC)(int);
extern int D_00148BF0;
extern char D_00177FE0[];
extern char D_00177E80[];

extern void func_01F7A8(void);
extern int func_0204E0(void *p, int flag);
extern int func_022E20(void);
extern int func_01F808(char *p);
extern void func_020DB0(void);
extern void func_0868C8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_086900(int a);
extern int func_0207C8(void);
extern int func_020578(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00179528->flag;
}

void func_020AF8(void)
{
    if (!Active()) {
        if (D_00148B51 != 0) {
            func_01F7A8();
            D_00148B68 = 1;
        }
        return;
    }
    if (Active() && D_00148B68 != 0) {
        func_0204E0(D_00177FE0, D_00148B54);
        D_00148B68 = 0;
        D_00148B50 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_022E20)(0);

            D_00148B67 = (active ^ 1) | (cancel != 0);
        } while (!func_01F808(D_00177E80) && D_00148B67 == 0);
        if (D_00148B67 != 0) {
            func_020DB0();
            D_00148B51 = 0;
            D_00148B68 = 1;
            return;
        }
    }
    if (D_00148B60 != 0) {
        D_00148B60--;
        if (D_00148B60 == 0) {
            D_00148B60 = 0;
        }
    }
    if (D_00148B50 == 0) {
        return;
    }
    if (D_00148B52 != 0) {
        func_0868C8(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_086900(4) != 0) {
            D_00148B52 = 0;
        }
        return;
    }
    if (D_00148BEC != 0) {
        if (D_00148B53 != 0 && func_01F808(D_00177E80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0204E0(D_00177FE0, D_00148B54);
            func_0207C8();
            if (D_00148B67 != 0) {
                func_020578(D_00177FE0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_01F808(D_00177E80) != 0) {
            if (D_00148B65 != 0) {
                return;
            }
            D_00148BEC(D_00148BF0);
            D_00148B65 = 1;
        }
        if (D_00148B65 == 0) {
            func_020DB0();
            D_00148B51 = 0;
            func_0204E0(D_00177FE0, D_00148B54);
        }
    } else {
        func_020578(D_00177FE0, 1);
        ReleaseBufferCache__Fv();
    }
}
