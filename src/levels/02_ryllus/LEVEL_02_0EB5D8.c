/* RAC5 role
 * Symbol: func_0EB5D8
 * Name: SpawnLineParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Builds the key of a particle emitter from the blend mode,
 *   texture, mode and an alternate flag, sets the lowest bit of its flag byte
 *   and looks the emitter up. When one exists, it emits one line particle with
 *   the given end points, sizes, durations, turn, colors and rate.
 * Evidence: func_0EB220 fills the key, func_09D330 returns the emitter
 *   number or -1, and func_0EB2E0 is the function that emits a line particle.
 *   One integer parameter that callers pass is not read.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0EB5D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0EB5D8 */
typedef struct {
    char pad_00[0xA];
    unsigned char flags_0A;
    char pad_0B[5];
} Key;

extern void func_0EB220(Key *key, int blend, int texture, int mode, int alternate);
extern int func_09D330(Key *key);
extern void func_0EB2E0(int emitter, void *start, void *end, float size, float growth, float frames_a, float frames_b,
                        float turn, float spin, unsigned int color, float alpha, int kind, float rate, int tint);

void func_0EB5D8(int blend, void *start, void *end, float size, float growth, float frames_a, float frames_b,
                 float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate,
                 int unread, int alternate, int kind, int tint)
{
    Key key;
    int emitter;

    func_0EB220(&key, blend, texture, mode, alternate);
    key.flags_0A |= 1;
    emitter = func_09D330(&key);
    if (emitter != -1) {
        func_0EB2E0(emitter, start, end, size, growth, frames_a, frames_b, turn, spin, color, alpha, kind, rate, tint);
    }
}
