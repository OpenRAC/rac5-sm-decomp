/* RAC5 role
 * Symbol: func_15BAB0
 * Name: ReturnCarriedObject
 * Kind: inferred
 * Subsystem: Moby / Multiplayer
 * Confidence: medium
 * Behavior: Puts a carried object of a multiplayer level in state 3 with
 *   func_15B170 and, when the sound at D_001BEFF4 is loaded, plays it at the
 *   object with its own volume, pitch and distances.
 * Evidence: func_15B170 is the state change of this object class; its case 3
 *   clears the carrier. LEVEL_19:0x15B540 passes this function as a callback
 *   while the object is in state 2, so it runs later. That the object is a
 *   flag is likely but not proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15BAB0; one complete USA placement
 */

/* LEVEL_19.REL:0x15BAB0 */
struct Moby;

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

extern struct {
    struct Sound *sound;
} D_001BEFF4;
extern void func_15B170(struct Moby *moby, unsigned char state, int quiet);
extern void func_073660(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_073660(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

void func_15BAB0(struct Moby *moby)
{
    func_15B170(moby, 3, 0);
    PlaySound(moby, D_001BEFF4.sound);
}
