/* RAC5 role
 * Symbol: func_025200
 * Name: PlayMovieFile
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Plays one movie. It allocates the buffer cache when it is not in
 *   use and waits for it. It then waits for the active byte of the shared
 *   state, opens the movie with the two arguments, waits until it is open,
 *   plays it and closes it. When the active byte drops during the wait, the
 *   movie is opened again. Releases the buffer cache and returns the result of
 *   the playback, or 0 when a movie was already open.
 * Evidence: func_025168 opens the movie, func_024490 tells whether one is
 *   open, func_025450 plays and closes it and returns the playback result, and
 *   func_025B00 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x025200; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x025200 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_05:0x025200 -- placement copy of LEVEL_01_0262F0.c: placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_0021D0A8;
extern char D_0021BA00[];
extern unsigned char D_001E3250;
extern unsigned char D_001E3251;
extern unsigned char D_001E3267;
extern MovieCompletion D_001E32E8;
extern void *D_001E32F0;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_09F6F0(int a, unsigned b);
extern void func_09F580(int a);
extern int func_025168(void *a, int b);
extern int func_0282C0(void);
extern int func_024490(char *);
extern int func_025450(void);
extern void func_025B00(void);

int func_025200(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_09F6F0(1, 0xFFFFFFFF);
        func_09F580(0);
    }
    do {
        if (!D_0021D0A8->b34) {
            while (!D_0021D0A8->b34) {
            }
        }
        if (D_001E3251) {
            break;
        }
        if (func_025168(a, b)) {
            do {
                f = D_0021D0A8->b34;
                r = ((int (*)(int))func_0282C0)(0);
                D_001E3267 = (f ^ 1) | (r != 0);
            } while (!func_024490(D_0021BA00) && !D_001E3267);
            if (!D_001E3267) {
                result = func_025450();
            } else {
                func_025B00();
                D_001E3251 = 0;
            }
        } else {
            if (D_001E32E8 && D_0021D0A8->b34) {
                D_001E32E8(D_001E32F0);
            }
            D_001E3250 = 0;
            D_001E3267 = 0;
        }
    } while (D_001E3267);
    ReleaseBufferCache__Fv();
    return result;
}
