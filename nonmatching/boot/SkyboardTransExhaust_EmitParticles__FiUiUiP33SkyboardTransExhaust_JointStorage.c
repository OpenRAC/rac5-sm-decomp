/* USA boot 01E72450.
 * Isolated gnu-ee-trial -O2 -G0 SN link reproduces all 180 body bytes. Four
 * zero alignment bytes follow the body.
 * The 0x70-byte engine record gets its joint pointer at +0x68. Each 0x48-byte storage
 * record starts with an eight-byte prefix followed by the joint matrix.
 * The member names follow the two-storage caller. Each call emits one
 * particle using zero float offsets.
 */
typedef struct {
    unsigned char prefix[0x68];
    void *joint;
    unsigned char suffix[4];
} EnginePart;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned char pad_00[0x38];
    VEC3 pos;
    unsigned char pad_44[4];
} JointStorage;

extern EnginePart D_01EF0C60[];
extern void SkyboardTransExhaust_EmitParticles__FiUiUiff(int type, unsigned int engine,
                                                   unsigned int count, float x, float y);

void SkyboardTransExhaust_EmitParticles__FiUiUiP33SkyboardTransExhaust_JointStorage(int type, unsigned int engine,
        unsigned int count, JointStorage *storage)
{
    EnginePart *part = &D_01EF0C60[engine];
    unsigned int i;

    if (storage == 0 || count == 0)
        return;
    for (i = 0; i < count; ++i) {
        part->joint = &storage[i].pad_00[8];
        SkyboardTransExhaust_EmitParticles__FiUiUiff(type, engine, 1, 0.0f, 0.0f);
    }
}
