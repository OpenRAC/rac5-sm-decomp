/* RAC5 role
 * Symbol: func_16A878
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_16B0F8 throws the pickup, func_16A918 integrates its fall,
 *   func_16AA88 steers it to a target and func_16AA50 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16A878; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x16A878 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001BE094;
extern int func_16B0F8(AmmoPickup *, int);
extern void func_16AA30(AmmoPickup *);
extern void func_16A918(AmmoPickup *);
extern void func_16AA50(AmmoPickup *, float);
extern void func_16AA88(AmmoPickup *);

void func_16A878(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001BE094;
        func_16B0F8(pickup, 1);
        break;
    case 2:
        func_16AA30(pickup);
        break;
    case 1:
        func_16A918(pickup);
        break;
    case 4:
        func_16AA50(pickup, time);
        break;
    case 3:
        func_16AA88(pickup);
        break;
    }
}
