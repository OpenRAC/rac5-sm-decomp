/* RAC5 role
 * Symbol: func_023D50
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
 * Evidence: func_023738 opens the movie whose name is in D_001CFE60,
 *   func_022A60 tells whether one is open, func_023A20 plays and closes it,
 *   and func_0237D0 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00195074 holds the callback with its argument D_00195078. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x023D50; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x023D50 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001D13A8;
extern unsigned char D_00194FD8;
extern unsigned char D_00194FD9;
extern unsigned char D_00194FDA;
extern unsigned char D_00194FDB;
extern unsigned char D_00194FDC;
extern int D_00194FE8;
extern unsigned char D_00194FED;
extern unsigned char D_00194FEF;
extern unsigned char D_00194FF0;
extern void (*D_00195074)(int);
extern int D_00195078;
extern char D_001CFE60[];
extern char D_001CFD00[];

extern void func_022A00(void);
extern int func_023738(void *p, int flag);
extern int func_026A20(void);
extern int func_022A60(char *p);
extern void func_024008(void);
extern void func_094660(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_094698(int a);
extern int func_023A20(void);
extern int func_0237D0(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001D13A8->flag;
}

void func_023D50(void)
{
    if (!Active()) {
        if (D_00194FD9 != 0) {
            func_022A00();
            D_00194FF0 = 1;
        }
        return;
    }
    if (Active() && D_00194FF0 != 0) {
        func_023738(D_001CFE60, D_00194FDC);
        D_00194FF0 = 0;
        D_00194FD8 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_026A20)(0);

            D_00194FEF = (active ^ 1) | (cancel != 0);
        } while (!func_022A60(D_001CFD00) && D_00194FEF == 0);
        if (D_00194FEF != 0) {
            func_024008();
            D_00194FD9 = 0;
            D_00194FF0 = 1;
            return;
        }
    }
    if (D_00194FE8 != 0) {
        D_00194FE8--;
        if (D_00194FE8 == 0) {
            D_00194FE8 = 0;
        }
    }
    if (D_00194FD8 == 0) {
        return;
    }
    if (D_00194FDA != 0) {
        func_094660(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_094698(4) != 0) {
            D_00194FDA = 0;
        }
        return;
    }
    if (D_00195074 != 0) {
        if (D_00194FDB != 0 && func_022A60(D_001CFD00) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_023738(D_001CFE60, D_00194FDC);
            func_023A20();
            if (D_00194FEF != 0) {
                func_0237D0(D_001CFE60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_022A60(D_001CFD00) != 0) {
            if (D_00194FED != 0) {
                return;
            }
            D_00195074(D_00195078);
            D_00194FED = 1;
        }
        if (D_00194FED == 0) {
            func_024008();
            D_00194FD9 = 0;
            func_023738(D_001CFE60, D_00194FDC);
        }
    } else {
        func_0237D0(D_001CFE60, 1);
        ReleaseBufferCache__Fv();
    }
}
