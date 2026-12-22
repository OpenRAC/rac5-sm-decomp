/* RAC5 role
 * Symbol: func_197088
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_1978E8 throws the pickup, func_197128 integrates its fall,
 *   func_197298 steers it to a target and func_197260 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x197088; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x197088 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001F7AFC;
extern int func_1978E8(AmmoPickup *, int);
extern void func_197240(AmmoPickup *);
extern void func_197128(AmmoPickup *);
extern void func_197260(AmmoPickup *, float);
extern void func_197298(AmmoPickup *);

void func_197088(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001F7AFC;
        func_1978E8(pickup, 1);
        break;
    case 2:
        func_197240(pickup);
        break;
    case 1:
        func_197128(pickup);
        break;
    case 4:
        func_197260(pickup, time);
        break;
    case 3:
        func_197298(pickup);
        break;
    }
}
