/* RAC5 role
 * Symbol: func_0326A8
 * Name: UpdatePlayer
 * Kind: descriptive
 * Subsystem: Player / Frame update
 * Confidence: high
 * Behavior: Runs one player for a frame. It counts a timer down, makes the
 *   player the current one and, when a replacement update function is
 *   installed, calls only that. Otherwise it stores the previous velocity and
 *   runs the movement, animation, weapon and gadget steps when flag 47 is set,
 *   or only the reset step. It copies one flag bit of the body to the attached
 *   meshes, builds the final transform, clears the per-frame values and moves
 *   the player's collision node to the grid that fits its bounds.
 * Evidence: func_0388E8 is the per-frame integration, func_020118 the gadget
 *   transition and func_0278E0 builds the matrix from the two player matrices.
 *   func_073F50 computes the bounds and func_085AA0 is the insertion into the
 *   collision grid. In state 0x23 two meshes are queued for a callback. The
 *   meaning of the copied flag bit is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0326A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0326A8 */
typedef struct Player Player;
typedef struct Mesh Mesh;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    float m[4][4];
} Matrix;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

struct Mesh {
    char pad_00[0x40];
    Class *class_40;
    unsigned char variant_44;
    char pad_45[0x64 - 0x45];
    unsigned int flags_64;
};

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xB];
    unsigned char region_0F;
    Mesh *owner_10;
    struct Link *previous_14;
} Link;

typedef void (*Update)(Player *player);

struct Player {
    char pad_000[0x30];
    Matrix matrix_030;
    char pad_070[0xD8 - 0x70];
    int word_0D8;
    char pad_0DC[0xF0 - 0xDC];
    int timer_0F0;
    char pad_0F4[0x100 - 0xF4];
    short state_100;
    char pad_102[0x59C - 0x102];
    Mesh *body_59C;
    Mesh *part_5A0;
    Mesh *part_5A4;
    Mesh *part_5A8;
    Mesh *part_5AC;
    char pad_5B0[0x5B8 - 0x5B0];
    Mesh *parts_5B8[6];
    char pad_5D0[0x960 - 0x5D0];
    unsigned long flags_960;
    char pad_968[0x9E4 - 0x968];
    float scale_9E4;
    char pad_9E8[0xAA4 - 0x9E8];
    Vec3 velocity_AA4;
    char pad_AB0[0xB3C - 0xAB0];
    Matrix matrix_B3C;
    char pad_B7C[0xDD4 - 0xB7C];
    Update *update_DD4;
    char pad_DD8[0xFB4 - 0xDD8];
    Vec3 previous_FB4;
    char pad_FC0[0xFCC - 0xFC0];
    unsigned char byte_FCC;
    char pad_FCD[3];
    Link link_FD0;
};

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern const Vec3 D_001C43C0;
extern Vec3 D_001EB878;
extern struct {
    Player *player;
} D_001A3594;
extern unsigned char D_001A35E8;
extern Matrix D_001E42D8;
extern Grid D_001DE778[];

extern void func_0130C0(void);
extern void func_020118(Player *player, float elapsed);
extern void func_0278E0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0388E8(Player *player);
extern void func_0393D0(Player *player, float elapsed);
extern void func_039768(void);
extern void func_03BD40(Player *player);
extern void func_03C990(Player *player);
extern void func_045850(Player *player);
extern void func_0462F0(Player *player);
extern int func_046318(Player *player);
extern void func_047870(Player *player, float elapsed);
extern void func_047DC0(Mesh *mesh);
extern void func_0533E0(Player *player);
extern int func_072DF0(Mesh *mesh, void (*callback)(Mesh *mesh), int argument);
extern int func_073F50(void *low, void *high, void *object);
extern void func_085AA0(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void SetUpVector(Vec3 up)
{
    D_001EB878 = up;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline int IsRiding(const Player *player)
{
    return player->state_100 == 0x23;
}

static inline void SetHidden(Mesh *mesh, int hidden)
{
    if (mesh != 0)
        mesh->flags_64 = (mesh->flags_64 & ~0x400000) | (hidden << 22);
}

static inline unsigned int GetFlag(const Mesh *mesh, int bit)
{
    return (mesh->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Mesh *mesh)
{
    const Variant *variant = &mesh->class_40->variants_04[mesh->variant_44];
    unsigned int flags = (mesh->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (mesh->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(mesh, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveLink(Link *link)
{
    if (link->previous_14 != 0) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00 != 0)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void MoveLink(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    RemoveLink(link);
    link->region_0F = region;
    func_085AA0(&D_001DE778[region], link, low, high, flags);
}

static inline void UpdateLink(Link *link)
{
    Mesh *owner = link->owner_10;
    unsigned int flags = GetRegionFlags(owner) | 0x40;
    Vec4 low;
    Vec4 high;

    if (func_073F50(&low, &high, owner))
        MoveLink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveLink(link);
}

void func_0326A8(Player *player, float elapsed)
{
    int i;
    unsigned int j;
    int hidden;

    if (player->timer_0F0 != 0)
        player->timer_0F0--;
    D_001A3594.player = player;
    SetUpVector(D_001C43C0);
    if (player->update_DD4 != 0) {
        (*player->update_DD4)(player);
        return;
    }
    if (player->body_59C == 0)
        return;
    func_047870(player, elapsed);
    func_0130C0();
    Copy(&player->previous_FB4, &player->velocity_AA4);
    if (player->flags_960 & (1UL << 47)) {
        for (i = 0; i < 1; i++) {
            D_001A35E8 = i == 0;
            func_045850(player);
            func_0388E8(player);
            func_03BD40(player);
            func_03C990(player);
            ((void (*)(Player *player))func_039768)(player);
            func_0393D0(player, elapsed);
            func_020118(player, elapsed);
        }
        D_001A35E8 = 1;
        if (func_046318(player)) {
            func_0462F0(player);
            func_0533E0(player);
        }
    } else {
        func_045850(player);
    }
    if (IsRiding(player)) {
        if (player->part_5A4 != 0)
            func_072DF0(player->part_5A4, func_047DC0, 0);
        if (player->part_5A8 != 0)
            func_072DF0(player->part_5A8, func_047DC0, 0);
    }
    hidden = ((int)player->body_59C->flags_64 >> 22) & 1;
    SetHidden(player->part_5A4, hidden);
    SetHidden(player->part_5A8, hidden);
    SetHidden(player->part_5A0, hidden);
    SetHidden(player->part_5AC, hidden);
    for (j = 0; j < 6; j++)
        SetHidden(player->parts_5B8[j], hidden);
    func_0130C0();
    func_0278E0(&player->matrix_B3C, &player->matrix_030, &D_001E42D8);
    player->word_0D8 = 0;
    player->flags_960 &= ~(1UL << 55);
    player->scale_9E4 = 1.0f;
    player->byte_FCC = 0;
    UpdateLink(&player->link_FD0);
}
