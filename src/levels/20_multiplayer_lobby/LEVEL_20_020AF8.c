/* RAC5 role
 * Symbol: func_020AF8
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
 * Evidence: func_020A60 opens the movie, func_01FD88 tells whether one is
 *   open, func_020D48 plays and closes it and returns the playback result, and
 *   func_021330 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x020AF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x020AF8 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_20:0x020AF8 -- placement copy of LEVEL_01_0262F0.c: placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_00137A28;
extern char D_00136380[];
extern unsigned char D_001040B8;
extern unsigned char D_001040B9;
extern unsigned char D_001040CF;
extern MovieCompletion D_00104150;
extern void *D_00104158;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_07AA88(int a, unsigned b);
extern void func_07A918(int a);
extern int func_020A60(void *a, int b);
extern int func_023BA8(void);
extern int func_01FD88(char *);
extern int func_020D48(void);
extern void func_021330(void);

int func_020AF8(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_07AA88(1, 0xFFFFFFFF);
        func_07A918(0);
    }
    do {
        if (!D_00137A28->b34) {
            while (!D_00137A28->b34) {
            }
        }
        if (D_001040B9) {
            break;
        }
        if (func_020A60(a, b)) {
            do {
                f = D_00137A28->b34;
                r = ((int (*)(int))func_023BA8)(0);
                D_001040CF = (f ^ 1) | (r != 0);
            } while (!func_01FD88(D_00136380) && !D_001040CF);
            if (!D_001040CF) {
                result = func_020D48();
            } else {
                func_021330();
                D_001040B9 = 0;
            }
        } else {
            if (D_00104150 && D_00137A28->b34) {
                D_00104150(D_00104158);
            }
            D_001040B8 = 0;
            D_001040CF = 0;
        }
    } while (D_001040CF);
    ReleaseBufferCache__Fv();
    return result;
}
