/* RAC5 role
 * Symbol: func_1CDA60
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_1CE2C0 throws the pickup, func_1CDB00 integrates its fall,
 *   func_1CDC70 steers it to a target and func_1CDC38 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1CDA60; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1CDA60 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_002520DC;
extern int func_1CE2C0(AmmoPickup *, int);
extern void func_1CDC18(AmmoPickup *);
extern void func_1CDB00(AmmoPickup *);
extern void func_1CDC38(AmmoPickup *, float);
extern void func_1CDC70(AmmoPickup *);

void func_1CDA60(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_002520DC;
        func_1CE2C0(pickup, 1);
        break;
    case 2:
        func_1CDC18(pickup);
        break;
    case 1:
        func_1CDB00(pickup);
        break;
    case 4:
        func_1CDC38(pickup, time);
        break;
    case 3:
        func_1CDC70(pickup);
        break;
    }
}
