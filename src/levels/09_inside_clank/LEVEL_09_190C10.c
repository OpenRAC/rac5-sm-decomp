/* RAC5 role
 * Symbol: func_190C10
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_191470 throws the pickup, func_190CB0 integrates its fall,
 *   func_190E20 steers it to a target and func_190DE8 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x190C10; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x190C10 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001F27B4;
extern int func_191470(AmmoPickup *, int);
extern void func_190DC8(AmmoPickup *);
extern void func_190CB0(AmmoPickup *);
extern void func_190DE8(AmmoPickup *, float);
extern void func_190E20(AmmoPickup *);

void func_190C10(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001F27B4;
        func_191470(pickup, 1);
        break;
    case 2:
        func_190DC8(pickup);
        break;
    case 1:
        func_190CB0(pickup);
        break;
    case 4:
        func_190DE8(pickup, time);
        break;
    case 3:
        func_190E20(pickup);
        break;
    }
}
