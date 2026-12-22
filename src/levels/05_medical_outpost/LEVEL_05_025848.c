/* RAC5 role
 * Symbol: func_025848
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
 * Evidence: func_025168 opens the movie whose name is in D_0021BB60,
 *   func_024490 tells whether one is open, func_025450 plays and closes it,
 *   and func_025200 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_001E32EC holds the callback with its argument D_001E32F0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x025848; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x025848 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_0021D0A8;
extern unsigned char D_001E3250;
extern unsigned char D_001E3251;
extern unsigned char D_001E3252;
extern unsigned char D_001E3253;
extern unsigned char D_001E3254;
extern int D_001E3260;
extern unsigned char D_001E3265;
extern unsigned char D_001E3267;
extern unsigned char D_001E3268;
extern void (*D_001E32EC)(int);
extern int D_001E32F0;
extern char D_0021BB60[];
extern char D_0021BA00[];

extern void func_024430(void);
extern int func_025168(void *p, int flag);
extern int func_0282C0(void);
extern int func_024490(char *p);
extern void func_025B00(void);
extern void func_0A45C0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A45F8(int a);
extern int func_025450(void);
extern int func_025200(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_0021D0A8->flag;
}

void func_025848(void)
{
    if (!Active()) {
        if (D_001E3251 != 0) {
            func_024430();
            D_001E3268 = 1;
        }
        return;
    }
    if (Active() && D_001E3268 != 0) {
        func_025168(D_0021BB60, D_001E3254);
        D_001E3268 = 0;
        D_001E3250 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_0282C0)(0);

            D_001E3267 = (active ^ 1) | (cancel != 0);
        } while (!func_024490(D_0021BA00) && D_001E3267 == 0);
        if (D_001E3267 != 0) {
            func_025B00();
            D_001E3251 = 0;
            D_001E3268 = 1;
            return;
        }
    }
    if (D_001E3260 != 0) {
        D_001E3260--;
        if (D_001E3260 == 0) {
            D_001E3260 = 0;
        }
    }
    if (D_001E3250 == 0) {
        return;
    }
    if (D_001E3252 != 0) {
        func_0A45C0(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0A45F8(4) != 0) {
            D_001E3252 = 0;
        }
        return;
    }
    if (D_001E32EC != 0) {
        if (D_001E3253 != 0 && func_024490(D_0021BA00) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_025168(D_0021BB60, D_001E3254);
            func_025450();
            if (D_001E3267 != 0) {
                func_025200(D_0021BB60, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_024490(D_0021BA00) != 0) {
            if (D_001E3265 != 0) {
                return;
            }
            D_001E32EC(D_001E32F0);
            D_001E3265 = 1;
        }
        if (D_001E3265 == 0) {
            func_025B00();
            D_001E3251 = 0;
            func_025168(D_0021BB60, D_001E3254);
        }
    } else {
        func_025200(D_0021BB60, 1);
        ReleaseBufferCache__Fv();
    }
}
