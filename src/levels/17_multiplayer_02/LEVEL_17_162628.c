/* RAC5 role
 * Symbol: func_162628
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_162B58 submits four markers above the object and
 *   func_06FF78 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x162628; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x162628 */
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

extern unsigned char D_001B167C;
extern void func_162B58(HealthPickup *);
extern void func_1627C0(HealthPickup *);
extern void func_162940(HealthPickup *);
extern void func_162A50(HealthPickup *);
extern void func_162AA0(HealthPickup *);
extern void func_06FF78(HealthPickup *, int);

void func_162628(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001B167C) {
        func_162B58(pickup);
        D_001B167C = 0;
    }
    switch (pickup->state) {
    case 6: func_1627C0(pickup); break;
    case 1: func_162940(pickup); break;
    case 3: func_162A50(pickup); break;
    case 2: func_162AA0(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_06FF78(pickup, 1);
        }
        break;
    }
}
