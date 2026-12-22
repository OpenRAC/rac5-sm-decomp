/* RAC5 role
 * Symbol: func_0271C8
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
 * Evidence: func_026AD8 opens the movie whose name is in D_0027F0E0,
 *   func_025E00 tells whether one is open, func_026DC0 plays and closes it,
 *   and func_026B70 does all these steps in one call. BufferCacheInUse,
 *   AllocateBufferCache, GetBufferCachePtr and ReleaseBufferCache manage the
 *   buffer. D_0023CAEC holds the callback with its argument D_0023CAF0. The
 *   names of the single flags are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0271C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0271C8 */
typedef struct {
    char pad0[0x34];
    unsigned char flag;
} Cfg;

extern Cfg *D_00280628;
extern unsigned char D_0023CA50;
extern unsigned char D_0023CA51;
extern unsigned char D_0023CA52;
extern unsigned char D_0023CA53;
extern unsigned char D_0023CA54;
extern int D_0023CA60;
extern unsigned char D_0023CA65;
extern unsigned char D_0023CA67;
extern unsigned char D_0023CA68;
extern void (*D_0023CAEC)(int);
extern int D_0023CAF0;
extern char D_0027F0E0[];
extern char D_0027EF80[];

extern void func_025D18(void);
extern int func_026AD8(void *p, int flag);
extern int func_029BC0(void);
extern int func_025E00(char *p);
extern void func_027480(void);
extern void func_0B08F8(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0B0930(int a);
extern int func_026DC0(void);
extern int func_026B70(void *p, int b);
extern unsigned int BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int n);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);

static __inline__ unsigned char Active(void)
{
    return D_00280628->flag;
}

void func_0271C8(void)
{
    if (!Active()) {
        if (D_0023CA51 != 0) {
            func_025D18();
            D_0023CA68 = 1;
        }
        return;
    }
    if (Active() && D_0023CA68 != 0) {
        func_026AD8(D_0027F0E0, D_0023CA54);
        D_0023CA68 = 0;
        D_0023CA50 = 1;
        do {
            int active = Active();
            int cancel = ((int (*)(int a))func_029BC0)(0);

            D_0023CA67 = (active ^ 1) | (cancel != 0);
        } while (!func_025E00(D_0027EF80) && D_0023CA67 == 0);
        if (D_0023CA67 != 0) {
            func_027480();
            D_0023CA51 = 0;
            D_0023CA68 = 1;
            return;
        }
    }
    if (D_0023CA60 != 0) {
        D_0023CA60--;
        if (D_0023CA60 == 0) {
            D_0023CA60 = 0;
        }
    }
    if (D_0023CA50 == 0) {
        return;
    }
    if (D_0023CA52 != 0) {
        func_0B08F8(4, 0xFF000000, 0x10, 0x10, 0x25, 1);
        if (func_0B0930(4) != 0) {
            D_0023CA52 = 0;
        }
        return;
    }
    if (D_0023CAEC != 0) {
        if (D_0023CA53 != 0 && func_025E00(D_0027EF80) != 0 && Active()) {
            if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
                AllocateBufferCache__FUi(0x200000);
            }
            if (GetBufferCachePtr__Fv() == 0) {
                return;
            }
            func_026AD8(D_0027F0E0, D_0023CA54);
            func_026DC0();
            if (D_0023CA67 != 0) {
                func_026B70(D_0027F0E0, 1);
            }
            ReleaseBufferCache__Fv();
            return;
        }
        if (func_025E00(D_0027EF80) != 0) {
            if (D_0023CA65 != 0) {
                return;
            }
            D_0023CAEC(D_0023CAF0);
            D_0023CA65 = 1;
        }
        if (D_0023CA65 == 0) {
            func_027480();
            D_0023CA51 = 0;
            func_026AD8(D_0027F0E0, D_0023CA54);
        }
    } else {
        func_026B70(D_0027F0E0, 1);
        ReleaseBufferCache__Fv();
    }
}
