/* RAC5 role
 * Symbol: func_1AFA48
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1AFFB8 submits four markers above the object and
 *   func_07C468 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1AFA48; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1AFA48 */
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

extern unsigned char D_002219C4;
extern void func_1AFFB8(HealthPickup *);
extern void func_1AFC18(HealthPickup *);
extern void func_1AFD98(HealthPickup *);
extern void func_1AFEA8(HealthPickup *);
extern void func_1AFEF8(HealthPickup *);
extern void func_07C468(HealthPickup *, int);

void func_1AFA48(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_002219C4) {
        func_1AFFB8(pickup);
        D_002219C4 = 0;
    }
    switch (pickup->state) {
    case 6: func_1AFC18(pickup); break;
    case 1: func_1AFD98(pickup); break;
    case 3: func_1AFEA8(pickup); break;
    case 2: func_1AFEF8(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_07C468(pickup, 1);
        }
        break;
    }
}
