#define ACTIVE_PARTICLE D_0020EA18
#define DESTROY_PARTICLE func_0975C8
#include "particle_release_slot.h" /* sha256: 25ff819547b53b355edc219bb7bda57d6702a0bf050a6ece6403776e1e781bd9 */

void func_1630F0(ParticleOwner *object)
{
    void **slot = object->particle_slots;
    unsigned int i;

    release_particle(slot);
    ++slot;
    for (i = 0; i < 5; ++i) {
        release_particle(slot);
        ++slot;
    }
}

/* RAC5 role
 * Symbol: func_1630F0
 * Name: DeactivateDroneShot
 * Kind: descriptive
 * Subsystem: Weapons / Drone shot
 * Confidence: high
 * Behavior: Deactivates a drone shot. It releases the glow particle and the
 *   five sparks of the shot and clears their six slots.
 * Evidence: The class table names this callback Drone01Shot::deactivate.
 *   The activation at LEVEL_03:0x162E08 creates the same six particles and
 *   calls this function when one of them cannot be created. func_0975C8 is
 *   PAR_UnitDestroy; the particle that is being updated, in D_0020EA18, is
 *   cleared there instead of released.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1630F0; one complete USA placement
 */
