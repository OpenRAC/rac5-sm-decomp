/* RAC5 role
 * Symbol: func_024568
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
 * Evidence: func_023F50 opens the movie whose name is in D_001FBD60,
 *   func_023278 tells whether one is open, func_024238 plays and closes it,
 *   and func_023FE8 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001C4BEC holds the callback with its argument D_001C4BF0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x024568; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x024568 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001FD2A8;
extern unsigned char D_001C4B50;
extern unsigned char D_001C4B51;
extern unsigned char D_001C4B52;
extern unsigned char D_001C4B53;
extern unsigned char D_001C4B54;
extern int D_001C4B60;
extern unsigned char D_001C4B65;
extern unsigned char D_001C4B67;
extern unsigned char D_001C4B68;
extern void (*D_001C4BEC)(int);
extern int D_001C4BF0;
extern char D_001FBD60[];
extern char D_001FBC00[];

extern void func_023218(void);
extern int func_023F50(void *p, int flag);
extern int func_026B88(void);
extern int func_023278(char *p);
extern void func_024820(void);
extern void func_09F878(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_09F8B0(int a);
extern int func_024238(void);
extern int func_023FE8(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001FD2A8->flag;
}

void func_024568(void)
{
    if (!Active()) {
        if (D_001C4B51 != 0) {
            func_023218();
            D_001C4B68 = 1;
        }
        return;
    }
    if (Active() && D_001C4B68 != 0) {
        func_023F50(D_001FBD60, D_001C4B54);
        D_001C4B68 = 0;
        D_001C4B50 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_026B88)(0);

            D_001C4B67 = (active ^ 1) | (cancel != 0);
        } while (!func_023278(D_001FBC00) && D_001C4B67 == 0);
        if (D_001C4B67 != 0) {
            func_024820();
            D_001C4B51 = 0;
            D_001C4B68 = 1;
            return;
        }
    }
    if (D_001C4B60 != 0) {
        D_001C4B60--;
        if (D_001C4B60 == 0) {
            D_001C4B60 = 0;
        }
    }
    if (D_001C4B50 == 0) {
        return;
    }
    if (D_001C4B52 != 0) {
        func_09F878(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_09F8B0(4) != 0) {
            D_001C4B52 = 0;
        }
        return;
    }
    if (D_001C4BEC != 0) {
        if (D_001C4B53 != 0 && func_023278(D_001FBC00) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_023F50(D_001FBD60, D_001C4B54);
            func_024238();
            if (D_001C4B67 != 0) {
                func_023FE8(D_001FBD60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_023278(D_001FBC00) != 0) {
            if (D_001C4B65 != 0) {
                return;
            }
            D_001C4BEC(D_001C4BF0);
            D_001C4B65 = 1;
        }
        if (D_001C4B65 == 0) {
            func_024820();
            D_001C4B51 = 0;
            func_023F50(D_001FBD60, D_001C4B54);
        }
    } else {
        func_023FE8(D_001FBD60, 1);
        ReleaseBufferCache__Fv();
    }
}
