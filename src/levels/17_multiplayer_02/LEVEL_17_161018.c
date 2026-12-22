/* RAC5 role
 * Symbol: func_161018
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_161898 throws the pickup, func_1610B8 integrates its fall,
 *   func_161228 steers it to a target and func_1611F0 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x161018; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x161018 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001B15CC;
extern int func_161898(AmmoPickup *, int);
extern void func_1611D0(AmmoPickup *);
extern void func_1610B8(AmmoPickup *);
extern void func_1611F0(AmmoPickup *, float);
extern void func_161228(AmmoPickup *);

void func_161018(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001B15CC;
        func_161898(pickup, 1);
        break;
    case 2:
        func_1611D0(pickup);
        break;
    case 1:
        func_1610B8(pickup);
        break;
    case 4:
        func_1611F0(pickup, time);
        break;
    case 3:
        func_161228(pickup);
        break;
    }
}
