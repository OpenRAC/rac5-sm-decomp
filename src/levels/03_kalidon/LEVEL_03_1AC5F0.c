/* RAC5 role
 * Symbol: func_1AC5F0
 * Name: UpdatePolarizer
 * Kind: descriptive
 * Subsystem: Weapons / Polarizer
 * Confidence: high
 * Behavior: Frame update of the Polarizer. It rebuilds the muzzle position
 *   and the two side vectors of the beam. While idle it stops the sounds,
 *   releases a carried target, looks for the nearest target and starts the
 *   beam on the fire button. While active it grabs a target, asks the handler
 *   of its type for a carry record and moves it, or sends the hold event once
 *   the beam is charged. A second press of the fire button releases it. It
 *   also draws the two beam ends every fourth frame and emits particles from
 *   four emitters toward the target.
 * Evidence: The class table names this function Polarizer::update.
 *   func_1AD520 picks the target, func_1ADA08 moves the carried object,
 *   func_1AE188 finds the handler of the target type, func_1ACE38 spawns the
 *   beam particle and func_10CE60 emits one particle. The meaning of the third
 *   handler event is taken from the calls only.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1AC5F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1AC5F0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Mat3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix frame;
} Actor;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Voice Voice;

typedef struct {
    char pad000[0xD4];
    unsigned int buttons;
    char pad0D8[0xF8 - 0xD8];
    int player;
    char pad0FC[0x5B0 - 0xFC];
    Actor *body;
    char pad5B4[0x960 - 0x5B4];
    long flags;
} Owner;

typedef struct {
    char pad00[0x14];
    float speed;
} Carry;

typedef struct {
    char pad00[0x3C];
} Emitter;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Owner *owner;
    float delay;
    float charge;
    Actor *target;
    char pad10[0x38 - 0x10];
    Voice *beam_voice;
    Voice *hold_voice;
    int word_40;
    float speed;
    char pad48[0x5C - 0x48];
    Emitter emitters[4];
    unsigned char carrying;
    unsigned char pressed;
    char pad14E[2];
    Vec3 muzzle;
    Vec3 end;
    Vec3 side;
    Vec3 opposite;
    float spin;
    unsigned char moving;
    unsigned char active;
} Beam;

typedef struct {
    Matrix frame;
    char pad40[5];
    unsigned char state;
    unsigned char step;
    char pad47[0x58 - 0x47];
    Beam *beam;
    char pad5C[0x70 - 0x5C];
    float timer;
} Object;

typedef struct {
    int (*event)(Actor *target, Object *object, int event);
    Carry *(*carry)(Actor *target);
    void *list;
    Vec3 *offset;
} Handler;

typedef struct {
    char pad00[0x24];
    int control_mode;
} Settings;

extern Settings *D_0020C62C;
extern unsigned int D_0020C638;
typedef struct {
    Sound *sound;
} SoundSlot;

extern SoundSlot D_003B2180;
extern SoundSlot D_003B2184;

extern int rand(void);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern int func_069508(Owner *owner);
extern void func_1223D0(Mat3 *matrix, const Vec4 *axis, float angle);
extern void func_123BD8(Matrix *out, const Matrix *a, const Mat3 *b);
extern void func_122548(Vec3 *out, const Vec4 *vector, const Vec4 *axis, float angle);
extern void func_080918(Voice *voice);
extern Handler *func_1AE188(Actor *actor);
extern char *func_039650(Owner *owner);
extern void func_1AD520(Object *object, char *viewer);
extern int func_0244F8(int slot, int player);
extern void func_0807B0(Object *object, Sound *sound, Voice **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float near, float far);
extern void func_1ADA08(Object *object, Carry *carry);
extern void func_1ACE38(Object *object, Vec4 *position, Vec4 *forward, Vec4 *up, Vec4 *right, int kind);
extern unsigned int func_11F1C0(unsigned int a, unsigned int b, float share);
extern void func_10CE60(Emitter *emitter, unsigned int color);

static __inline__ void Scale(Vec4 *out, const Vec4 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ float Length(const Vec4 *a)
{
    float square = a->x * a->x + a->y * a->y + a->z * a->z;

    return sqrtf(square);
}

static __inline__ void Normalized(Vec4 *out, const Vec4 *a)
{
    Scale(out, a, 1.0f / Length(a));
}

static __inline__ void Negate(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void AddScaledTo(Vec3 *out, const Vec4 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void PlaySound(Object *object, Sound *sound, Voice **voice)
{
    if (sound != 0)
        func_0807B0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void StopSound(Voice **voice)
{
    if (*voice != 0) {
        func_080918(*voice);
        *voice = 0;
    }
}

/* Buttons that count as fire: control mode 2 adds a second one. */
#define IS_FIRE(buttons) (D_0020C62C->control_mode == 2 ? (buttons) & 0x2200 : (buttons) & 0x2000)

