/* RAC5 role
 * Symbol: func_18AE88
 * Name: UpdateDeadlyFluid
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl3DeadlyFluid
 * Confidence: high
 * Behavior: Per-frame update of the deadly fluid of the level. In state 0 it
 *   creates four pieces at points inside its volume, stores them and enters
 *   state 1; when a piece cannot be created it removes itself. Afterwards a
 *   timer drives the vertical scale with a sine, and when the timer runs out a
 *   burst object is created, the pieces move to new points, a new amplitude is
 *   drawn and the timer restarts at 75 frames. When a point lies in the volume
 *   and below the fluid height it calls func_03A858 with 0x2E.
 * Evidence: The class table names this slot Lvl3DeadlyFluid::update. The
 *   objects come from the entry table D_0021F410 by two identifiers through
 *   func_07C350, func_18B220 chooses a point in the volume, func_01A0B0 fills
 *   the tested point and func_084588 tests it against the volume. The effect
 *   of code 0x2E is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18AE88; one complete USA placement
 */

/* LEVEL_03.REL:0x18AE88 */
typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} EntryTable;

typedef struct Object Object;

typedef struct {
    int pad00;
    int volume;
    float amplitude;
    unsigned char active;
    char pad0D[3];
    Object *pieces[4];
} FluidData;

struct Object {
    float transform[16];
    char pad40[5];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    FluidData *data;
    char pad58[0x70 - 0x58];
    float timer;
};

extern EntryTable *D_0021F410;
extern float D_00230CC0[];
extern int rand(void);
extern float sinf(float);
extern void func_18B220(Object *object, float *position);
extern Object *func_07C350(Entry *entry, unsigned int variant, float *transform, int alpha);
extern void func_07C468(Object *object, int notify);
extern void func_197CC0(Object *object, int a, int volume);
extern void func_01A0B0(float *position);
extern int func_084588(int volume, float *position);
extern void func_03A858(int kind);

static __inline__ Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->entries[i].id == id)
            return &D_0021F410->entries[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int variant, float *transform)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07C350(entry, variant, transform, 0xFF);
}

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ float *GetPosition(float *transform)
{
    return &transform[12];
}

static __inline__ Object *SpawnPiece(Object *object)
{
    float transform[16];

    CopyTransform(transform, object->transform);
    func_18B220(object, GetPosition(transform));
    return Spawn(0xE021555E, 0, transform);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float base, float range)
{
    return Random() * range + base;
}

void func_18AE88(Object *object)
{
    FluidData *data;
    unsigned int i;

    data = object->data;
    if (object->mode == 0) {
        if (data->active) {
            for (i = 0; i < 4; i++) {
                Object *piece = SpawnPiece(object);


                if (piece == 0) {
                    func_07C468(object, 1);
                    return;
                }
                func_197CC0(piece, 0, data->volume);
                data->pieces[i] = piece;
            }
        }
        object->mode = 1;
    } else {
        float position[4];

        if (data->active) {
            object->timer -= 1.0f;
            if (object->timer < 0.0f) {
                Object *burst = Spawn(0x6DA6B234, 0x72A2EF4A, D_00230CC0);

                if (burst != 0) {
                    func_18B220(object, &burst->transform[12]);
                    for (i = 0; i < 4; i++)
                        func_18B220(object, &data->pieces[i]->transform[12]);
                    data->amplitude = RandomRange(0.1f, 0.9f);
                }
                object->timer = 75.0f;
            }
        }
        object->transform[5] = sinf(object->timer / 75.0f * 6.2831855f) * data->amplitude * 0.5f + 1.0f;
        func_01A0B0(position);
        if (func_084588(data->volume, position) && position[1] < object->transform[13])
            func_03A858(0x2E);
    }
}
