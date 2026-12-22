/* RAC5 role
 * Symbol: func_16B730
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_16BFB0 throws the pickup, func_16B7D0 integrates its fall,
 *   func_16B940 steers it to a target and func_16B908 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x16B730; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x16B730 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001BF2C4;
extern int func_16BFB0(AmmoPickup *, int);
extern void func_16B8E8(AmmoPickup *);
extern void func_16B7D0(AmmoPickup *);
extern void func_16B908(AmmoPickup *, float);
extern void func_16B940(AmmoPickup *);

void func_16B730(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001BF2C4;
        func_16BFB0(pickup, 1);
        break;
    case 2:
        func_16B8E8(pickup);
        break;
    case 1:
        func_16B7D0(pickup);
        break;
    case 4:
        func_16B908(pickup, time);
        break;
    case 3:
        func_16B940(pickup);
        break;
    }
}
