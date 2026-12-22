/* RAC5 role
 * Symbol: func_1AEAE8
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1AF058 submits four markers above the object and
 *   func_07E7F0 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1AEAE8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1AEAE8 */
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

extern unsigned char D_0021D624;
extern void func_1AF058(HealthPickup *);
extern void func_1AECB8(HealthPickup *);
extern void func_1AEE38(HealthPickup *);
extern void func_1AEF48(HealthPickup *);
extern void func_1AEF98(HealthPickup *);
extern void func_07E7F0(HealthPickup *, int);

void func_1AEAE8(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_0021D624) {
        func_1AF058(pickup);
        D_0021D624 = 0;
    }
    switch (pickup->state) {
    case 6: func_1AECB8(pickup); break;
    case 1: func_1AEE38(pickup); break;
    case 3: func_1AEF48(pickup); break;
    case 2: func_1AEF98(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_07E7F0(pickup, 1);
        }
        break;
    }
}
