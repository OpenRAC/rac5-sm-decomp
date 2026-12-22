/* RAC5 role
 * Symbol: func_1A71D8
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_1A7A38 throws the pickup, func_1A7278 integrates its fall,
 *   func_1A73E8 steers it to a target and func_1A73B0 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A71D8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A71D8 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_0022206C;
extern int func_1A7A38(AmmoPickup *, int);
extern void func_1A7390(AmmoPickup *);
extern void func_1A7278(AmmoPickup *);
extern void func_1A73B0(AmmoPickup *, float);
extern void func_1A73E8(AmmoPickup *);

void func_1A71D8(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_0022206C;
        func_1A7A38(pickup, 1);
        break;
    case 2:
        func_1A7390(pickup);
        break;
    case 1:
        func_1A7278(pickup);
        break;
    case 4:
        func_1A73B0(pickup, time);
        break;
    case 3:
        func_1A73E8(pickup);
        break;
    }
}
