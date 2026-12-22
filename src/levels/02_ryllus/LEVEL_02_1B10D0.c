/* RAC5 role
 * Symbol: func_1B10D0
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_1B1930 throws the pickup, func_1B1170 integrates its fall,
 *   func_1B12E0 steers it to a target and func_1B12A8 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B10D0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1B10D0 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_0021D99C;
extern int func_1B1930(AmmoPickup *, int);
extern void func_1B1288(AmmoPickup *);
extern void func_1B1170(AmmoPickup *);
extern void func_1B12A8(AmmoPickup *, float);
extern void func_1B12E0(AmmoPickup *);

void func_1B10D0(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_0021D99C;
        func_1B1930(pickup, 1);
        break;
    case 2:
        func_1B1288(pickup);
        break;
    case 1:
        func_1B1170(pickup);
        break;
    case 4:
        func_1B12A8(pickup, time);
        break;
    case 3:
        func_1B12E0(pickup);
        break;
    }
}
