/* RAC5 role
 * Symbol: func_1B2668
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1B2BA0 submits four markers above the object and
 *   func_082F58 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B2668; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1B2668 */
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

extern unsigned char D_0021DA4C;
extern void func_1B2BA0(HealthPickup *);
extern void func_1B2800(HealthPickup *);
extern void func_1B2980(HealthPickup *);
extern void func_1B2A90(HealthPickup *);
extern void func_1B2AE0(HealthPickup *);
extern void func_082F58(HealthPickup *, int);

void func_1B2668(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_0021DA4C) {
        func_1B2BA0(pickup);
        D_0021DA4C = 0;
    }
    switch (pickup->state) {
    case 6: func_1B2800(pickup); break;
    case 1: func_1B2980(pickup); break;
    case 3: func_1B2A90(pickup); break;
    case 2: func_1B2AE0(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_082F58(pickup, 1);
        }
        break;
    }
}
