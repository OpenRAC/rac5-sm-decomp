/* RAC5 role
 * Symbol: func_0262F0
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
 * Evidence: func_026258 opens the movie, func_025580 tells whether one is
 *   open, func_026540 plays and closes it and returns the playback result, and
 *   func_026BF0 clears one flag of the player. LEVEL_01:0x026938 passes the
 *   stored movie name and 1.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0262F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0262F0 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_01:0x0262F0 -- placement copy of FRONTEND_001240.c: waits for the buffer cache, then runs the load loop until it finishes. */
typedef struct Cache {
    char pad0[0x34];
    unsigned char b34;
} Cache;

extern Cache *D_002313A8;
extern char D_0022FD00[];
extern unsigned char D_001F3ED0;
extern unsigned char D_001F3ED1;
extern unsigned char D_001F3EE7;
extern MovieCompletion D_001F3F68;
extern void *D_001F3F70;

extern unsigned BufferCacheInUse__Fv(void);
extern void AllocateBufferCache__FUi(unsigned size);
extern int GetBufferCachePtr__Fv(void);
extern void ReleaseBufferCache__Fv(void);
extern void func_0A1130(int a, unsigned b);
extern void func_0A0FC0(int a);
extern int func_026258(void *a, int b);
extern int func_029648(void);
extern int func_025580(char *);
extern int func_026540(void);
extern void func_026BF0(void);

int func_0262F0(void *a, int b)
{
    int result;
    int f;
    int r;

    result = 0;
    if (BufferCacheInUse__Fv() == 0xFFFFFFFF) {
        AllocateBufferCache__FUi(0x200000);
    }
    while (!GetBufferCachePtr__Fv()) {
        func_0A1130(1, 0xFFFFFFFF);
        func_0A0FC0(0);
    }
    do {
        if (!D_002313A8->b34) {
            while (!D_002313A8->b34) {
            }
        }
        if (D_001F3ED1) {
            break;
        }
        if (func_026258(a, b)) {
            do {
                f = D_002313A8->b34;
                r = ((int (*)(int))func_029648)(0);
                D_001F3EE7 = (f ^ 1) | (r != 0);
            } while (!func_025580(D_0022FD00) && !D_001F3EE7);
            if (!D_001F3EE7) {
                result = func_026540();
            } else {
                func_026BF0();
                D_001F3ED1 = 0;
            }
        } else {
            if (D_001F3F68 && D_002313A8->b34) {
                D_001F3F68(D_001F3F70);
            }
            D_001F3ED0 = 0;
            D_001F3EE7 = 0;
        }
    } while (D_001F3EE7);
    ReleaseBufferCache__Fv();
    return result;
}
