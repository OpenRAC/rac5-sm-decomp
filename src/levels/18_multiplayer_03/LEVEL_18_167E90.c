/* RAC5 role
 * Symbol: func_167E90
 * Name: HandlePlayerTurretHit
 * Kind: inferred
 * Subsystem: Moby / PlayerTurret
 * Confidence: medium
 * Behavior: Subtracts the supplied amount from the value at +0x38 of the
 *   object's state and keeps it at zero or above. When it reaches zero,
 *   credits the owner of the hitting object if the turret has an owner and the
 *   hitter is of class number 11 or 13, then puts the object into its idle
 *   state. Always returns 2.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   places the PlayerTurret update and level_setup callbacks on either side of
 *   this body. func_116050 updates the scores between two players and
 *   func_168EA8 resets the object. The retained activate callback sets the
 *   value to 200. Whether the value is hit points or time, and the code that
 *   registers this body, still need confirmation.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x167E90; one complete USA placement
 */

/* LEVEL_18.REL:0x167E90 */
typedef struct Player Player;

typedef struct Kind {
    char pad00[0x24];
    int key;
    char pad28[0x3F - 0x28];
    unsigned char id;
} Kind;

typedef struct Body {
    Player *owner;
    char pad04[0x38 - 0x04];
    float timer;
} Body;

typedef struct Obj {
    char pad00[0x40];
    Kind *kind;
    char pad44[0x58 - 0x44];
    Body *body;
} Obj;

extern void func_116050(Player *a, Player *b, int key);
extern void func_168EA8(Obj *self, Player *other);

static __inline__ float *MaxRef(float *a, float *b) { return (*a < *b) ? b : a; }

static __inline__ void ClampToZero(float *v)
{
    float zero = 0.0f;
    *v = *MaxRef(&zero, v);
}

int func_167E90(Obj *self, int a1, int a2, int a3, int t0, Obj *hitter, float dt)
{
    Body *body = self->body;
    float *timer = &body->timer;
    int scored;

    *timer -= dt;
    ClampToZero(timer);
    if (body->timer <= 0.0f) {
        if (body->owner != 0) {
            scored = 0;
            if (hitter != 0) {
                Kind *kind;
                if (hitter->kind->id == 11 || hitter->kind->id == 13)
                    scored = 1;
                kind = hitter->kind;
                if (scored)
                    func_116050(hitter->body->owner, body->owner, kind->key);
            }
        }
        func_168EA8(self, body->owner);
    }
    return 2;
}
