/* RAC5 role
 * Symbol: func_15A3B8
 * Name: UpdateAttachmentSequence
 * Kind: descriptive
 * Subsystem: Multiplayer / Attachments
 * Confidence: high
 * Behavior: Runs the seven-phase animation of the three attachments of a
 *   record. An attachment is blended into its place, turned to face outward,
 *   pushed in along its axis, then unwound with a steady rotation while a
 *   value of the attachment runs out, lifted, and tipped over with growing
 *   speed until it is released and an impulse is applied around it. In every
 *   phase the matrix of the attachment is rebuilt from the slot, two sounds
 *   are started and one is stopped, and both players are pushed out of a box
 *   around the attachment.
 * Evidence: The seven cases, the timers and all constants are read directly.
 *   func_0485C8 is accepted code that pushes an object out of an oriented box,
 *   func_101EE8 and func_101F78 build rotations about X and Y, func_155FF8
 *   returns the remaining value and func_156008 its full value of 9, and
 *   func_011F40 is accepted code that applies a radial force. What the
 *   attachments look like in the game is not known, so the name stays general.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15A3B8; one complete USA placement
 */

/* LEVEL_18.REL:0x15A3B8 */
struct VEC3 {
    float x, y, z;
};

struct VEC4 {
    float x, y, z, w;
};

struct Matrix {
    VEC4 row[4];
};

struct Attachment {
    Matrix transform;
};

struct GDE_Sound;
struct SND_Positional;

struct SoundRef {
    GDE_Sound *sound;
};

struct Player;

struct Slot {
    Matrix transform;
    unsigned int phase;
    Attachment *attachment;
    VEC3 start;
    VEC3 end;
    float progress;
    float angular_step;
    float angular_speed;
    float yaw;
    SND_Positional *sound;
};

struct SlotState {
    unsigned int field_00;
    Slot slot[3];
};

struct Owner {
    unsigned char pad_00[0x0C];
    Matrix *transform;
};

struct Object {
    unsigned char pad_00[0x54];
    Owner *owner;
    SlotState *state;
};

extern void SND_PlayPositionalSound(GDE_Sound *sound, const VEC3 *position, float delay, SND_Positional **handle, unsigned int flags);
extern void SND_StopPositionalSound(SND_Positional *sound, bool now);

