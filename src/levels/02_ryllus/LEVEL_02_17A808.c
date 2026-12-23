#define ACTIVE_PARTICLE D_0020B358
#define DESTROY_PARTICLE func_09DF10
#include "particle_release_slot.h" /* sha256: 25ff819547b53b355edc219bb7bda57d6702a0bf050a6ece6403776e1e781bd9 */

extern void func_17B2D8(char *object);

void func_17A808(ParticleOwner *object)
{
    void **slot = object->particle_slots;

    func_17B2D8((char *)object);
    release_particle(slot);
}

/* RAC5 role
 * Symbol: func_17A808
 * Name: DeactivateDart
 * Kind: descriptive
 * Subsystem: Objects / Dart
 * Confidence: high
 * Behavior: Deactivates a dart. It stops the sound of its flight, releases
 *   the one particle in its state and clears the slot.
 * Evidence: The class table names this callback Dart::deactivate. The
 *   variables of the class name the pointer at 0x1C pMoveSound, and
 *   func_17B2D8 stops that sound and clears the pointer. func_09DF10 is
 *   PAR_UnitDestroy; the particle that is being updated, in D_0020B358, is
 *   cleared there instead of released. What the particle shows is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x17A808; one complete USA placement
 */
