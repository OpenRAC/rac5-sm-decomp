/* RAC5 role
 * Symbol: func_15B770
 * Name: PlayerTurret_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Player turret
 * Confidence: high
 * Behavior: Per-frame update of a player turret. Wraps its phase to one
 *   sixtieth of a second, adds the frame time to the age, the phase and the
 *   state time, and publishes the phase with func_013040. When flag 0x200000
 *   is set it shuts the turret down; otherwise it runs the turret step
 *   func_15B9D0 and func_013050.
 * Evidence: The class table names this callback PlayerTurret::update.
 *   func_06FF78 calls the release callback of the class and marks the object
 *   as ended. Which functions read the published phase was not checked.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15B770; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15B770 */
struct Rec {
    char pad00[8];
    float f08;
    char pad0C[0x38];
    float f44;
};

struct Obj {
    char pad00[0x58];
    struct Rec *rec;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
};

extern float fmodf(float x, float y);
extern void func_013040(float x);
extern void func_013050(void);
extern void func_06FF78(struct Obj *o, int mode);
extern void func_15B9D0(struct Obj *o, float dt);

void func_15B770(struct Obj *o, float dt)
{
    struct Rec *rec;

    rec = o->rec;
    rec->f44 = fmodf(rec->f44, 0.016667f);
    o->f70 = o->f70 + dt;
    rec->f44 = rec->f44 + dt;
    rec->f08 = rec->f08 + dt;
    func_013040(rec->f44);
    if (o->flags & 0x200000) {
        func_06FF78(o, 1);
    } else {
        func_15B9D0(o, dt);
        func_013050();
    }
}
