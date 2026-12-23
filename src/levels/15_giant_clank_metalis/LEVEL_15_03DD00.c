/* RAC5 role
 * Symbol: func_03DD00
 * Name: ReturnPlayerToSafeMatrix
 * Kind: inferred
 * Subsystem: Player / Respawn
 * Confidence: medium
 * Behavior: Copies the saved matrix at 0xADC back into the player's matrix
 *   and into the two facing vectors, clears the movement values, sets both
 *   height values from the restored position and resets the state word at
 *   0x168. Then it calls func_02F6D8, turns the camera to the horizontal
 *   facing direction with func_003410, calls func_0034C8 and copies the vector
 *   D_0016C5D8 into the field at 0x1B4.
 * Evidence: The function follows LEVEL_01_04BF08, which
 *   OpenRAC/rac-sac-decomp names PLAYER_SetMatrix, and writes the same matrix,
 *   facing and height fields. The same source names the callees func_003410
 *   and func_0034C8 CAMDRIVER_SetAzimuthFacingDirection and
 *   CAMDRIVER_RestoreElevation. When the saved matrix is written, and the
 *   meaning of the fields at 0x168 and 0x1B4, are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03DD00, LEVEL_21.REL + 0x03DD00; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03DD00 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix4;

typedef struct {
    Matrix4 matrix;
    char pad_040[0x168 - 0x40];
    int field_168;
    char pad_16C[0x1B4 - 0x16C];
    Vec3 field_1B4;
    char pad_1C0[0x200 - 0x1C0];
    Vec4 facing;
    Vec4 last_facing;
    char pad_220[0x254 - 0x220];
    Vec3 velocity;
    char pad_260[0x2DC - 0x260];
    float height;
    float last_height;
    float fall_speed;
    char pad_2E8[0xAD8 - 0x2E8];
    float field_AD8;
    Matrix4 safe_matrix;
} Player;

extern Vec3 D_0016C5D8;

extern void func_02F6D8(void *player);
extern void func_003410(float *direction, void *frames, void *blend, float strength);
extern void func_0034C8(int frames, int blend, float strength);

static __inline__ void CopyVec3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMatrix(Matrix4 *out, const Matrix4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

void func_03DD00(Player *player)
{
    Vec3 direction;

    player->field_AD8 = 0.0f;
    CopyMatrix(&player->matrix, &player->safe_matrix);
    CopyVec4(&player->facing, &player->safe_matrix.forward);
    CopyVec4(&player->last_facing, &player->safe_matrix.forward);
    player->velocity.x = player->velocity.y = player->velocity.z = 0.0f;
    player->fall_speed = 0.0f;
    player->height = player->last_height = player->matrix.position.y;
    player->field_168 = 0;
    CopyVec3(&direction, (Vec3 *)&player->facing);
    direction.y = 0.0f;
    func_02F6D8(player);
    func_003410(&direction.x, (void *)100, (void *)3, 1.0f);
    func_0034C8(100, 3, 1.0f);
    CopyVec3(&player->field_1B4, &D_0016C5D8);
}
