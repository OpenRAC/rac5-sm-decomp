/* RAC5 role
 * Symbol: func_19B3E0
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_19BC40 throws the pickup, func_19B480 integrates its fall,
 *   func_19B5F0 steers it to a target and func_19B5B8 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x19B3E0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x19B3E0 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_0020895C;
extern void func_19BC40(AmmoPickup *, int);
extern void func_19B598(AmmoPickup *);
extern void func_19B480(AmmoPickup *);
extern void func_19B5B8(AmmoPickup *, float);
extern void func_19B5F0(AmmoPickup *);

void func_19B3E0(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_0020895C;
        func_19BC40(pickup, 1);
        break;
    case 2:
        func_19B598(pickup);
        break;
    case 1:
        func_19B480(pickup);
        break;
    case 4:
        func_19B5B8(pickup, time);
        break;
    case 3:
        func_19B5F0(pickup);
        break;
    }
}
