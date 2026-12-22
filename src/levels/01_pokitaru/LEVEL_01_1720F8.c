/* RAC5 role
 * Symbol: func_1720F8
 * Name: ReleaseParticleTables
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Releases the two tables of 21 particle units held by an object
 *   and clears every entry. An entry that is also the one stored in D_001F6398
 *   only clears that global. It then resets the object's byte at 0x46 and
 *   stops the object's sound when its settings enable one.
 * Evidence: func_097840 is the body named PAR_UnitDestroy, and func_080B38
 *   clears the voice link and stops a positional sound. The two tables lie at
 *   0x00 and 0x54 of the object's record and the sound follows them at 0xA8.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1720F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1720F8 */
typedef struct {
    int a[0x15];
    int b[0x15];
    int sound;
} Tables;

typedef struct {
    char pad0[0xC];
    unsigned char hasSound;
} Info;

typedef struct {
    char pad0[0x46];
    unsigned char slot;
    char pad47[0x54 - 0x47];
    Info *info;
    Tables *tables;
} Actor;

extern int D_001F6398;
extern void func_097840(int h);
extern void func_080B38(int sound);

#define RELEASE_HANDLE(slot)         \
    do {                             \
        int h = (slot);              \
                                     \
        if (h != 0) {                \
            if (h == D_001F6398)     \
                D_001F6398 = 0;      \
            else                     \
                func_097840(h);      \
        }                            \
        (slot) = 0;                  \
    } while (0)

void func_1720F8(Actor *o)
{
    Tables *t = o->tables;
    Info *info = o->info;
    int i;
    int j;

    for (i = 0; i != 0x15; i++) {
        RELEASE_HANDLE(t->a[i]);
    }
    for (j = 0; j != 0x15; j++) {
        RELEASE_HANDLE(t->b[j]);
        t->b[j] = 0;
    }
    o->slot = 0;
    if (info->hasSound) {
        func_080B38(t->sound);
    }
}
