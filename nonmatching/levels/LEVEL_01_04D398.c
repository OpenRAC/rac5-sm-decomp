/* USA LEVEL_01:0x04D398. Update the secondary transform of the player. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, translation; } Transform;

typedef struct {
    Transform current;
    Transform secondary;
    char pad80[0x80];
    short state;
    char pad102[0x1A6];
    Vec4 ground_normal;
    char pad2B8[0x2E4];
    Transform *fallback;
    char pad5A0[0x3C0];
    unsigned long long flags;
} TransformPlayer;

extern int func_06AB80(char *player);
extern char *func_06AE70(char *player);
extern void func_1270A0(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern float sqrtf(float);

static inline void copy_vector(Vec4 *out, const Vec4 *in)
{
    out->xyz.x = in->xyz.x;
    out->xyz.y = in->xyz.y;
    out->xyz.z = in->xyz.z;
    out->w = in->w;
}

void func_04D398(TransformPlayer *player)
{
    const Transform *source;

    if (func_06AB80((char *)player)) {
        source = (const Transform *)func_06AE70((char *)player);
    } else if ((player->flags >> 52) & 1) {
        Vec4 *normal = &player->ground_normal;

        if (__builtin_fabsf(normal->xyz.y) < 0.99f) {
            float size_sq = normal->xyz.x * normal->xyz.x + normal->xyz.y * normal->xyz.y +
                            normal->xyz.z * normal->xyz.z;
            float inv_size = 1.0f / sqrtf(size_sq);
            normal->xyz.x *= inv_size;
            normal->xyz.y *= inv_size;
            normal->xyz.z *= inv_size;
            func_1270A0(&player->secondary.right.xyz, &player->secondary.up.xyz, &normal->xyz,
                        &player->current.up.xyz, &player->current.right.xyz);
            player->secondary.forward.xyz.x = normal->xyz.x;
            player->secondary.forward.xyz.y = normal->xyz.y;
            player->secondary.forward.xyz.z = normal->xyz.z;
            player->secondary.translation.xyz.x = player->current.translation.xyz.x;
            player->secondary.translation.xyz.y = player->current.translation.xyz.y;
            player->secondary.translation.xyz.z = player->current.translation.xyz.z;
            player->secondary.translation.w = 1.0f;
            return;
        }
        source = player->fallback;
    } else if (player->state == 31) {
        source = player->fallback;
    } else {
        copy_vector(&player->secondary.forward, &player->current.forward);
        copy_vector(&player->secondary.right, &player->current.right);
        copy_vector(&player->secondary.up, &player->current.up);
        copy_vector(&player->secondary.translation, &player->current.translation);
        return;
    }

    copy_vector(&player->secondary.forward, &source->forward);
    copy_vector(&player->secondary.right, &source->right);
    copy_vector(&player->secondary.up, &source->up);
    copy_vector(&player->secondary.translation, &source->translation);
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 628 of 628 retail bytes.
 * First differing word at +0x8 (prologue value placement).
 * Compare the separate self-copy path with the retail load/store order and establish the source extent of func_06AE70.
 */
