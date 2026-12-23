#define ACTIVE_PARTICLE D_001C7018
#define DESTROY_PARTICLE func_090798
#include "particle_release_slot.h" /* sha256: 25ff819547b53b355edc219bb7bda57d6702a0bf050a6ece6403776e1e781bd9 */

void func_137A90(ParticleOwner *object)
{
#include "agents_rocket_deactivate.h" /* sha256: 9dcdec84164f677b4a3316b7044701c06638b1346e819a9044af03de7b43e258 */
}

/* RAC5 role
 * Symbol: func_137A90
 * Name: DeactivateAgentsRocket
 * Kind: descriptive
 * Subsystem: Weapons / Agents rocket
 * Confidence: high
 * Behavior: Deactivates an agents rocket. It releases the four particles in
 *   the second to fifth word of its state and clears these words.
 * Evidence: The class table names this callback AgentsRocket::deactivate.
 *   The activation at LEVEL_01:0x141F00 clears the same four words, and the
 *   update at LEVEL_01:0x142028 moves the four effects behind the rocket.
 *   func_090798 is PAR_UnitDestroy; the particle that is being updated, in
 *   D_001C7018, is cleared there instead of released. Which effect stands
 *   in which word is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x137A90; 12 complete USA placements
 *   share this behavior
 */
