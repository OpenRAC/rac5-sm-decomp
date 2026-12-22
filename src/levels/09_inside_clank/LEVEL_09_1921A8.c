/* RAC5 role
 * Symbol: func_1921A8
 * Name: UpdateHealthPickup
 * Kind: descriptive
 * Subsystem: Pickups / Health
 * Confidence: high
 * Behavior: Per-frame update of a health pickup. Draws its markers once
 *   after the global request flag was set, then runs the function of its
 *   state. In state 5 it lowers a countdown and removes the pickup when it
 *   reaches zero.
 * Evidence: The class table names this code PowerupHealth::update in
 *   LEVEL_01. func_1926E0 submits four markers above the object and
 *   func_079108 removes an object. The names of the other states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1921A8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1921A8 */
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

extern unsigned char D_001F2864;
extern void func_1926E0(HealthPickup *);
extern void func_192340(HealthPickup *);
extern void func_1924C0(HealthPickup *);
extern void func_1925D0(HealthPickup *);
extern void func_192620(HealthPickup *);
extern void func_079108(HealthPickup *, int);

void func_1921A8(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_001F2864) {
        func_1926E0(pickup);
        D_001F2864 = 0;
    }
    switch (pickup->state) {
    case 6: func_192340(pickup); break;
    case 1: func_1924C0(pickup); break;
    case 3: func_1925D0(pickup); break;
    case 2: func_192620(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_079108(pickup, 1);
        }
        break;
    }
}
