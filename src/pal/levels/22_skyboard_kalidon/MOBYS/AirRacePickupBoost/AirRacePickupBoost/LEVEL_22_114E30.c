/* RAC5 role
 * Symbol: func_114E30
 * Name: AirRacePickupBoost::level_setup
 * Kind: recovered
 * Subsystem: Moby / Air race pickup boost
 * Confidence: high
 * Behavior: Prepares the shared data of the AirRacePickupBoost class when
 *   the level is set up. It empties the draw queue and stores 60 as the number
 *   of wave points, turns the 60 points of a table into angles and lengths,
 *   and builds a fixed offset matrix. It fills the setup words with the
 *   texture numbers of the level, creates the materials from three of them,
 *   looks up the pickup sound and presets the arguments of the boost effect.
 *   Last it allocates and clears one word for each object of the class.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of AirRacePickupBoost. The function at
 *   LEVEL_22:0x114B80 reads the angles, lengths and setup words of the same
 *   record, the function at LEVEL_22:0x113EF8 the queue, and the function at
 *   LEVEL_22:0x1151B0 the matrix, the sound and the materials. The source file
 *   name in D_00178998 is passed to the allocator with the line 953. What uses
 *   the list D_00166348 is not established here.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x116090
 */

/* LEVEL_22.REL:0x116090 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad000[0x68];
    int boost;
    char pad06C[0xB0];
    int wave;
    char pad120[0xBC];
    int glow;
    int trail;
} TextureIds;

typedef struct {
    int handle;
    unsigned int setup;
} Material;

typedef struct {
    void *items[32];
    int count;
    float angles[60];
    float lengths[60];
    unsigned int colors[60];
    float phase;
    unsigned int setup_a;
    unsigned int setup_b;
    int points;
    float offset[16];
    void *sound;
    int glow;
    unsigned int glow_setup;
    Material trail;
    Material boost;
} ClassData;

typedef struct {
    int owner;
    int count;
    int pad08;
    float alpha;
    float scale;
    float radius;
    int w18;
    const void *data;
} EffectArgs;

typedef struct {
    char pad00[0x30];
    int count;
} Class;

extern TextureIds D_001ED980;
extern ClassData D_002E7480;
extern EffectArgs D_002E7840;
extern Vec3 D_00175308;
extern float D_00166168[60];
extern float D_00166258[60];
extern struct {
    int *list;
} D_00166348;
extern const char D_001663F0[];
extern char D_00178998[];

extern void *func_100C58(unsigned int signature);
extern void func_0FCF78(int out, Vec3 *axis, float angle);
extern void func_1440B0(int *out, unsigned int setup);
extern int func_0E8100(unsigned int value);
extern void func_145FA0(int *out, unsigned int setup);
extern void *func_0EB508(int size, int pool, const char *file, int line);
extern void *memset(void *p, int c, unsigned int n);
extern float atan2f(float y, float x);
extern float sqrtf(float x);

void func_114E30(Class *cls)
{
    unsigned char i;

    D_002E7480.count = 0;
    D_002E7480.points = 60;
    D_002E7480.setup_a = (D_001ED980.wave << 16) | 0x500034D9;
    D_002E7480.setup_b = (D_001ED980.wave << 16) | 0x500034D9;
    D_002E7480.sound = func_100C58(0x9FEB3C54);
    func_0FCF78((int)D_002E7480.offset, &D_00175308, (0.026179941370010376f * STEP));
    for (i = 0; i < 60; i++) {
        float x = D_00166168[i];
        float y = D_00166258[i];

        D_002E7480.angles[i] = atan2f(y, x);
        D_002E7480.lengths[i] = sqrtf(y * y + x * x);
    }
    D_002E7480.phase = 0.0f;
    D_002E7840.count = 6;
    D_002E7840.alpha = 0.5f;
    D_002E7840.scale = 1.0f;
    D_002E7840.radius = 1.3f;
    D_002E7840.w18 = 0;
    D_002E7840.data = D_001663F0;
    D_002E7480.boost.setup = (D_001ED980.boost << 16) | 0x68003059;
    func_1440B0(&D_002E7480.boost.handle, D_002E7480.boost.setup);
    D_002E7480.glow_setup = (D_001ED980.glow << 16) | 0x68003059;
    D_002E7480.glow = func_0E8100(D_002E7480.glow_setup);
    D_002E7480.trail.setup = (D_001ED980.trail << 16) | 0x50003459;
    func_145FA0(&D_002E7480.trail.handle, D_002E7480.trail.setup);
    D_00166348.list = func_0EB508(cls->count * 4, 0, D_00178998, 953);
    memset(D_00166348.list, 0, cls->count * 4);
}