static __inline__ int IsCharged(const Object *object)
{
    return object->beam->charge >= 1.0f;
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    else if (angle >= 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    return angle;
}

void func_1AC5F0(Object *object)
{
    Beam *beam = object->beam;

    beam->delay -= 0.03333333507180214f;
    if (func_069508(beam->owner)) {
        Vec4 axis;
        Mat3 turn;

        Normalized(&axis, &object->frame.forward);
        func_1223D0(&turn, &axis, -1.0f);
        func_123BD8(&object->frame, &object->frame, &turn);
    }
    func_122548(&beam->side, &beam->owner->body->frame.right, &beam->owner->body->frame.forward, beam->spin);
    Negate(&beam->opposite, &beam->side);
    AddScaled(&beam->muzzle, &object->frame.position, &object->frame.right, 0.5f);
    if (object->state == 0) {
        Owner *owner;
        unsigned int buttons;

        StopSound(&beam->beam_voice);
        StopSound(&beam->hold_voice);
        if (beam->carrying) {
            if (beam->target != 0)
                func_1AE188(beam->target)->event(beam->target, object, 2);
            beam->pressed = 1;
            beam->delay = 1.0f;
            beam->active = 0;
            beam->carrying = 0;
            beam->target = 0;
        }
        owner = beam->owner;
        func_1AD520(object, func_039650(owner));
        func_0244F8(0x12, owner->player);
        if (!(owner->flags & 0x2000000000))
            return;
        buttons = owner->buttons;
        if (!IS_FIRE(buttons))
            return;
        if (beam->delay <= 0.0f) {
            object->step = 0;
            object->timer = 0.0f;
            beam->delay = 1.0f;
            beam->charge = 0.0f;
            beam->active = 1;
            object->state = 10;
            if (D_003B2180.sound != 0)
                PlaySound(object, D_003B2180.sound, &beam->beam_voice);
        }
    } else if (object->state == 10) {
        if (!beam->carrying) {
            func_1AD520(object, func_039650(beam->owner));
            if (beam->target != 0) {
                object->step = 0;
                if (D_003B2184.sound != 0 && beam->hold_voice == 0)
                    PlaySound(object, D_003B2184.sound, &beam->hold_voice);
            }
        }
        if (object->step == 0) {
            Actor *target = beam->target;

            if (target != 0) {
                Handler *handler = func_1AE188(target);
                Carry *carry = 0;

                if (handler->carry != 0)
                    carry = handler->carry(target);
                if (carry != 0) {
                    beam->carrying = 1;
                    beam->moving = 1;
                    beam->speed = carry->speed;
                    beam->pressed = 1;
                }
            }
            object->step = 1;
        }
        if (object->step == 1) {
            Actor *target;

            if (beam->carrying) {
                Handler *handler = func_1AE188(beam->target);

                if (beam->pressed) {
                    unsigned int buttons = beam->owner->buttons;

                    if (!IS_FIRE(buttons))
                        beam->pressed = 0;
                } else {
                    unsigned int buttons = beam->owner->buttons;

                    if (IS_FIRE(buttons)) {
                        beam->active = 0;
                        beam->pressed = 1;
                        beam->carrying = 0;
                        object->state = 0;
                        handler->event(beam->target, object, 2);
                        beam->target = 0;
                        beam->delay = 1.0f;
                        return;
                    }
                }
                func_1ADA08(object, handler->carry(beam->target));
            } else if (beam->pressed) {
                unsigned int buttons = beam->owner->buttons;

                if (!IS_FIRE(buttons)) {
                    beam->active = 0;
                    object->state = 0;
                    beam->delay = 1.0f;
                    beam->target = 0;
                    return;
                }
            }
            if (beam->target != 0) {
                Handler *handler = func_1AE188(beam->target);

                if (handler->event(beam->target, object, IsCharged(object))) {
                    beam->active = 0;
                    beam->carrying = 0;
                    object->state = 0;
                }
            }
            if (!(D_0020C638 & 3) && !func_069508(beam->owner)) {
                func_1ACE38(object, &object->frame.position, &object->frame.forward, &object->frame.up, &object->frame.right, 1);
                func_1ACE38(object, &object->frame.position, &object->frame.forward, &object->frame.up, &object->frame.right, 0);
            }
            target = beam->target;
            if (target != 0) {
                Vec3 *end = &beam->end;
                Vec4 *position = &target->frame.position;
                Handler *handler;
                unsigned int color;

                beam->charge += 0.01666666753590107f;
                handler = func_1AE188(target);
                if (handler->offset != 0) {
                    AddScaled(end, position, &object->frame.right, handler->offset->x);
                    AddScaledTo(end, &object->frame.up, handler->offset->y);
                    AddScaledTo(end, &object->frame.forward, handler->offset->z);
                } else {
                    Copy(end, position);
                }
                color = func_11F1C0(0xAAFFC000, 0xAAFF00FF, RandomRange(0.0f, 1.0f));
                func_10CE60(&beam->emitters[0], color);
                func_10CE60(&beam->emitters[1], color);
                func_10CE60(&beam->emitters[2], color);
                func_10CE60(&beam->emitters[3], color);
                if ((unsigned char)IsCharged(object)) {
                    beam->spin += 0.10000000149011612f;
                    WrapAngle(beam->spin);
                }
            } else {
                beam->charge = 0.0f;
            }
        }
    }
}
