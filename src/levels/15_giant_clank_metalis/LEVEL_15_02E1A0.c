/* RAC5 role
 * Symbol: func_02E1A0
 * Name: PlaceArmorParts
 * Kind: descriptive
 * Subsystem: Player / Armor parts
 * Confidence: high
 * Behavior: Places the six armor parts of the player for this frame. For
 *   each part that is present it reads the current matrix of the bone the part
 *   belongs to. With a matrix argument the part matrix is the bone matrix
 *   times that matrix; for the second part the argument itself is first moved
 *   by two offsets in x and z. Without it the bone position is scaled by the
 *   model scale of the part, the result is taken relative to the body and the
 *   part is raised by the height stored in the player. Returns nothing.
 * Evidence: The menu preview functions at LEVEL_15:0x0ADD48 and
 *   LEVEL_15:0x09D4C0 call it with the player, its body and a matrix and then
 *   draw the six parts. D_00162B48 holds one bone number for each part,
 *   func_070370 returns a bone matrix and func_0EA288 multiplies two matrices.
 *   Why the offsets D_0014939C and D_001493A0 are added is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02E1A0, LEVEL_21.REL + 0x02E1A0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02E1A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 front;
    float w2;
    Vec3 position;
    float w3;
} Matrix;

typedef struct {
    char pad00[0x10];
    float scale;
} Skeleton;

typedef struct {
    char pad00[0x1C];
    Skeleton *skeleton;
} Mesh;

typedef struct {
    char pad00[4];
    Mesh *mesh;
    char pad08[0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
} Body;

typedef struct {
    char pad000[0x5B8];
    Body *parts[6];
    char pad5D0[0x3C4];
    float lift;
} Player;

extern int D_00162B48[6];
extern struct {
    float value;
} D_0014939C;
extern struct {
    float value;
} D_001493A0;

extern Matrix *func_070370(int key, int enabled);
extern void func_0EA288(Matrix *out, const Matrix *a, const Matrix *b);

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline float GetScale(Body *body)
{
    return body->model->entries[body->model_index].mesh->skeleton->scale;
}

void func_02E1A0(Player *player, Body *body, Matrix *matrix)
{
    Matrix local;
    Matrix *bone;
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (player->parts[i] == 0)
            continue;
        bone = func_070370(D_00162B48[i], 1);
        if (bone == 0)
            continue;
        local = *bone;
        if (matrix) {
            if (i == 1) {
                matrix->position.x += D_0014939C.value;
                matrix->position.z += D_001493A0.value;
            }
            func_0EA288(&player->parts[i]->matrix, &local, matrix);
        } else {
            Scale(&local.position, GetScale(player->parts[i]));
            func_0EA288(&player->parts[i]->matrix, &local, &body->matrix);
            player->parts[i]->matrix.position.y += player->lift;
        }
    }
}
