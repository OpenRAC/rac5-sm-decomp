/* LEVEL_17:0x15B820 -- counts down an object's timer, clamped at zero; when it expires and the object has an owner, credits the hitting object's owner if that hitter is of kind 11 or 13, then returns the object to its idle state. Returns 2. */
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

extern void func_1169D8(Player *a, Player *b, int key);
extern void func_15C838(Obj *self, Player *other);

static __inline__ float *MaxRef(float *a, float *b) { return (*a < *b) ? b : a; }

static __inline__ void ClampToZero(float *v)
{
    float zero = 0.0f;
    *v = *MaxRef(&zero, v);
}

int func_15B820(Obj *self, int a1, int a2, int a3, int t0, Obj *hitter, float dt)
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
                    func_1169D8(hitter->body->owner, body->owner, kind->key);
            }
        }
        func_15C838(self, body->owner);
    }
    return 2;
}
