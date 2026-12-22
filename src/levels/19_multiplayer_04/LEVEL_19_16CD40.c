/* RAC5 role
 * Symbol: func_16CD40
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_16D270 submits four markers above the object and
 *   func_06F9A8 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x16CD40; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x16CD40 */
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

extern unsigned char D_001BF374;
extern void func_16D270(HealthPickup *);
extern void func_16CED8(HealthPickup *);
extern void func_16D058(HealthPickup *);
extern void func_16D168(HealthPickup *);
extern void func_16D1B8(HealthPickup *);
extern void func_06F9A8(HealthPickup *, int);

void func_16CD40(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001BF374) {
        func_16D270(pickup);
        D_001BF374 = 0;
    }
    switch (pickup->state) {
    case 6: func_16CED8(pickup); break;
    case 1: func_16D058(pickup); break;
    case 3: func_16D168(pickup); break;
    case 2: func_16D1B8(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_06F9A8(pickup, 1);
        }
        break;
    }
}
