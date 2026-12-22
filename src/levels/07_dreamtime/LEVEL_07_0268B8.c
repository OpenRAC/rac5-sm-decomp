/* RAC5 role
 * Symbol: func_0268B8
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
 * Evidence: func_026820 opens the movie, func_025B48 tells whether one is
 *   open, func_026B08 plays and closes it and returns the playback result, and
 *   func_0271B8 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0268B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0268B8 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_07:0x0268B8 -- placement copy of LEVEL_01_0262F0.c: placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_00246CA8;
extern char D_00245600[];
extern unsigned char D_002081D0;
extern unsigned char D_002081D1;
extern unsigned char D_002081E7;
extern MovieCompletion D_00208268;
extern void *D_00208270;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_0A3130(int a, unsigned b);
extern void func_0A2FC0(int a);
extern int func_026820(void *a, int b);
extern int func_029988(void);
extern int func_025B48(char *);
extern int func_026B08(void);
extern void func_0271B8(void);

int func_0268B8(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_0A3130(1, 0xFFFFFFFF);
        func_0A2FC0(0);
    }
    do {
        if (!D_00246CA8->b34) {
            while (!D_00246CA8->b34) {
            }
        }
        if (D_002081D1) {
            break;
        }
        if (func_026820(a, b)) {
            do {
                f = D_00246CA8->b34;
                r = ((int (*)(int))func_029988)(0);
                D_002081E7 = (f ^ 1) | (r != 0);
            } while (!func_025B48(D_00245600) && !D_002081E7);
            if (!D_002081E7) {
                result = func_026B08();
            } else {
                func_0271B8();
                D_002081D1 = 0;
            }
        } else {
            if (D_00208268 && D_00246CA8->b34) {
                D_00208268(D_00208270);
            }
            D_002081D0 = 0;
            D_002081E7 = 0;
        }
    } while (D_002081E7);
    ReleaseBufferCache__Fv();
    return result;
}
