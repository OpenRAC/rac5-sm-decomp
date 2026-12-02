/* USA LEVEL_18.REL update for the three attachment slots. */
/* The pinned GCC link first differs at +0x00. Revisit floating-point save
 * order and hazard padding after checking the switch-arm lifetimes.
 */
typedef struct Attachment Attachment;
typedef struct Player Player;
typedef struct Sound Sound;
typedef struct PositionalSound PositionalSound;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

struct Attachment {
    Matrix transform;
};

typedef struct {
    Matrix transform;
    unsigned int phase;
    Attachment *attachment;
    Vec3 start, end;
    float progress, angular_step, angular_speed, yaw;
    PositionalSound *sound;
} Slot;

typedef struct {
    unsigned int reserved00;
    Slot slot[3];
} SlotState;

typedef struct {
    unsigned char reserved00[0x0c];
    Matrix *transform;
} Owner;

typedef struct {
    unsigned char reserved00[0x54];
    Owner *owner;
    SlotState *state;
} Object;

extern const Vec3 D_001CE2C8, D_001D6300[3], D_001D6358, D_001D6368, D_001D6378, D_001D64B0;
extern const Vec4 D_001D6328[3];
extern Sound *D_001BF240, *D_001BF24C;
extern unsigned int D_001A2F64;

extern void func_103040(Vec4 *, const Matrix *, const Vec4 *);
extern float func_101B48(const Vec3 *, const Vec3 *, int);
extern void func_101EE8(Matrix *, float);
extern void func_101F78(Matrix *, float);
extern void func_102640(Matrix *, const Matrix *, const Matrix *);
extern void func_102DB8(Vec3 *, const Matrix *, const Vec3 *);
extern void func_1041A0(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *);
extern void func_104400(Vec3 *, Vec3 *, const Vec3 *);
extern Player *func_111AA0(unsigned int);
extern void func_0485C8(Player *, const Vec3 *, const Vec3 *, const Vec4 *);
extern float func_155FF8(char *);
extern float func_156008(void);
extern float func_156018(void);
extern void func_156090(Attachment *);
extern void func_156030(char *);
extern void func_011F40(const Vec3 *, float, float, float, float, float);

