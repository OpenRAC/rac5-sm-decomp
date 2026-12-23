/* RAC5 role
 * Symbol: func_166220
 * Name: UpdateDropshipB
 * Kind: descriptive
 * Subsystem: Vehicles / DropshipB
 * Confidence: high
 * Behavior: Runs one frame of the second dropship by its state. State 0
 *   waits until the player is inside the trigger volume, then takes the first
 *   waypoint as guide point, starts the flight sound and shows the ship, or
 *   removes it when it carries nobody. State 1 flies along the path and
 *   removes the ship at its end. State 2 waits for an animation and turns the
 *   ship to the side. State 3 places one passenger under the ship every two
 *   seconds, faces it forward, shows it and calls its drop callback with a
 *   landing point. State 4 waits for the closing animation and flies on.
 *   Returns nothing.
 * Evidence: The class table names this body DropshipB::update. func_167248
 *   moves the ship along its path, func_1669B8 steers it, func_084708 tests
 *   the trigger volume, func_126100 transforms the drop point D_00220248 by
 *   the ship matrix, and LEVEL_01:0x165E78 is the accepted activate method
 *   that sets the same path and landing pointers.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x166220; one complete USA placement
 */

/* LEVEL_01.REL:0x166220 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Vec3 position;
    void *event;
} Waypoint;

typedef struct {
    char pad00[4];
    Waypoint *waypoints;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float falloff;
    float range;
} Sound;

struct Positional;
struct Volume;
struct Dropship;

typedef void (*DropCallback)(Dropship *passenger, Waypoint *place);

typedef struct {
    Dropship *passengers[8];
    DropCallback callbacks[8];
    Vec3 heading;
    char pad4C[0x24];
    Vec3 guide;
    char pad7C[0x24];
    float speed;
    char padA4[4];
    float bank;
    char padAC[4];
    Path *path;
    Path *landing;
    Volume *trigger;
    unsigned char waypoint;
    char padBD;
    unsigned char count;
    unsigned char dropped;
    Positional *flightSound;
    Positional *leaveSound;
} Movement;

struct Dropship {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    Movement *movement;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

extern void SND_StopPositionalSound(Positional *sound, bool now) __asm__("SND_StopPositionalSound__FP14SND_Positionalb");

extern "C" {
extern Sound *D_0020764C;
extern Sound *D_00207650;
extern const Vec4 D_00217E88;
extern const Vec4 D_00220248;

extern void *memset(void *out, int value, unsigned int size);
extern float sqrtf(float x);
extern void func_01A2A0(Vec4 *out);
extern void func_07C670(Dropship *ship, int notify);
extern int func_07CAB8(Dropship *ship, int mode);
extern void func_07CB58(Dropship *ship, float time, unsigned int index);
extern void func_07CD28(Dropship *ship, unsigned int index, float blend, int loop, int restart, float start);
extern void func_0809D0(Dropship *ship, Sound *sound, Positional **handle, int loop, int a4, int a5, unsigned char priority, int a7, float volume, float pitch, float falloff, float range);
extern int func_084708(const Volume *volume, const Vec4 *point);
extern void func_126100(Vec4 *out, const Matrix *matrix, const Vec4 *in);
extern void func_1669B8(Dropship *ship, float bank);
extern int func_167248(Dropship *ship, Path *path, float speed, float bank, int loop);
extern void func_167A08(Dropship *ship);
void func_166220(Dropship *ship, float step);
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

template <class Out, class A, class B> inline void Cross(Out *out, const A *a, const B *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.384185791015625e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

inline float SetFlatLength(Vec4 *v, float want)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = want / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

inline void PlaySound(Dropship *ship, Sound *sound, Positional **handle)
{
    if (sound)
        func_0809D0(ship, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->falloff, sound->range);
}

void func_166220(Dropship *ship, float step)
{
    Movement *movement = ship->movement;

    switch (ship->state) {
    case 0: {
        Vec4 player;

        func_01A2A0(&player);
        if (movement->trigger && func_084708(movement->trigger, &player)) {
            if (movement->count == 0) {
                func_07C670(ship, 1);
                return;
            }
            movement->waypoint = 0;
            movement->guide.x = movement->path->waypoints[0].position.x;
            movement->guide.y = movement->path->waypoints[0].position.y;
            movement->guide.z = movement->path->waypoints[0].position.z;
            ship->state = 1;
            PlaySound(ship, D_0020764C, &movement->flightSound);
            ship->flags &= ~0x20;
        }
        return;
    }
    case 1:
        if (func_167248(ship, movement->path, movement->speed, step, 0) == 0) {
            SND_StopPositionalSound(movement->flightSound, true);
            func_07C670(ship, 1);
        }
        break;
    case 2: {
        Vec4 up;

        if (func_07CAB8(ship, 0)) {
            ship->state = 3;
            ship->timer = 2.0f;
        }
        memset(&up, 0, sizeof(up));
        up.y = 1.0f;
        Cross(&movement->heading, &ship->matrix.right, &up);
        Normalize(&movement->heading);
        func_1669B8(ship, step);
        break;
    }
    case 3:
        ship->timer += step;
        if (ship->timer >= 2.0f) {
            if (movement->dropped == movement->count) {
                movement->bank = 0.0f;
                ship->state = 4;
                func_07CB58(ship, 0.0f, 2);
            } else {
                Vec4 place;
                Dropship *passenger;

                ship->timer -= 2.0f;
                passenger = movement->passengers[movement->dropped];
                func_126100(&place, &ship->matrix, &D_00220248);
                Copy(&passenger->matrix.position, &place);
                Copy(&passenger->matrix.forward, &ship->matrix.forward);
                passenger->matrix.forward.y = 0.0f;
                SetFlatLength(&passenger->matrix.forward, 1.0f);
                Cross(&passenger->matrix.right, &D_00217E88, &passenger->matrix.forward);
                passenger->matrix.right.w = 0.0f;
                Normalize((Vec3 *)&passenger->matrix.right);
                Cross(&passenger->matrix.up, &passenger->matrix.forward, &passenger->matrix.right);
                passenger->matrix.up.w = 0.0f;
                passenger->flags &= ~0x20;
                passenger->flags &= ~0x10;
                passenger->flags &= ~0x400;
                if (movement->callbacks[movement->dropped])
                    movement->callbacks[movement->dropped](passenger, &movement->landing->waypoints[movement->dropped % movement->landing->count]);
                movement->dropped++;
            }
        }
        break;
    case 4:
        if (func_07CAB8(ship, 0)) {
            movement->waypoint++;
            ship->state = 1;
            func_07CD28(ship, 0, 0.125f, 0, 1, 0.0f);
            SND_StopPositionalSound(movement->flightSound, true);
            PlaySound(ship, D_00207650, &movement->leaveSound);
        }
        break;
    }
    func_167A08(ship);
}
