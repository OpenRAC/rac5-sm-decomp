/* RAC5 role
 * Symbol: func_027210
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
 * Evidence: func_026B30 opens the movie whose name is in D_00247360,
 *   func_025E58 tells whether one is open, func_026E18 plays and closes it,
 *   and func_026BC8 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00208BEC holds the callback with its argument D_00208BF0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x027210; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x027210 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_002488A8;
extern unsigned char D_00208B50;
extern unsigned char D_00208B51;
extern unsigned char D_00208B52;
extern unsigned char D_00208B53;
extern unsigned char D_00208B54;
extern int D_00208B60;
extern unsigned char D_00208B65;
extern unsigned char D_00208B67;
extern unsigned char D_00208B68;
extern void (*D_00208BEC)(int);
extern int D_00208BF0;
extern char D_00247360[];
extern char D_00247200[];

extern void func_025DF8(void);
extern int func_026B30(void *p, int flag);
extern int func_029E10(void);
extern int func_025E58(char *p);
extern void func_0274C8(void);
extern void func_0AC910(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0AC948(int a);
extern int func_026E18(void);
extern int func_026BC8(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_002488A8->flag;
}

void func_027210(void)
{
    if (!Active()) {
        if (D_00208B51 != 0) {
            func_025DF8();
            D_00208B68 = 1;
        }
        return;
    }
    if (Active() && D_00208B68 != 0) {
        func_026B30(D_00247360, D_00208B54);
        D_00208B68 = 0;
        D_00208B50 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029E10)(0);

            D_00208B67 = (active ^ 1) | (cancel != 0);
        } while (!func_025E58(D_00247200) && D_00208B67 == 0);
        if (D_00208B67 != 0) {
            func_0274C8();
            D_00208B51 = 0;
            D_00208B68 = 1;
            return;
        }
    }
    if (D_00208B60 != 0) {
        D_00208B60--;
        if (D_00208B60 == 0) {
            D_00208B60 = 0;
        }
    }
    if (D_00208B50 == 0) {
        return;
    }
    if (D_00208B52 != 0) {
        func_0AC910(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0AC948(4) != 0) {
            D_00208B52 = 0;
        }
        return;
    }
    if (D_00208BEC != 0) {
        if (D_00208B53 != 0 && func_025E58(D_00247200) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_026B30(D_00247360, D_00208B54);
            func_026E18();
            if (D_00208B67 != 0) {
                func_026BC8(D_00247360, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025E58(D_00247200) != 0) {
            if (D_00208B65 != 0) {
                return;
            }
            D_00208BEC(D_00208BF0);
            D_00208B65 = 1;
        }
        if (D_00208B65 == 0) {
            func_0274C8();
            D_00208B51 = 0;
            func_026B30(D_00247360, D_00208B54);
        }
    } else {
        func_026BC8(D_00247360, 1);
        ReleaseBufferCache__Fv();
    }
}
