#define ACTIVE_PARTICLE D_0020F858
#define DESTROY_PARTICLE func_09A948
#include "flamethrower_particle_layout.h" /* sha256: cc62251a5cb212cda11f64131dd6d2ad674426698397b0cc523eb3c27178a95b */

void func_17F9C0(FlamethrowerOwner *object)
{
#include "flamethrower_deactivate.h" /* sha256: f06eade916be06b69340a506b97e021ee8ec13e73f4ed8e9241b80b6a75795a4 */
}

/* RAC5 role
 * Symbol: func_17F9C0
 * Name: DeactivateFlamethrower
 * Kind: descriptive
 * Subsystem: Weapons / Flamethrower
 * Confidence: high
 * Behavior: Deactivates the flamethrower. While the release time after the
 *   last burst of flame is running it frees the remaining flame particles
 *   and clears their slots. In every case it clears the pointer to the
 *   player who holds the weapon.
 * Evidence: The class table names this callback Flamethrower::deactivate.
 *   The update at LEVEL_01:0x172560 uses the same state: the player at
 *   0x00, the number of particles at 0x04, the release time at 0x08, which
 *   becomes 300 when firing ends, and the particles from 0x18. func_09A948
 *   is PAR_UnitDestroy; the particle that is being updated, in D_0020F858,
 *   is cleared there instead of released.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17F9C0; 16 complete USA placements
 *   share this behavior
 */
