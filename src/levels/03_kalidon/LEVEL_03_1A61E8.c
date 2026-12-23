/* RAC5 role
 * Symbol: func_1A61E8
 * Name: MarkOrReleaseParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: On the first call for a particle it only sets the particle's
 *   mark byte. On a later call it releases the particle: it clears the active
 *   record when that is this particle, otherwise it calls func_0975C8.
 * Evidence: The release branch is the common particle release, with the
 *   active record in D_0020EA18 and func_0975C8 as the general path. Which
 *   effect uses this callback is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A61E8; one complete USA placement
 */

/* LEVEL_03.REL:0x1A61E8 */
typedef struct Particle {
    char pad_00[0x24];
    int marked;
} Particle;

struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_0020EA18;
extern void func_0975C8(Particle *particle);

static __inline__ void Release(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_0020EA18.record)
            D_0020EA18.record = 0;
        else
            func_0975C8(particle);
    }
}

void func_1A61E8(Particle *particle)
{
    if (particle->marked != 0)
        Release(particle);
    else
        particle->marked = 1;
}
