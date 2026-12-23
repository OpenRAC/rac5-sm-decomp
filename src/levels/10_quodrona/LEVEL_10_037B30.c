/* RAC5 role
 * Symbol: func_037B30
 * Name: UpdateAttachedParts
 * Kind: descriptive
 * Subsystem: Player / Attached parts
 * Confidence: medium
 * Behavior: Places the models a player carries after his pose is known,
 *   unless his body has flag 0x20. It starts pending bursts at two body slots,
 *   reads the bone matrices for the first and second held model, scales their
 *   translation by the model scale, combines them with the body transform and
 *   optionally rescales the axes; the second model also gets its second and
 *   third axes reversed. A copy of each matrix is kept in the player record,
 *   the other attached models are updated, the heights are raised by the value
 *   at +0x994, and the ready byte is set.
 * Evidence: func_08C060 is the accepted bone matrix getter and func_123238
 *   combines two matrices. The accepted functions LEVEL_01:0x038A60 and
 *   LEVEL_01:0x038E78 place the other attached models of the same record in
 *   the same way, LEVEL_01:0x041178 spawns the bursts at a body slot, and
 *   LEVEL_01:0x028E10 rebuilds the basis of the two records at +0x5EC and
 *   +0x7A8. What the two held models are is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x037B30; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x037B30 */
struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    struct Vec4 row[4];
};

struct Player;
struct Actor;

struct Owner {
    char pad00[0xE4];
    struct Player *player;
};

struct ModelScale {
    char pad00[0x10];
    float scale;
};

struct Model {
    char pad00[0x1C];
    struct ModelScale *info;
};

struct ModelPart {
    char pad00[4];
    struct Model *model;
    char pad08[0x2C];
};

struct ClassData {
    char pad00[4];
    struct ModelPart *parts;
};

struct Actor {
    struct Matrix transform;
    struct ClassData *class_data;
    unsigned char part;
    char pad45[3];
    struct Owner *owner;
    char pad4C[0x18];
    unsigned int flags;
};

struct Attachment {
    char pad00[0x168];
};

struct Player {
    struct Matrix transform;
    char pad40[0xC0];
    short kind;
    char pad102[0x46E];
    unsigned char emit_primary;
    unsigned char emit_secondary;
    char pad572[0x2A];
    struct Actor *model;
    char pad5A0[4];
    struct Matrix *primary;
    struct Matrix *secondary;
    char pad5AC[0x28];
    struct Actor *attachment_target;
    char pad5D8[0x14];
    struct Attachment first;
    char pad754[0x54];
    struct Attachment second;
    char pad910[0x50];
    unsigned long flags;
    char pad968[0x2C];
    float height_adjustment;
    char pad998[0x30];
    float axis_scale;
    unsigned char adjust_scale;
    char pad9CD[0x37];
    struct Matrix primary_matrix;
    struct Matrix secondary_matrix;
    char padA84[0x548];
    unsigned char model_ready;
};

extern int D_001FD704;
extern int D_001FD708;
extern int D_001FD70C;
extern int D_001FD710;
extern unsigned char D_001FD5E9;

extern float sqrtf(float value);
extern void func_064780(struct Player *player);
extern void func_03F880(struct Player *player, int point);
extern void func_07D6C8(struct Actor *actor, float *out, int point);
extern int func_023338(struct Player *player);
extern struct Matrix *func_08C060(int key, int mode);
extern int func_0699B0(struct Player *player);
extern void func_123238(struct Matrix *destination, const struct Matrix *offset,
                        const struct Matrix *base);
extern void func_037410(struct Player *player);
extern void func_037828(struct Player *player, struct Actor *actor, int mode);
extern void func_1A76B0(struct Player *player);
extern void func_037A08(struct Player *player);
extern void func_028BE8(struct Attachment *attachment, struct Player *player,
                        float scale, float height_adjustment);

static inline struct ModelScale *model_info(struct Player *player,
                                           struct Actor *actor)
{
    return player->model->class_data->parts[actor->part].model->info;
}

static inline void normalize_axis(struct Vec4 *axis, float scale)
{
    float length2 = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;

    if (!(length2 < 2.384185791015625e-7f)) {
        float factor = scale / sqrtf(length2);
        axis->x *= factor;
        axis->y *= factor;
        axis->z *= factor;
    }
}

static inline void scale_axes(struct Matrix *matrix, float scale)
{
    normalize_axis(&matrix->row[2], scale);
    normalize_axis(&matrix->row[1], scale);
    normalize_axis(&matrix->row[0], scale);
}

static inline void install_matrix(struct Matrix *out, struct Matrix *offset,
                                  struct Player *player, struct Actor *actor)
{
    float scale = model_info(player, actor)->scale;

    offset->row[3].x *= scale;
    offset->row[3].y *= scale;
    offset->row[3].z *= scale;
    player->transform.row[3].w = 1.0f;
    player->model->transform.row[3].w = 1.0f;
    func_123238(out, offset, &player->model->transform);
}

static inline void negate(struct Vec4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline struct Matrix *attachment_matrix(int mode)
{
    if ((unsigned int)mode - 1 < 3 || mode == 8 || mode == 5 || mode == 6)
        return func_08C060(D_001FD704, 1);
    if (mode == 7 || mode == 4)
        return func_08C060(D_001FD710, 1);
    return func_08C060(D_001FD70C, 1);
}

void func_037B30(struct Actor *actor)
{
    struct Player *player = actor->owner->player;
    struct Matrix offset;
    struct Matrix *base;
    struct Matrix *out;
    struct ModelScale *info;

    if (actor->flags & 0x20) {
        return;
    }

    if (player->kind == 0x22) {
        func_064780(player);
    }
    if (player->emit_primary) {
        func_03F880(player, 0x66);
        player->emit_primary = 0;
    } else if (player->emit_secondary) {
        func_03F880(player, 0x5F);
        player->emit_secondary = 0;
    }
    if (player->attachment_target) {
        func_07D6C8(actor, &player->attachment_target->transform.row[3].x, 3);
    }

    base = attachment_matrix(func_023338(player));

    if (player->primary && !(player->flags & 0x1000080000000000UL)) {
        out = &player->primary_matrix;
        if (func_0699B0(player) == 0) {
            out = player->primary;
        }
        offset = *base;
        install_matrix(out, &offset, player, actor);
        if (player->adjust_scale) {
            scale_axes(out, player->axis_scale);
        }
        if (out != &player->primary_matrix) {
            player->primary_matrix = *out;
        }
    }

    if (base && player->secondary && !(player->flags & 0x1000080000000000UL)) {
        out = &player->secondary_matrix;
        offset = *func_08C060(D_001FD708, 1);
        if (func_0699B0(player) == 0) {
            out = player->secondary;
        }
        install_matrix(out, &offset, player, actor);
        if (player->adjust_scale) {
            scale_axes(out, player->axis_scale);
        }
        negate(&out->row[2]);
        negate(&out->row[1]);
        if (out != &player->secondary_matrix) {
            player->secondary_matrix = *out;
        }
    }

    func_037410(player);
    func_037828(player, actor, 0);
    if (D_001FD5E9) {
        func_1A76B0(player);
    }
    func_037A08(player);
    if (player->primary) {
        player->primary->row[3].y += player->height_adjustment;
    }
    if (player->secondary) {
        player->secondary->row[3].y += player->height_adjustment;
    }
    info = model_info(player, actor);
    func_028BE8(&player->first, player, info->scale, player->height_adjustment);
    func_028BE8(&player->second, player, info->scale, player->height_adjustment);
    player->model_ready = 1;
}
