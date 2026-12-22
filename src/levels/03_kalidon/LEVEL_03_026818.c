/* RAC5 role
 * Symbol: func_026818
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
 * Evidence: func_026128 opens the movie whose name is in D_0024ACE0,
 *   func_025450 tells whether one is open, func_026410 plays and closes it,
 *   and func_0261C0 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_0020C5EC holds the callback with its argument D_0020C5F0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x026818; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x026818 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0024C228;
extern unsigned char D_0020C550;
extern unsigned char D_0020C551;
extern unsigned char D_0020C552;
extern unsigned char D_0020C553;
extern unsigned char D_0020C554;
extern int D_0020C560;
extern unsigned char D_0020C565;
extern unsigned char D_0020C567;
extern unsigned char D_0020C568;
extern void (*D_0020C5EC)(int);
extern int D_0020C5F0;
extern char D_0024ACE0[];
extern char D_0024AB80[];

extern void func_025368(void);
extern int func_026128(void *p, int flag);
extern int func_029440(void);
extern int func_025450(char *p);
extern void func_026AD0(void);
extern void func_0A5D80(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A5DB8(int a);
extern int func_026410(void);
extern int func_0261C0(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0024C228->flag;
}

void func_026818(void)
{
    if (!Active()) {
        if (D_0020C551 != 0) {
            func_025368();
            D_0020C568 = 1;
        }
        return;
    }
    if (Active() && D_0020C568 != 0) {
        func_026128(D_0024ACE0, D_0020C554);
        D_0020C568 = 0;
        D_0020C550 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029440)(0);

            D_0020C567 = (active ^ 1) | (cancel != 0);
        } while (!func_025450(D_0024AB80) && D_0020C567 == 0);
        if (D_0020C567 != 0) {
            func_026AD0();
            D_0020C551 = 0;
            D_0020C568 = 1;
            return;
        }
    }
    if (D_0020C560 != 0) {
        D_0020C560--;
        if (D_0020C560 == 0) {
            D_0020C560 = 0;
        }
    }
    if (D_0020C550 == 0) {
        return;
    }
    if (D_0020C552 != 0) {
        func_0A5D80(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A5DB8(4) != 0) {
            D_0020C552 = 0;
        }
        return;
    }
    if (D_0020C5EC != 0) {
        if (D_0020C553 != 0 && func_025450(D_0024AB80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_026128(D_0024ACE0, D_0020C554);
            func_026410();
            if (D_0020C567 != 0) {
                func_0261C0(D_0024ACE0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025450(D_0024AB80) != 0) {
            if (D_0020C565 != 0) {
                return;
            }
            D_0020C5EC(D_0020C5F0);
            D_0020C565 = 1;
        }
        if (D_0020C565 == 0) {
            func_026AD0();
            D_0020C551 = 0;
            func_026128(D_0024ACE0, D_0020C554);
        }
    } else {
        func_0261C0(D_0024ACE0, 1);
        ReleaseBufferCache__Fv();
    }
}
