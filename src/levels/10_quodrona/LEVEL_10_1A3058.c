/* RAC5 role
 * Symbol: func_1A3058
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_1A38B8 throws the pickup, func_1A30F8 integrates its fall,
 *   func_1A3268 steers it to a target and func_1A3230 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A3058; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1A3058 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_00211874;
extern int func_1A38B8(AmmoPickup *, int);
extern void func_1A3210(AmmoPickup *);
extern void func_1A30F8(AmmoPickup *);
extern void func_1A3230(AmmoPickup *, float);
extern void func_1A3268(AmmoPickup *);

void func_1A3058(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_00211874;
        func_1A38B8(pickup, 1);
        break;
    case 2:
        func_1A3210(pickup);
        break;
    case 1:
        func_1A30F8(pickup);
        break;
    case 4:
        func_1A3230(pickup, time);
        break;
    case 3:
        func_1A3268(pickup);
        break;
    }
}
