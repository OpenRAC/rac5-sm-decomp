/* RAC5 role
 * Symbol: func_17F5F0
 * Name: ReleaseParticleTables
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Releases the two tables of 21 particle units held by an object
 *   and clears every entry. An entry that is also the one stored in D_0020F858
 *   only clears that global. It then resets the object's byte at 0x46 and
 *   stops the object's sound when its settings enable one.
 * Evidence: func_09A948 is the body named PAR_UnitDestroy, and func_083F98
 *   clears the voice link and stops a positional sound. The two tables lie at
 *   0x00 and 0x54 of the object's record and the sound follows them at 0xA8.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17F5F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17F5F0 */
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

extern int D_0020F858;
extern void func_09A948(int h);
extern void func_083F98(int sound);

#define RELEASE_HANDLE(slot)         \
    do {                             \
        int h = (slot);              \
                                     \
        if (h != 0) {                \
            if (h == D_0020F858)     \
                D_0020F858 = 0;      \
            else                     \
                func_09A948(h);      \
        }                            \
        (slot) = 0;                  \
    } while (0)

void func_17F5F0(Actor *o)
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
        func_083F98(t->sound);
    }
}
