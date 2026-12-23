/* RAC5 role
 * Symbol: func_199F58
 * Name: Lvl07ExplodeDoor_Update
 * Kind: descriptive
 * Subsystem: Moby / Exploding door
 * Confidence: high
 * Behavior: Update callback of the exploding door of Dreamtime. When the
 *   player enters the trigger volume it plays the sound and moves to state 1.
 *   State 1 then opens the door, starts the explosions and a camera shake,
 *   saves the progress flag and moves to state 2.
 * Evidence: The body is the update callback of the class Lvl07ExplodeDoor in
 *   the class callback table. func_086800 tests a point against the volume,
 *   func_082B38 plays D_0021CFF4, func_0124E8 starts a camera shake and
 *   func_027830 stores a progress bit. func_0734A0 has no accepted source and
 *   is taken as the explosion call.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x199F58; one complete USA placement
 */

/* LEVEL_07.REL:0x199F58 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[0x30];
    Vec3 position_30;
} Target;

typedef struct {
    int first_00;
    Target *second_04;
    const void *volume_08;
} References;

typedef struct {
    Matrix matrix_00;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0xE];
    References *references_54;
} Object;

typedef struct {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float near_1C;
    float far_20;
} Sound;

extern Sound *D_0021CFF4;
extern Vec3 D_002391E8[];
extern char D_003AC580[];
extern char D_00223F30[];

extern int func_086800(const void *volume, const Vec3 *point);
extern void func_082B38(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near, float far);
extern void func_19A188(Object *object);
extern void func_1B7790(Object *object);
extern void func_0F0730(unsigned int index, Vec3 *position);
extern void func_0734A0(Matrix *matrix, void *a, void *b);
extern void func_0124E8(Vec3 *origin, float inner, float outer, float force, float low, float high);
extern void func_027830(int index, unsigned char value, unsigned char bit);

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0)
        func_082B38(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->near_1C, sound->far_20);
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->m[8] = in->m[8];
    out->m[9] = in->m[9];
    out->m[10] = in->m[10];
    out->m[11] = in->m[11];
    out->m[0] = in->m[0];
    out->m[1] = in->m[1];
    out->m[2] = in->m[2];
    out->m[3] = in->m[3];
    out->m[4] = in->m[4];
    out->m[5] = in->m[5];
    out->m[6] = in->m[6];
    out->m[7] = in->m[7];
    out->m[12] = in->m[12];
    out->m[13] = in->m[13];
    out->m[14] = in->m[14];
    out->m[15] = in->m[15];
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_199F58(Object *object)
{
    References *references = object->references_54;

    if (object->state_45 == 0) {
        if (func_086800(references->volume_08, &references->second_04->position_30)) {
            PlaySound(object, D_0021CFF4);
            object->state_45 = 1;
        }
    } else if (object->state_45 == 1) {
        Matrix matrix;
        unsigned int i;

        func_19A188(object);
        func_1B7790(object);
        func_0F0730(0, D_002391E8);
        CopyMatrix(&matrix, &object->matrix_00);
        for (i = 0; i < 4.0f; i++) {
            Copy((Vec3 *)&matrix.m[12], &D_002391E8[i]);
            func_0734A0(&matrix, D_003AC580, D_00223F30);
        }
        func_0124E8((Vec3 *)&matrix.m[12], 100.0f, 900.0f, 0.0f, 50.0f, 50.0f);
        object->state_45 = 2;
        func_027830(0x32, 1, 1);
    }
}
