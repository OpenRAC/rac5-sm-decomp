/* RAC5 role
 * Symbol: func_198620
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_198B58 submits four markers above the object and
 *   func_079CF8 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x198620; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x198620 */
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

extern unsigned char D_001F7BAC;
extern void func_198B58(HealthPickup *);
extern void func_1987B8(HealthPickup *);
extern void func_198938(HealthPickup *);
extern void func_198A48(HealthPickup *);
extern void func_198A98(HealthPickup *);
extern void func_079CF8(HealthPickup *, int);

void func_198620(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001F7BAC) {
        func_198B58(pickup);
        D_001F7BAC = 0;
    }
    switch (pickup->state) {
    case 6: func_1987B8(pickup); break;
    case 1: func_198938(pickup); break;
    case 3: func_198A48(pickup); break;
    case 2: func_198A98(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_079CF8(pickup, 1);
        }
        break;
    }
}
