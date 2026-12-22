/* RAC5 role
 * Symbol: func_1A45F0
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1A4B60 submits four markers above the object and
 *   func_07CCA0 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A45F0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1A45F0 */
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

extern unsigned char D_00211924;
extern void func_1A4B60(HealthPickup *);
extern void func_1A47C0(HealthPickup *);
extern void func_1A4940(HealthPickup *);
extern void func_1A4A50(HealthPickup *);
extern void func_1A4AA0(HealthPickup *);
extern void func_07CCA0(HealthPickup *, int);

void func_1A45F0(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_00211924) {
        func_1A4B60(pickup);
        D_00211924 = 0;
    }
    switch (pickup->state) {
    case 6: func_1A47C0(pickup); break;
    case 1: func_1A4940(pickup); break;
    case 3: func_1A4A50(pickup); break;
    case 2: func_1A4AA0(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_07CCA0(pickup, 1);
        }
        break;
    }
}
