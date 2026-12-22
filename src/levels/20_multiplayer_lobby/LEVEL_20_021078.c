/* RAC5 role
 * Symbol: func_021078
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
 * Evidence: func_020A60 opens the movie whose name is in D_001364E0,
 *   func_01FD88 tells whether one is open, func_020D48 plays and closes it,
 *   and func_020AF8 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00104154 holds the callback with its argument D_00104158. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x021078; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x021078 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00137A28;
extern unsigned char D_001040B8;
extern unsigned char D_001040B9;
extern unsigned char D_001040BA;
extern unsigned char D_001040BB;
extern unsigned char D_001040BC;
extern int D_001040C8;
extern unsigned char D_001040CD;
extern unsigned char D_001040CF;
extern unsigned char D_001040D0;
extern void (*D_00104154)(int);
extern int D_00104158;
extern char D_001364E0[];
extern char D_00136380[];

extern void func_01FD28(void);
extern int func_020A60(void *p, int flag);
extern int func_023BA8(void);
extern int func_01FD88(char *p);
extern void func_021330(void);
extern void func_07F860(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_07F898(int a);
extern int func_020D48(void);
extern int func_020AF8(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00137A28->flag;
}

void func_021078(void)
{
    if (!Active()) {
        if (D_001040B9 != 0) {
            func_01FD28();
            D_001040D0 = 1;
        }
        return;
    }
    if (Active() && D_001040D0 != 0) {
        func_020A60(D_001364E0, D_001040BC);
        D_001040D0 = 0;
        D_001040B8 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_023BA8)(0);

            D_001040CF = (active ^ 1) | (cancel != 0);
        } while (!func_01FD88(D_00136380) && D_001040CF == 0);
        if (D_001040CF != 0) {
            func_021330();
            D_001040B9 = 0;
            D_001040D0 = 1;
            return;
        }
    }
    if (D_001040C8 != 0) {
        D_001040C8--;
        if (D_001040C8 == 0) {
            D_001040C8 = 0;
        }
    }
    if (D_001040B8 == 0) {
        return;
    }
    if (D_001040BA != 0) {
        func_07F860(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_07F898(4) != 0) {
            D_001040BA = 0;
        }
        return;
    }
    if (D_00104154 != 0) {
        if (D_001040BB != 0 && func_01FD88(D_00136380) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_020A60(D_001364E0, D_001040BC);
            func_020D48();
            if (D_001040CF != 0) {
                func_020AF8(D_001364E0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_01FD88(D_00136380) != 0) {
            if (D_001040CD != 0) {
                return;
            }
            D_00104154(D_00104158);
            D_001040CD = 1;
        }
        if (D_001040CD == 0) {
            func_021330();
            D_001040B9 = 0;
            func_020A60(D_001364E0, D_001040BC);
        }
    } else {
        func_020AF8(D_001364E0, 1);
        ReleaseBufferCache__Fv();
    }
}
