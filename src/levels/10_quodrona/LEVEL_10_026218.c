/* RAC5 role
 * Symbol: func_026218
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
 * Evidence: func_025B38 opens the movie whose name is in D_00239260,
 *   func_024E60 tells whether one is open, func_025E20 plays and closes it,
 *   and func_025BD0 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001FCF6C holds the callback with its argument D_001FCF70. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x026218; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x026218 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0023A7A8;
extern unsigned char D_001FCED0;
extern unsigned char D_001FCED1;
extern unsigned char D_001FCED2;
extern unsigned char D_001FCED3;
extern unsigned char D_001FCED4;
extern int D_001FCEE0;
extern unsigned char D_001FCEE5;
extern unsigned char D_001FCEE7;
extern unsigned char D_001FCEE8;
extern void (*D_001FCF6C)(int);
extern int D_001FCF70;
extern char D_00239260[];
extern char D_00239100[];

extern void func_024E00(void);
extern int func_025B38(void *p, int flag);
extern int func_029420(void);
extern int func_024E60(char *p);
extern void func_0264D0(void);
extern void func_0A7118(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A7150(int a);
extern int func_025E20(void);
extern int func_025BD0(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0023A7A8->flag;
}

void func_026218(void)
{
    if (!Active()) {
        if (D_001FCED1 != 0) {
            func_024E00();
            D_001FCEE8 = 1;
        }
        return;
    }
    if (Active() && D_001FCEE8 != 0) {
        func_025B38(D_00239260, D_001FCED4);
        D_001FCEE8 = 0;
        D_001FCED0 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029420)(0);

            D_001FCEE7 = (active ^ 1) | (cancel != 0);
        } while (!func_024E60(D_00239100) && D_001FCEE7 == 0);
        if (D_001FCEE7 != 0) {
            func_0264D0();
            D_001FCED1 = 0;
            D_001FCEE8 = 1;
            return;
        }
    }
    if (D_001FCEE0 != 0) {
        D_001FCEE0--;
        if (D_001FCEE0 == 0) {
            D_001FCEE0 = 0;
        }
    }
    if (D_001FCED0 == 0) {
        return;
    }
    if (D_001FCED2 != 0) {
        func_0A7118(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A7150(4) != 0) {
            D_001FCED2 = 0;
        }
        return;
    }
    if (D_001FCF6C != 0) {
        if (D_001FCED3 != 0 && func_024E60(D_00239100) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_025B38(D_00239260, D_001FCED4);
            func_025E20();
            if (D_001FCEE7 != 0) {
                func_025BD0(D_00239260, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_024E60(D_00239100) != 0) {
            if (D_001FCEE5 != 0) {
                return;
            }
            D_001FCF6C(D_001FCF70);
            D_001FCEE5 = 1;
        }
        if (D_001FCEE5 == 0) {
            func_0264D0();
            D_001FCED1 = 0;
            func_025B38(D_00239260, D_001FCED4);
        }
    } else {
        func_025BD0(D_00239260, 1);
        ReleaseBufferCache__Fv();
    }
}
