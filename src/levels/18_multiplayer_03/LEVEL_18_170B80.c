/* RAC5 role
 * Symbol: func_170B80
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1710B0 submits four markers above the object and
 *   func_06F008 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x170B80; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x170B80 */
typedef struct {
    char pad00[0x1c];
    float countdown;
} HealthState;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xe];
    HealthState *data;
} HealthPickup;

extern unsigned char D_001BF6CC;
extern void func_1710B0(HealthPickup *);
extern void func_170D18(HealthPickup *);
extern void func_170E98(HealthPickup *);
extern void func_170FA8(HealthPickup *);
extern void func_170FF8(HealthPickup *);
extern void func_06F008(HealthPickup *, int);

void func_170B80(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001BF6CC) {
        func_1710B0(pickup);
        D_001BF6CC = 0;
    }
    switch (pickup->state) {
    case 6: func_170D18(pickup); break;
    case 1: func_170E98(pickup); break;
    case 3: func_170FA8(pickup); break;
    case 2: func_170FF8(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_06F008(pickup, 1);
        }
        break;
    }
}
