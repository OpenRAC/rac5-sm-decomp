/* RAC5 role
 * Symbol: func_1B0B10
 * Name: UpdateHeldGadget
 * Kind: inferred
 * Subsystem: Gadgets / Held object
 * Confidence: medium
 * Behavior: Per-frame update of a held gadget. In the active phase it
 *   compares the used amount of gadget 12 with its capacity; when some is
 *   left, the player is not blocked, no action is running and the action delay
 *   is zero, it starts the action with func_1B0DD0 at a point in front of the
 *   gadget, against its up axis. It also refreshes an effect record at that
 *   point. When a shot is pending and its delay is zero, it takes the
 *   direction to the target, or the forward axis of the player when there is
 *   no target, plays sound event 31 and releases the shot with func_1B2128.
 * Evidence: The accepted initializer at LEVEL_01:0x1B3608 stores the
 *   function in the update slot of the object's handlers. func_0235C0 and
 *   func_023608 return the record and the settings of a gadget slot,
 *   func_121920 transforms a point by a matrix and func_07DE50 gives the
 *   position of an object. That number 31 is a sound event is assumed from the
 *   arguments. Which gadget has slot 12 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1B0B10; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1B0B10 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_000[0xF8];
    int index;
    char pad_0FC[0x8EC];
    unsigned char blocked;
} Player;

typedef struct {
    char pad_00[0x40];
    unsigned int used;
} Record;

typedef struct {
    char pad_00[0x38];
    unsigned int capacity;
} Stats;

typedef struct {
    Player *player;
    char pad_04[4];
    char *action;
    char *target;
    char pad_10[4];
    float shot_delay;
    float action_delay;
    char pad_1C[0x2C];
    char effect[0x2EC];
    unsigned char shot_pending;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[5];
    unsigned char phase;
    char pad_46[0x12];
    State *state;
} Gadget;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Aim;

extern Vec3 D_001F7E98;
extern Vec3 D_00214E60;

extern float sqrtf(float x);
extern Record *func_0235C0(int gadget, int player);
extern Stats *func_023608(int gadget, int player);
extern Aim *func_0390A0(Player *player);
extern void func_07DE50(char *object, Vec3 *position, int a2, int a3);
extern void func_0EBA70(unsigned int index, Vec3 *position);
extern void func_121920(Vec3 *out, const Gadget *matrix, const Vec3 *point);
extern void func_1B0DD0(Gadget *gadget, Vec3 *position, Vec3 *direction);
extern int func_1B2068(char *action);
extern unsigned int func_1B2080(char *action);
extern void func_1B2128(char *action, Vec3 *position, Vec3 *direction);
extern void func_1C6F28(char *effect, Vec3 *position, int mode);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *other)
{
    out->x -= other->x;
    out->y -= other->y;
    out->z -= other->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void func_1B0B10(Gadget *gadget)
{
    State *state = gadget->state;
    Player *player = state->player;
    Vec3 position;
    Vec3 direction;
    Vec3 aim;

    if (gadget->phase == 1) {
        Record *record = func_0235C0(12, player->index);
        Stats *stats = func_023608(12, state->player->index);

        if (record->used < stats->capacity) {
            func_121920(&position, gadget, &D_001F7E98);
            Negate(&direction, &gadget->up);
            if (!player->blocked) {
                unsigned int used = func_1B2080(state->action);

                used += func_0235C0(12, state->player->index)->used;
                if (!func_1B2068(state->action) && used < func_023608(12, state->player->index)->capacity
                    && state->action_delay == 0.0f)
                    func_1B0DD0(gadget, &position, &direction);
            }
        }
        func_121920(&position, gadget, &D_001F7E98);
        func_1C6F28(state->effect, &position, 0);
    }

    if (state->shot_pending && state->shot_delay == 0.0f) {
        func_121920(&position, gadget, &D_00214E60);
        if (state->target != 0) {
            func_07DE50(state->target, &aim, 0, 0);
            Subtract(&aim, &position);
            Normalize(&aim);
        } else {
            Copy(&aim, (Vec3 *)&func_0390A0(state->player)->forward);
        }
        func_0EBA70(31, &position);
        func_1B2128(state->action, &position, &aim);
        state->shot_pending = 0;
    }
}
