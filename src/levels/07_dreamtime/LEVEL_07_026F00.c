/* RAC5 role
 * Symbol: func_026F00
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
 * Evidence: func_026820 opens the movie whose name is in D_00245760,
 *   func_025B48 tells whether one is open, func_026B08 plays and closes it,
 *   and func_0268B8 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_0020826C holds the callback with its argument D_00208270. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x026F00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x026F00 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00246CA8;
extern unsigned char D_002081D0;
extern unsigned char D_002081D1;
extern unsigned char D_002081D2;
extern unsigned char D_002081D3;
extern unsigned char D_002081D4;
extern int D_002081E0;
extern unsigned char D_002081E5;
extern unsigned char D_002081E7;
extern unsigned char D_002081E8;
extern void (*D_0020826C)(int);
extern int D_00208270;
extern char D_00245760[];
extern char D_00245600[];

extern void func_025A60(void);
extern int func_026820(void *p, int flag);
extern int func_029988(void);
extern int func_025B48(char *p);
extern void func_0271B8(void);
extern void func_0A8000(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A8038(int a);
extern int func_026B08(void);
extern int func_0268B8(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00246CA8->flag;
}

void func_026F00(void)
{
    if (!Active()) {
        if (D_002081D1 != 0) {
            func_025A60();
            D_002081E8 = 1;
        }
        return;
    }
    if (Active() && D_002081E8 != 0) {
        func_026820(D_00245760, D_002081D4);
        D_002081E8 = 0;
        D_002081D0 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029988)(0);

            D_002081E7 = (active ^ 1) | (cancel != 0);
        } while (!func_025B48(D_00245600) && D_002081E7 == 0);
        if (D_002081E7 != 0) {
            func_0271B8();
            D_002081D1 = 0;
            D_002081E8 = 1;
            return;
        }
    }
    if (D_002081E0 != 0) {
        D_002081E0--;
        if (D_002081E0 == 0) {
            D_002081E0 = 0;
        }
    }
    if (D_002081D0 == 0) {
        return;
    }
    if (D_002081D2 != 0) {
        func_0A8000(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A8038(4) != 0) {
            D_002081D2 = 0;
        }
        return;
    }
    if (D_0020826C != 0) {
        if (D_002081D3 != 0 && func_025B48(D_00245600) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_026820(D_00245760, D_002081D4);
            func_026B08();
            if (D_002081E7 != 0) {
                func_0268B8(D_00245760, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025B48(D_00245600) != 0) {
            if (D_002081E5 != 0) {
                return;
            }
            D_0020826C(D_00208270);
            D_002081E5 = 1;
        }
        if (D_002081E5 == 0) {
            func_0271B8();
            D_002081D1 = 0;
            func_026820(D_00245760, D_002081D4);
        }
    } else {
        func_0268B8(D_00245760, 1);
        ReleaseBufferCache__Fv();
    }
}