extern void SND_PlayPositionalSound(Sound *, const Vec3 *, float, PositionalSound **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void SND_StopPositionalSound(PositionalSound *, int)
    __asm__("SND_StopPositionalSound__FP14SND_Positionalb");
extern void *clear_vector(void *, int, unsigned int) __asm__("memset");
extern float sqrtf(float);

static inline void copy_xyz(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void interpolate(Vec3 *out, const Vec3 *start, const Vec3 *end, float fraction)
{
    float remaining = 1.0f - fraction;

    out->x = start->x * remaining + end->x * fraction;
    out->y = start->y * remaining + end->y * fraction;
    out->z = start->z * remaining + end->z * fraction;
}

static inline void cross(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->y * right->z - left->z * right->y;
    out->y = left->z * right->x - left->x * right->z;
    out->z = left->x * right->y - left->y * right->x;
}

static inline void normalize(Vec3 *vec)
{
    float length_squared = (vec->x * vec->x + vec->y * vec->y) + vec->z * vec->z;

    if (!(length_squared < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(length_squared);
        vec->x *= scale;
        vec->y *= scale;
        vec->z *= scale;
    }
}

static inline void translate(Vec3 *position, const Vec3 *direction, float scale)
{
    position->x += direction->x * scale;
    position->y += direction->y * scale;
    position->z += direction->z * scale;
}

void func_15A3B8(Object *object, float dt)
{
    Owner *owner = object->owner;
    SlotState *state = object->state;
    unsigned char i;

    for (i = 0; i < 3; ++i) {
        Slot *slot = &state->slot[i];
        Attachment *attachment = slot->attachment;
        Vec3 *position = &slot->transform.row[3].xyz;
        Vec4 displacement;
        Matrix rotation, contact;
        unsigned int player_index;
        float progress;

        if (!attachment)
            continue;

        switch (slot->phase) {
        case 0:
            progress = slot->progress + (dt + dt);
            slot->progress = progress;
            if (1.0f <= progress) {
                func_103040(&displacement, owner->transform, &D_001D6328[i]);
                displacement.xyz.y = 0.0f;
                displacement.w = 0.0f;
                normalize(&displacement.xyz);
                slot->yaw = func_101B48(&slot->transform.row[2].xyz, &D_001CE2C8, 1);
                func_104400(&slot->transform.row[0].xyz, &slot->transform.row[2].xyz,
                            &displacement.xyz);
                copy_xyz(&slot->transform.row[1].xyz, &displacement.xyz);
                func_101F78(&rotation, slot->yaw);
                func_102640(&attachment->transform, &rotation, &slot->transform);
                slot->phase = 1;
                slot->progress = 0.0f;
                copy_xyz(&slot->start, position);
                func_102DB8(&slot->end, owner->transform, &D_001D6300[i]);
            } else {
                Vec3 *up = &slot->transform.row[1].xyz;
                Vec3 *forward = &slot->transform.row[2].xyz;

                interpolate(up, &slot->start, &slot->end, progress);
                normalize(up);
                cross(forward, &D_001D64B0, up);
                normalize(forward);
                cross(&slot->transform.row[0].xyz, up, forward);
                attachment->transform.row[2] = slot->transform.row[2];
                attachment->transform.row[0] = slot->transform.row[0];
                attachment->transform.row[1] = slot->transform.row[1];
                attachment->transform.row[3] = slot->transform.row[3];
            }
            for (player_index = 0; player_index < 2; ++player_index) {
                Player *player = func_111AA0(player_index);
                Vec3 *direction = &contact.row[2].xyz;

                if (slot->phase == 1)
                    copy_xyz(direction, &slot->transform.row[1].xyz);
                else
                    copy_xyz(direction, &slot->end);
                cross(&contact.row[0].xyz, &D_001CE2C8, direction);
                normalize(&contact.row[0].xyz);
                copy_xyz(&contact.row[1].xyz, &D_001CE2C8);
                copy_xyz(&contact.row[3].xyz, position);
                contact.row[0].w = 0.0f;
                contact.row[1].w = 0.0f;
                contact.row[2].w = 0.0f;
                contact.row[3].w = 1.0f;
                func_0485C8(player, position, &D_001D6368, contact.row);
            }
            break;

        case 1:
            progress = slot->progress + dt;
            slot->progress = progress;
            if (1.0f <= progress) {
                copy_xyz(position, &slot->end);
                slot->phase = 2;
                slot->progress = 0.0f;
                copy_xyz(&slot->start, position);
                func_103040(&displacement, owner->transform, &D_001D6328[i]);
                slot->end.x = position->x - displacement.xyz.x;
                slot->end.y = position->y - displacement.xyz.y;
                slot->end.z = position->z - displacement.xyz.z;
                if (D_001BF240)
                    SND_PlayPositionalSound(D_001BF240, position, 0.0f, 0, D_001A2F64);
            } else {
                interpolate(position, &slot->start, &slot->end, progress);
            }
            copy_xyz(&attachment->transform.row[3].xyz, position);
            for (player_index = 0; player_index < 2; ++player_index) {
                Player *player = func_111AA0(player_index);

                if (slot->phase == 2)
                    func_0485C8(player, position, &D_001D6378, slot->transform.row);
                else {
                    copy_xyz(&displacement.xyz, &slot->end);
                    func_0485C8(player, &displacement.xyz, &D_001D6378, slot->transform.row);
                }
            }
            break;

        case 2:
            progress = slot->progress + dt * 4.0f;
            slot->progress = progress;
            if (1.0f <= progress) {
                copy_xyz(position, &slot->end);
                slot->phase = 3;
                slot->progress = 0.0f;
            } else {
                interpolate(position, &slot->start, &slot->end, progress);
            }
            copy_xyz(&attachment->transform.row[3].xyz, position);
            for (player_index = 0; player_index < 2; ++player_index)
                func_0485C8(func_111AA0(player_index), position, &D_001D6378, slot->transform.row);
            break;

        case 3:
            slot->angular_speed = 0.0f;
            slot->phase = 4;
            slot->angular_step = 0.0f;
            if (D_001BF24C)
                SND_PlayPositionalSound(D_001BF24C, position, slot->angular_speed,
                                        &slot->sound, D_001A2F64);
            func_156090(attachment);
            for (player_index = 0; player_index < 2; ++player_index)
                func_0485C8(func_111AA0(player_index), position, &D_001D6378, slot->transform.row);
            break;

        case 4: {
            float distance = func_155FF8((char *)attachment);
            float maximum = func_156008();
            float scale = -(distance / maximum);
            float yaw;

            displacement.xyz.x = D_001D6300[i].x + D_001D6328[i].xyz.x * scale;
            displacement.xyz.y = D_001D6300[i].y + D_001D6328[i].xyz.y * scale;
            displacement.xyz.z = D_001D6300[i].z + D_001D6328[i].xyz.z * scale;
            func_102DB8(&displacement.xyz, owner->transform, &displacement.xyz);
            copy_xyz(position, &displacement.xyz);
            if (distance == 0.0f) {
                slot->phase = 5;
                slot->progress = 0.25f;
                if (slot->sound) {
                    SND_StopPositionalSound(slot->sound, 1);
                    slot->sound = 0;
                }
            }
            yaw = slot->yaw + 0.03490659f;
            if (3.1415927f < yaw)
                yaw -= 6.2831855f;
            else if (yaw < -3.1415927f)
                yaw += 6.2831855f;
            slot->yaw = yaw;
            func_101F78(&rotation, yaw);
            func_102640(&attachment->transform, &rotation, &slot->transform);
            for (player_index = 0; player_index < 2; ++player_index)
                func_0485C8(func_111AA0(player_index), position, &D_001D6358, slot->transform.row);
            break;
        }

        case 5: {
            float previous = slot->progress;
            Vec3 reach;

            progress = previous + dt * -2.0f;
            slot->progress = progress;
            if (progress <= 0.0f) {
                slot->angular_step = 0.0f;
                slot->phase = 6;
                slot->progress = 0.0f;
                slot->angular_speed = 0.0f;
            }
            progress = (0.25f - slot->progress) * 4.0f;
            position->y += slot->progress - previous;
            clear_vector(&reach, 0, sizeof(reach));
            reach.x = D_001D6358.x;
            reach.y = (progress + progress) + 1.0f;
            reach.z = D_001D6358.z;
            for (player_index = 0; player_index < 2; ++player_index)
                func_0485C8(func_111AA0(player_index), position, &reach, slot->transform.row);
            func_101F78(&rotation, slot->yaw);
            func_102640(&attachment->transform, &rotation, &slot->transform);
            break;
        }

        case 6: {
            float previous, radius;
            Vec3 reach;

            slot->angular_speed += (dt * dt) * 6.2831855f;
            slot->angular_step += slot->angular_speed * dt;
            slot->angular_step = slot->angular_step < 2.1991148f ? slot->angular_step : 2.1991148f;
            previous = slot->progress;
            slot->progress = previous - slot->angular_step;
            if (slot->progress < -1.5707964f) {
                slot->progress = -1.5707964f;
                func_156030((char *)attachment);
            }
            func_101EE8(&rotation, slot->progress - previous);
            radius = func_156018();
            translate(position, &slot->transform.row[2].xyz, -radius);
            func_102640(&slot->transform, &rotation, &slot->transform);
            translate(position, &slot->transform.row[2].xyz, radius);
            clear_vector(&reach, 0, sizeof(reach));
            reach.x = D_001D6358.x;
            reach.y = 3.0f;
            reach.z = D_001D6358.z;
            func_1041A0(&contact.row[0].xyz, &contact.row[2].xyz, &D_001CE2C8,
                        &slot->transform.row[2].xyz);
            copy_xyz(&contact.row[1].xyz, &D_001CE2C8);
            copy_xyz(&contact.row[3].xyz, position);
            contact.row[0].w = 0.0f;
            contact.row[1].w = 0.0f;
            contact.row[2].w = 0.0f;
            contact.row[3].w = 1.0f;
            for (player_index = 0; player_index < 2; ++player_index)
                func_0485C8(func_111AA0(player_index), position, &reach, contact.row);
            func_101F78(&rotation, slot->yaw);
            func_102640(&attachment->transform, &rotation, &slot->transform);
            if (slot->progress == -1.5707964f) {
                func_011F40(position, 64.0f, 361.0f, 0.0f, 16.0f, 16.0f);
                slot->attachment = 0;
            }
            break;
        }

        default:
            break;
        }
    }
}
