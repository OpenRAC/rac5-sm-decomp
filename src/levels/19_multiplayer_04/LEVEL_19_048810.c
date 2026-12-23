/* RAC5 role
 * Symbol: func_048810
 * Name: PlaceRidingMeshes
 * Kind: inferred
 * Subsystem: Player / Attached meshes
 * Confidence: medium
 * Behavior: Mesh callback for the two attached meshes of a player in state
 *   0x23; in any other state it does nothing. For another player, or when bit
 *   1 of the player word at +0xF10 is clear, it clears flag 0x20 of the first
 *   mesh when the mode is 1 and flag bit 43 is clear, and copies one of the
 *   two stored matrices at +0xA04 to the mesh; the first mesh is not moved
 *   while bit 43 is set. For the local player with that bit set it sets flag
 *   0x20 of the first mesh when the mode is 1 and places the mesh with
 *   func_05B828 or func_05B850.
 * Evidence: The player frame update at LEVEL_16:0x033DD8 queues both meshes
 *   with this callback in state 0x23. D_0019C020 is compared with the player
 *   number minus one. func_05B828 and func_05B850 run the follow camera for
 *   the matching mesh. What bit 43, bit 1 and the time from func_17C668 stand
 *   for is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x048810; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x048810 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Mesh Mesh;

typedef struct {
    char pad_000[0xF4];
    int number_0F4;
    char pad_0F8[8];
    short state_100;
    char pad_102[0x5A4 - 0x102];
    Mesh *part_5A4;
    Mesh *part_5A8;
    char pad_5AC[0x960 - 0x5AC];
    unsigned long flags_960;
    char pad_968[0x9A0 - 0x968];
    int mode_9A0;
    char pad_9A4[0xA04 - 0x9A4];
    Matrix hands_A04[2];
    char pad_A84[0xF10 - 0xA84];
    unsigned long flags_F10;
} Player;

typedef struct {
    Player *player;
} Owner;

struct Mesh {
    Matrix matrix;
    char pad_40[0x18];
    Owner *owner;
    char pad_5C[8];
    int flags;
};

extern int D_0019C020;

extern float func_17C668(Mesh *mesh);
extern void func_05B828(Player *player);
extern void func_05B850(Player *player);

static __inline__ int IsFlagged(Player *player)
{
    return (unsigned char)(player->flags_F10 >> 1) & 1;
}

static __inline__ int InState(Player *player, int state)
{
    return player->state_100 == state;
}

static __inline__ int IsShown(Player *player, long busy)
{
    return player->mode_9A0 == 1 && !busy;
}

static __inline__ long IsBusy(Player *player)
{
    return (player->flags_960 >> 43) & 1;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

void func_048810(Mesh *mesh)
{
    Player *player = mesh->owner->player;

    if (!InState(player, 0x23))
        return;
    if (!(D_0019C020 == player->number_0F4 - 1 && IsFlagged(player))) {
        long busy = IsBusy(player);

        if (IsShown(player, busy)) {
            if (mesh == player->part_5A4)
                mesh->flags &= ~0x20;
        }
        if (mesh == player->part_5A4 && !busy)
            CopyMatrix(&mesh->matrix, &player->hands_A04[0]);
        else if (mesh == player->part_5A8)
            CopyMatrix(&mesh->matrix, &player->hands_A04[1]);
    } else {
        long late = 0;

        if (player->flags_960 & (1L << 43)) {
            if (func_17C668(mesh) > 0.034333333f)
                late = 1;
        }
        if (IsShown(player, late)) {
            if (mesh == player->part_5A4)
                mesh->flags |= 0x20;
        }
        if (mesh == player->part_5A4 && !(player->flags_960 & (1L << 43)))
            func_05B828(player);
        else if (mesh == player->part_5A8)
            func_05B850(player);
    }
}
