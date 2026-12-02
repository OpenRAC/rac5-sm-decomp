/* USA LEVEL_01.REL:0x02B900. Handles the effect when an object breaks.
 * Default GNU EE link: 756/788 bytes, first difference +0x8.
 * Reconcile the direction and matrix pointer arguments with the accepted callees.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float entries[12];
    Vec3 position;
    float homogeneous;
} Matrix;

typedef struct {
    int first_particle;
    int particle_count;
    int visibility_bit;
    struct GDE_Sound *sound;
} BreakEffect;

typedef struct {
    BreakEffect *effects;
    char reserved04[4];
    unsigned char mesh_group[0x108];
    float rate;
    float accumulated;
} BreakEffects;

typedef struct {
    char reserved00[0x58];
    Vec3 origin;
    float scale;
} BreakGeometry;

typedef struct {
    char reserved00[0x14];
    BreakGeometry *geometry;
    char reserved18[0x1c];
} BreakGeometryEntry;

typedef struct {
    char reserved00[4];
    BreakGeometryEntry *entries;
} BreakGeometryTable;

typedef struct {
    Matrix matrix;
    BreakGeometryTable *geometry;
    unsigned char effect_id;
    unsigned char flags;
    unsigned short mesh_id;
} BreakObject;

typedef struct {
    char reserved00[0x54];
    unsigned short node_index;
    char reserved56;
    unsigned char node_table;
    char reserved58[4];
    unsigned int color;
    char reserved60;
    unsigned char flags;
    char reserved62;
    unsigned char visibility;
} MeshState;

typedef struct {
    char reserved00[0x10];
    char *mesh_storage;
    char reserved14[4];
} MeshGroup;

typedef struct {
    char reserved00[0x24];
    MeshGroup *groups;
} SceneMeshes;

typedef struct {
    char reserved00[0x68];
} NodeTable;

typedef struct {
    char reserved00[0x10];
    float emission_scale;
    char reserved14[0xc4];
    Vec3 direction;
} ParticleType;

struct P0366A0;
struct A0366A0 {
    char reserved00[0x1c];
    struct P0366A0 *parameters;
    ParticleType *types;
};

struct Obj0366A0 {
    Vec3 direction;
    float scale;
};

struct SND_Positional;
extern BreakEffects D_00231770;
extern SceneMeshes *D_00206D90;
extern unsigned int D_001F3FB8;
extern char D_002318C8[];
extern NodeTable D_0022F6F8[];
extern struct A0366A0 D_0023188C;

extern float sqrtf(float);
extern float floorf(float);
extern int rand(void);
extern void SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    struct GDE_Sound *, const Vec3 *, float, struct SND_Positional **, unsigned int);
extern void func_128A88(Matrix *, void *, const Matrix *, float, float, float);
extern void func_02B770(float, float *);
extern void func_095858(NodeTable *, unsigned int);
extern void func_128F50(float *, void *, const Matrix *, float, float, float);
extern float func_0366A0(struct Obj0366A0 *, struct A0366A0 *, const Vec3 *,
                        float *, float, float);
extern Vec3 *func_036800(struct A0366A0 *, int, const float *,
                        const struct Obj0366A0 *, unsigned int, float);
extern void func_02B838(Vec3 *, float);
extern int func_028650(void);
extern void func_154E00(const Matrix *, unsigned int);

int func_02B900(BreakObject *object)
{
    Matrix origin;
    float particle_basis[12];
    struct Obj0366A0 particle_motion;
    BreakEffect *effect;
    MeshState *mesh;
    BreakGeometry *geometry;
    float magnitude;
    const float *axis;

    if (object->flags & 1)
        return 1;

    effect = &D_00231770.effects[object->effect_id];
    mesh = (MeshState *)(D_00206D90->groups[D_00231770.mesh_group[object->effect_id]].mesh_storage
                         + object->mesh_id * sizeof(unsigned int));
    axis = &object->matrix.entries[8];
    magnitude = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    geometry = object->geometry->entries[object->effect_id].geometry;
    func_128A88(&origin, 0, &object->matrix, geometry->origin.x,
                geometry->origin.y, geometry->origin.z);
    func_02B770(magnitude * geometry->scale, &origin.position.x);

    if (effect->sound != 0) {
        SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
            effect->sound, &object->matrix.position, 0.0f, 0, D_001F3FB8);
    }
    if (effect->visibility_bit >= 0) {
        mesh->visibility = 1u << (effect->visibility_bit & 31);
        object->geometry = (BreakGeometryTable *)D_002318C8;
    } else {
        NodeTable *table = &D_0022F6F8[mesh->node_table];
        mesh->flags &= 0xFE;
        if (mesh->node_index != 0xFFFF) {
            func_095858(table, mesh->node_index);
            mesh->node_index = 0xFFFF;
        }
    }

    if (effect->particle_count != 0) {
        float inverse = 1.0f / magnitude;
        int particle;
        int end;
        float whole;

        func_128F50(particle_basis, 0, &object->matrix, inverse, inverse, inverse);
        particle = effect->first_particle;
        end = particle + effect->particle_count;
        do {
            float seed = rand();
            ParticleType *type = &D_0023188C.types[particle];
            Vec3 *position;

            func_0366A0(&particle_motion, &D_0023188C, &type->direction,
                        particle_basis, magnitude, seed);
            position = func_036800(&D_0023188C, particle, particle_basis,
                                   &particle_motion, mesh->color, magnitude);
            if (position != 0)
                func_02B838(position, magnitude * D_0023188C.types[particle].emission_scale);
            ++particle;
        } while (particle != end);

        D_00231770.accumulated += D_00231770.rate;
        whole = floorf(D_00231770.accumulated);
        D_00231770.accumulated -= whole;
        if (0.0f < whole) {
            int unit = func_028650();
            func_154E00(&origin, (int)whole * unit);
        }
    }
    return 3;
}
