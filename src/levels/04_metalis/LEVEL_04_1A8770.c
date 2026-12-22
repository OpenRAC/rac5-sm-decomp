/* RAC5 role
 * Symbol: func_1A8770
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1A8C68 submits four markers above the object and
 *   func_07FAE8 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A8770; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A8770 */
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

extern unsigned char D_0022211C;
extern void func_1A8C68(HealthPickup *);
extern void func_1A88C8(HealthPickup *);
extern void func_1A8A48(HealthPickup *);
extern void func_1A8B58(HealthPickup *);
extern void func_1A8BA8(HealthPickup *);
extern void func_07FAE8(HealthPickup *, int);

void func_1A8770(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_0022211C) {
        func_1A8C68(pickup);
        D_0022211C = 0;
    }
    switch (pickup->state) {
    case 6: func_1A88C8(pickup); break;
    case 1: func_1A8A48(pickup); break;
    case 3: func_1A8B58(pickup); break;
    case 2: func_1A8BA8(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_07FAE8(pickup, 1);
        }
        break;
    }
}