extern "C" {
extern const VEC3 D_001CE2C8;
extern const VEC3 D_001D6300[3];
extern const VEC4 D_001D6328[3];
extern const VEC3 D_001D6358;
extern const VEC3 D_001D6368;
extern const VEC3 D_001D6378;
extern const VEC3 D_001D64B0;
extern SoundRef D_001BF240;
extern SoundRef D_001BF24C;
extern unsigned int D_001A2F64;

extern float sqrtf(float x);
extern void func_103040(VEC4 *out, const Matrix *matrix, const VEC4 *in);
extern float func_101B48(const VEC4 *a, const VEC3 *b, int normalized);
extern void func_101EE8(Matrix *matrix, float angle);
extern void func_101F78(Matrix *matrix, float angle);
extern void func_102640(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_102DB8(VEC3 *out, const Matrix *matrix, const VEC3 *in);
extern void func_1041A0(VEC4 *right, VEC4 *forward, const VEC3 *up, const VEC4 *direction);
extern void func_104400(VEC4 *right, VEC4 *forward, const VEC4 *up);
extern Player *func_111AA0(int index);
extern void func_0485C8(Player *player, const VEC4 *center, const VEC3 *half, const VEC4 *axis);
extern float func_155FF8(Attachment *attachment);
extern float func_156008(void);
extern float func_156018(void);
extern void func_156030(Attachment *attachment);
extern void func_156090(Attachment *attachment);
extern void func_011F40(const VEC4 *origin, float inner, float outer, float force, float low, float high);
}

template <class A, class B>
static inline void Copy(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

template <class A, class B, class C>
static inline void Blend(A *out, const B *a, const C *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

template <class A, class B, class C>
static inline void Cross(A *out, const B *a, const C *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    float bx = b->x;
    out->x = a->x - bx;
    float by = b->y;
    out->y = a->y - by;
    float bz = b->z;
    out->z = a->z - bz;
}

static inline void Normalize(VEC4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static inline void Offset(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static inline void CloseMatrix(Matrix *matrix)
{
    matrix->row[0].w = 0.0f;
    matrix->row[1].w = 0.0f;
    matrix->row[2].w = 0.0f;
    matrix->row[3].w = 1.0f;
}

static inline void BuildBasis(Matrix *matrix, const VEC3 *up, const VEC4 *forward)
{
    func_1041A0(&matrix->row[0], &matrix->row[2], up, forward);
    Copy(&matrix->row[1], up);
}

static inline const float &Min(const float &a, const float &b)
{
    return a < b ? a : b;
}

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

extern "C" void func_15A3B8(Object *object, float dt)
{
    SlotState *state = object->state;
    Owner *owner = object->owner;
    unsigned char i;

    for (i = 0; i < 3; i++) {
        Slot *slot = &state->slot[i];
        Attachment *attachment = slot->attachment;

        if (!attachment)
            continue;

        switch (slot->phase) {
        case 0:
            slot->progress += dt * 2.0f;
            if (slot->progress >= 1.0f) {
                VEC4 up;
                Matrix rotation;

                func_103040(&up, owner->transform, &D_001D6328[i]);
                up.y = up.w = 0.0f;
                Normalize(&up);
                slot->yaw = func_101B48(&slot->transform.row[2], &D_001CE2C8, 1);
                func_104400(&slot->transform.row[0], &slot->transform.row[2], &up);
                Copy(&slot->transform.row[1], &up);
                func_101F78(&rotation, slot->yaw);
                func_102640(&attachment->transform, &rotation, &slot->transform);
                slot->phase = 1;
                slot->progress = 0.0f;
                Copy(&slot->start, &slot->transform.row[3]);
                func_102DB8(&slot->end, owner->transform, &D_001D6300[i]);
            } else {
                Blend(&slot->transform.row[1], &slot->start, &slot->end, slot->progress);
                Normalize(&slot->transform.row[1]);
                Cross(&slot->transform.row[2], &D_001D64B0, &slot->transform.row[1]);
                Normalize(&slot->transform.row[2]);
                Cross(&slot->transform.row[0], &slot->transform.row[1], &slot->transform.row[2]);
                CopyMatrix(&attachment->transform, &slot->transform);
            }
            for (unsigned int player = 0; player < 2; player++) {
                Player *target = func_111AA0(player);
                Matrix contact;

                Copy(&contact.row[1], &D_001CE2C8);
                if (slot->phase == 1)
                    Copy(&contact.row[2], &slot->transform.row[1]);
                else
                    Copy(&contact.row[2], &slot->end);
                Cross(&contact.row[0], &contact.row[1], &contact.row[2]);
                Normalize(&contact.row[0]);
                Copy(&contact.row[3], &slot->transform.row[3]);
                CloseMatrix(&contact);
                func_0485C8(target, &slot->transform.row[3], &D_001D6368, contact.row);
            }
            break;

        case 1:
            slot->progress += dt;
            if (slot->progress >= 1.0f) {
                VEC4 direction;

                Copy(&slot->transform.row[3], &slot->end);
                slot->phase = 2;
                slot->progress = 0.0f;
                Copy(&slot->start, &slot->transform.row[3]);
                func_103040(&direction, owner->transform, &D_001D6328[i]);
                Subtract(&slot->end, &slot->transform.row[3], &direction);
                if (D_001BF240.sound)
                    SND_PlayPositionalSound(D_001BF240.sound, (const VEC3 *)&slot->transform.row[3], 0.0f, 0, D_001A2F64);
            } else {
                Blend(&slot->transform.row[3], &slot->start, &slot->end, slot->progress);
            }
            Copy(&attachment->transform.row[3], &slot->transform.row[3]);
            for (unsigned int player = 0; player < 2; player++) {
                Player *target = func_111AA0(player);

                if (slot->phase == 2) {
                    func_0485C8(target, &slot->transform.row[3], &D_001D6378, slot->transform.row);
                } else {
                    VEC4 center;

                    Copy(&center, &slot->end);
                    func_0485C8(target, &center, &D_001D6378, slot->transform.row);
                }
            }
            break;

        case 2:
            slot->progress += dt * 4.0f;
            if (slot->progress >= 1.0f) {
                Copy(&slot->transform.row[3], &slot->end);
                slot->phase = 3;
                slot->progress = 0.0f;
            } else {
                Blend(&slot->transform.row[3], &slot->start, &slot->end, slot->progress);
            }
            Copy(&attachment->transform.row[3], &slot->transform.row[3]);
            for (unsigned int player = 0; player < 2; player++)
                func_0485C8(func_111AA0(player), &slot->transform.row[3], &D_001D6378, slot->transform.row);
            break;

        case 3:
            slot->angular_speed = 0.0f;
            slot->phase = 4;
            slot->angular_step = 0.0f;
            if (D_001BF24C.sound)
                SND_PlayPositionalSound(D_001BF24C.sound, (const VEC3 *)&slot->transform.row[3], slot->angular_speed, &slot->sound, D_001A2F64);
            func_156090(attachment);
            for (unsigned int player = 0; player < 2; player++)
                func_0485C8(func_111AA0(player), &slot->transform.row[3], &D_001D6378, slot->transform.row);
            break;

        case 4: {
            float remaining = func_155FF8(attachment);
            float total = func_156008();
            float scale = -(remaining / total);
            VEC3 position;
            Matrix rotation;
            float yaw;

            Offset(&position, &D_001D6300[i], &D_001D6328[i], scale);
            func_102DB8(&position, owner->transform, &position);
            Copy(&slot->transform.row[3], &position);
            if (remaining == 0.0f) {
                slot->phase = 5;
                slot->progress = 0.25f;
                if (slot->sound) {
                    SND_StopPositionalSound(slot->sound, true);
                    slot->sound = 0;
                }
            }
            yaw = slot->yaw + 0.03490659f;
            if (yaw > 3.1415927f)
                yaw -= 6.2831855f;
            else if (yaw < -3.1415927f)
                yaw += 6.2831855f;
            slot->yaw = yaw;
            func_101F78(&rotation, slot->yaw);
            func_102640(&attachment->transform, &rotation, &slot->transform);
            for (unsigned int player = 0; player < 2; player++)
                func_0485C8(func_111AA0(player), &slot->transform.row[3], &D_001D6358, slot->transform.row);
            break;
        }

        case 5: {
            float previous = slot->progress;

            slot->progress += dt * -2.0f;
            if (slot->progress <= 0.0f) {
                slot->phase = 6;
                slot->progress = 0.0f;
                slot->angular_speed = 0.0f;
                slot->angular_step = 0.0f;
            }
            slot->transform.row[3].y += slot->progress - previous;
            {
                float fraction = (0.25f - slot->progress) * 4.0f;
                VEC3 reach = { D_001D6358.x, Lerp(1.0f, 3.0f, fraction), D_001D6358.z };
                Matrix rotation;

                for (unsigned int player = 0; player < 2; player++)
                    func_0485C8(func_111AA0(player), &slot->transform.row[3], &reach, slot->transform.row);
                func_101F78(&rotation, slot->yaw);
                func_102640(&attachment->transform, &rotation, &slot->transform);
            }
            break;
        }

        case 6: {
            float previous;
            float radius;
            Matrix tilt;

            {
                float &speed = slot->angular_speed;
                float &step = slot->angular_step;

                speed += dt * dt * 6.2831855f;
                step += speed * dt;
                step = Min(step, 2.1991148f);
            }
            previous = slot->progress;
            slot->progress -= slot->angular_step;
            if (slot->progress < -1.5707964f) {
                slot->progress = -1.5707964f;
                func_156030(attachment);
            }
            func_101EE8(&tilt, slot->progress - previous);
            radius = func_156018();
            AddScaled(&slot->transform.row[3], &slot->transform.row[2], -radius);
            func_102640(&slot->transform, &tilt, &slot->transform);
            AddScaled(&slot->transform.row[3], &slot->transform.row[2], radius);
            {
                VEC3 reach = { D_001D6358.x, 3.0f, D_001D6358.z };
                Matrix contact;
                Matrix rotation;

                BuildBasis(&contact, &D_001CE2C8, &slot->transform.row[2]);
                Copy(&contact.row[3], &slot->transform.row[3]);
                CloseMatrix(&contact);
                for (unsigned int player = 0; player < 2; player++)
                    func_0485C8(func_111AA0(player), &slot->transform.row[3], &reach, contact.row);
                func_101F78(&rotation, slot->yaw);
                func_102640(&attachment->transform, &rotation, &slot->transform);
            }
            if (slot->progress == -1.5707964f) {
                func_011F40(&slot->transform.row[3], 64.0f, 361.0f, 0.0f, 16.0f, 16.0f);
                slot->attachment = 0;
            }
            break;
        }
        }
    }
}
