/* RAC5 role
 * Symbol: func_024990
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
 * Evidence: func_0011A8 opens the movie whose name is in D_0010A920,
 *   func_0004D8 tells whether one is open, func_001498 plays and closes it,
 *   and func_001240 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_00027DFC holds the callback with its argument D_00027E00. The
 *   names of the single flags are inferred from this use.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x024A38
 */

/* FRONTEND.REL:0x001598 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_001FE828;
extern unsigned char D_001C72D0;
extern unsigned char D_001C72D1;
extern unsigned char D_001C72D2;
extern unsigned char D_001C72D3;
extern unsigned char D_001C72D4;
extern int D_001C72E0;
extern unsigned char D_001C72E5;
extern unsigned char D_001C72E7;
extern unsigned char D_001C72E8;
extern void (*D_001C736C)(int);
extern int D_001C7370;
extern char D_001FD2E0[];
extern char D_001FD180[];

extern void func_0234E0(void);
extern int func_0242A0(void *p, int flag);
extern int func_0271B8(int a);
extern int func_0235C8(char *p);
extern void func_024C48(void);
extern void func_09CD40(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_09CD78(int a);
extern int func_024588(void);
extern int func_024338(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_001FE828->flag;
}

void func_024990(void)
{
    if (!Active()) {
        if (D_001C72D1 != 0) {
            func_0234E0();
            D_001C72E8 = 1;
        }
        return;
    }
    if (Active() && D_001C72E8 != 0) {
        func_0242A0(D_001FD2E0, D_001C72D4);
        D_001C72E8 = 0;
        D_001C72D0 = 1;
        do {
            int active = Active();
            int cancel = func_0271B8(0);

            D_001C72E7 = (active ^ 1) | (cancel != 0);
        } while (!func_0235C8(D_001FD180) && D_001C72E7 == 0);
        if (D_001C72E7 != 0) {
            func_024C48();
            D_001C72D1 = 0;
            D_001C72E8 = 1;
            return;
        }
    }
    if (D_001C72E0 != 0) {
        D_001C72E0--;
        if (D_001C72E0 == 0) {
            D_001C72E0 = 0;
        }
    }
    if (D_001C72D0 == 0) {
        return;
    }
    if (D_001C72D2 != 0) {
        func_09CD40(4, 0xFF000000, 0x13, 0x13, 0x1F, 1);
        if (func_09CD78(4) != 0) {
            D_001C72D2 = 0;
        }
        return;
    }
    if (D_001C736C != 0) {
        if (D_001C72D3 != 0 && func_0235C8(D_001FD180) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_0242A0(D_001FD2E0, D_001C72D4);
            func_024588();
            if (D_001C72E7 != 0) {
                func_024338(D_001FD2E0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_0235C8(D_001FD180) != 0) {
            if (D_001C72E5 != 0) {
                return;
            }
            D_001C736C(D_001C7370);
            D_001C72E5 = 1;
        }
        if (D_001C72E5 == 0) {
            func_024C48();
            D_001C72D1 = 0;
            func_0242A0(D_001FD2E0, D_001C72D4);
        }
    } else {
        func_024338(D_001FD2E0, 1);
        ReleaseBufferCache__Fv();
    }
}
