/* RAC5 role
 * Symbol: func_025BD0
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
 * Evidence: func_025B38 opens the movie, func_024E60 tells whether one is
 *   open, func_025E20 plays and closes it and returns the playback result, and
 *   func_0264D0 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x025BD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x025BD0 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_10:0x025BD0 -- placement copy of LEVEL_01_0262F0.c: placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_0023A7A8;
extern char D_00239100[];
extern unsigned char D_001FCED0;
extern unsigned char D_001FCED1;
extern unsigned char D_001FCEE7;
extern MovieCompletion D_001FCF68;
extern void *D_001FCF70;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_0A2248(int a, unsigned b);
extern void func_0A20D8(int a);
extern int func_025B38(void *a, int b);
extern int func_029420(void);
extern int func_024E60(char *);
extern int func_025E20(void);
extern void func_0264D0(void);

int func_025BD0(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_0A2248(1, 0xFFFFFFFF);
        func_0A20D8(0);
    }
    do {
        if (!D_0023A7A8->b34) {
            while (!D_0023A7A8->b34) {
            }
        }
        if (D_001FCED1) {
            break;
        }
        if (func_025B38(a, b)) {
            do {
                f = D_0023A7A8->b34;
                r = ((int (*)(int))func_029420)(0);
                D_001FCEE7 = (f ^ 1) | (r != 0);
            } while (!func_024E60(D_00239100) && !D_001FCEE7);
            if (!D_001FCEE7) {
                result = func_025E20();
            } else {
                func_0264D0();
                D_001FCED1 = 0;
            }
        } else {
            if (D_001FCF68 && D_0023A7A8->b34) {
                D_001FCF68(D_001FCF70);
            }
            D_001FCED0 = 0;
            D_001FCEE7 = 0;
        }
    } while (D_001FCEE7);
    ReleaseBufferCache__Fv();
    return result;
}
