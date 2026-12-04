/* USA LEVEL_16.REL:0x029340, 688 bytes.
 * Initialize a level object and spawn the profile's linked effects.
 * The pinned route links 676 bytes with 161 differing words from +0x4.
 * Reopen after recovering the original lifetimes of the two table pointers
 * and the spawn cursor across the transform and import calls.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix4;

typedef struct {
    Vec3 rows[4];
} Matrix43;

typedef struct {
    char pad00[0x58];
    Vec3 offset;
    float scale;
} PartSettings;

typedef struct {
    char pad00[0x14];
    const PartSettings *settings;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Descriptor;

typedef struct {
    Matrix4 transform;
    const Descriptor *descriptor;
    unsigned char part;
    unsigned char mode;
    unsigned short link;
} Object;

typedef struct Sound Sound;

typedef struct {
    int first, count;
    int group;
    Sound *sound;
} Profile;

typedef struct {
    const Profile *profiles;
} Config;

typedef struct {
    char pad00[0x54];
    unsigned short node;
    char pad56;
    unsigned char chain;
    char pad58[4];
    unsigned int color;
    char pad60;
    unsigned char flags;
    char pad62;
    unsigned char group_bit;
} Link;

typedef struct {
    char pad00[0x10];
    char *link_base;
    char pad14[4];
} LinkTable;

typedef struct {
    char pad00[0x24];
    const LinkTable *tables;
} Level;

typedef struct {
    char bytes[0x68];
} Chain;

typedef struct {
    char pad00[0x10];
    float scale;
    char pad14[0xC4];
    Vec3 direction;
} Spawn;

typedef struct {
    char pad00[0x20];
    const Spawn *spawns;
} SpawnConfig;

extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
    Sound *sound, const Vec3 *position, float gain, void *out, unsigned int context);
extern float sqrtf(float value);
extern int rand(void);
extern void func_105D98(Matrix4 *out, void *context, const Matrix4 *transform,
                        float x, float y, float z);
extern void func_0291B0(float scale, float *position);
extern void func_086440(Chain *chain, unsigned int index);
extern void func_105FA8(Matrix43 *out, void *context, const Matrix4 *transform,
                        float x, float y, float z);
extern float func_032818(Vec4 *out, const SpawnConfig *config,
                        const Vec3 *direction, const Matrix43 *matrix,
                        float scale, float random);
extern Vec3 *func_032978(const SpawnConfig *config, int index, const Matrix43 *matrix,
                        const Vec4 *direction, unsigned int color, float scale);
extern void func_029278(Vec3 *position, float scale);

extern unsigned char D_001E0470[];
extern Level *D_001B48A0;
extern unsigned int D_001A1AE4;
extern const Descriptor D_001E05C8;
extern Chain D_001DE3F8[];
extern SpawnConfig D_001E058C;

int func_029340(Object *object)
{
    unsigned int part;
    Vec3 axis;
    float length_squared, scale;
    const Config *config;
    const Profile *profile;
    Link *link;
    const PartSettings *settings;
    Matrix4 matrix;

    if (object->mode & 1)
        return 1;

    axis = object->transform.rows[2].xyz;
    length_squared = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    part = object->part;
    config = (const Config *)D_001E0470;
    profile = &config->profiles[part];
    link = (Link *)(D_001B48A0->tables[D_001E0470[8 + part]].link_base +
                    object->link * sizeof(unsigned int));
    scale = sqrtf(length_squared);

    settings = object->descriptor->parts[object->part].settings;
    func_105D98(&matrix, 0, &object->transform,
                settings->offset.x, settings->offset.y, settings->offset.z);
    func_0291B0(scale * settings->scale, &matrix.rows[3].xyz.x);
    if (profile->sound != 0)
        SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(
            profile->sound, &object->transform.rows[3].xyz, 0.0f, 0, D_001A1AE4);

    if (profile->group >= 0) {
        link->group_bit = 1u << (profile->group & 31);
        object->descriptor = &D_001E05C8;
    } else {
        link->flags &= 0xfe;
        if (link->node != 0xffffu) {
            func_086440(&D_001DE3F8[link->chain], link->node);
            link->node = 0xffffu;
        }
    }

    if (profile->count != 0) {
        Matrix43 reduced;
        Vec4 direction;
        float inverse = 1.0f / scale;
        int i, end;

        func_105FA8(&reduced, 0, &object->transform, inverse, inverse, inverse);
        i = profile->first;
        end = i + profile->count;
        do {
            int random = rand();
            Vec3 *position;

            func_032818(&direction, &D_001E058C, &D_001E058C.spawns[i].direction,
                        &reduced, scale, (float)random);
            position = func_032978(&D_001E058C, i, &reduced, &direction, link->color, scale);
            if (position != 0)
                func_029278(position, scale * D_001E058C.spawns[i].scale);
            i++;
        } while (i != end);
    }
    return 3;
}
