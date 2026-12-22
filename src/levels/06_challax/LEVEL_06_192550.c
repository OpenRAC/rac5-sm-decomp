/* RAC5 role
 * Symbol: func_192550
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_192A88 submits four markers above the object and
 *   func_076268 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x192550; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x192550 */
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

extern unsigned char D_001F7ABC;
extern void func_192A88(HealthPickup *);
extern void func_1926E8(HealthPickup *);
extern void func_192868(HealthPickup *);
extern void func_192978(HealthPickup *);
extern void func_1929C8(HealthPickup *);
extern void func_076268(HealthPickup *, int);

void func_192550(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001F7ABC) {
        func_192A88(pickup);
        D_001F7ABC = 0;
    }
    switch (pickup->state) {
    case 6: func_1926E8(pickup); break;
    case 1: func_192868(pickup); break;
    case 3: func_192978(pickup); break;
    case 2: func_1929C8(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_076268(pickup, 1);
        }
        break;
    }
}
