/* RAC5 role
 * Symbol: func_023A90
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
 * Evidence: func_0239F8 opens the movie, func_022D20 tells whether one is
 *   open, func_023CE0 plays and closes it and returns the playback result, and
 *   func_0242C8 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x023A90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x023A90 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_19:0x023A90 -- placement copy of LEVEL_01_0262F0.c: placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_001E0228;
extern char D_001DEB80[];
extern unsigned char D_001A2B58;
extern unsigned char D_001A2B59;
extern unsigned char D_001A2B6F;
extern MovieCompletion D_001A2BF0;
extern void *D_001A2BF8;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_08FC20(int a, unsigned b);
extern void func_08FAB0(int a);
extern int func_0239F8(void *a, int b);
extern int func_026C48(void);
extern int func_022D20(char *);
extern int func_023CE0(void);
extern void func_0242C8(void);

int func_023A90(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_08FC20(1, 0xFFFFFFFF);
        func_08FAB0(0);
    }
    do {
        if (!D_001E0228->b34) {
            while (!D_001E0228->b34) {
            }
        }
        if (D_001A2B59) {
            break;
        }
        if (func_0239F8(a, b)) {
            do {
                f = D_001E0228->b34;
                r = ((int (*)(int))func_026C48)(0);
                D_001A2B6F = (f ^ 1) | (r != 0);
            } while (!func_022D20(D_001DEB80) && !D_001A2B6F);
            if (!D_001A2B6F) {
                result = func_023CE0();
            } else {
                func_0242C8();
                D_001A2B59 = 0;
            }
        } else {
            if (D_001A2BF0 && D_001E0228->b34) {
                D_001A2BF0(D_001A2BF8);
            }
            D_001A2B58 = 0;
            D_001A2B6F = 0;
        }
    } while (D_001A2B6F);
    ReleaseBufferCache__Fv();
    return result;
}
