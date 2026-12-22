/* RAC5 role
 * Symbol: func_190FB8
 * Name: UpdateAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Per-frame update of an ammo pickup by its state. State 0 counts
 *   a new throw and throws the pickup, state 1 lets it fly, state 3 moves it
 *   to the player and state 4 counts its remaining time down with the frame
 *   time in the second argument.
 * Evidence: The class table names this code PowerupAmmo::update in LEVEL_01.
 *   func_191818 throws the pickup, func_191058 integrates its fall,
 *   func_1911C8 steers it to a target and func_191190 removes it when its time
 *   is over. The role of state 2 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x190FB8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x190FB8 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_001F7A0C;
extern int func_191818(AmmoPickup *, int);
extern void func_191170(AmmoPickup *);
extern void func_191058(AmmoPickup *);
extern void func_191190(AmmoPickup *, float);
extern void func_1911C8(AmmoPickup *);

void func_190FB8(AmmoPickup *pickup, float time)
{
    switch (pickup->state) {
    case 0:
        ++D_001F7A0C;
        func_191818(pickup, 1);
        break;
    case 2:
        func_191170(pickup);
        break;
    case 1:
        func_191058(pickup);
        break;
    case 4:
        func_191190(pickup, time);
        break;
    case 3:
        func_1911C8(pickup);
        break;
    }
}
