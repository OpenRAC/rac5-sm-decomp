/* Initializes the shared boost pickup resources and clears one word per
   record from the registration context. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x68];
    unsigned int asset68;
    char pad6C[0xB0];
    unsigned int asset11C;
    char pad120[0xBC];
    unsigned int asset1DC;
    unsigned int asset1E0;
} AssetIds;

typedef struct {
    char pad00[0x80];
    int state;
    float angle[60];
    float length[60];
    char pad264[0xF0];
    int index;
    unsigned int sound358;
    unsigned int sound35C;
    unsigned int count;
    char sound_state[0x40];
    int sound_handle;
    int effect;
    unsigned int effect_id;
    int material;
    unsigned int material_id;
    int secondary_material;
    unsigned int secondary_id;
} PickupResources;

typedef struct {
    char pad00[4];
    int count;
    char pad08[4];
    float alpha;
    float scale;
    float radius;
    float phase;
    const void *data;
} PickupEffect;

typedef struct {
    char pad00[0x30];
    unsigned int count;
} PickupContext;

extern AssetIds D_001ED980;
extern PickupResources D_002E7480;
extern PickupEffect D_002E7840;
extern const Vec3 D_00175308;
extern const float D_00166168[60];
extern const float D_00166258[60];
extern const char D_001663F0[];
extern char D_00178998[];
extern void *D_00166348;

extern int func_100C58(unsigned int);
extern void func_0FCF78(int, const Vec3 *, float);
extern void func_1440B0(int *, unsigned int);
extern int func_0E8100(unsigned int);
extern void func_145FA0(int *, unsigned int);
extern void *func_0EB508(unsigned int, int, char *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern float atan2f(float, float);
extern float sqrtf(float);

void func_114E30(PickupContext *context)
{
    PickupResources *resources = &D_002E7480;
    PickupEffect *effect = &D_002E7840;
    unsigned int id = (D_001ED980.asset11C << 16) | 0x500034D9u;
    unsigned char i;

    resources->state = 0;
    resources->count = 60;
    resources->sound35C = id;
    resources->sound358 = id;
    resources->sound_handle = func_100C58(0x9FEB3C54u);
    func_0FCF78((int)resources->sound_state, &D_00175308, 0.026179941370010376f);

    for (i = 0; i < 60; i++) {
        float y = D_00166168[i];
        float x = D_00166258[i];

        resources->angle[i] = atan2f(y, x);
        resources->length[i] = sqrtf(y * y + x * x);
    }

    effect->alpha = 0.5f;
    effect->scale = 1.0f;
    effect->radius = 1.3f;
    effect->data = D_001663F0;
    effect->count = 6;
    resources->index = 0;
    effect->phase = 0.0f;
    resources->secondary_id = (D_001ED980.asset68 << 16) | 0x68003059u;
    func_1440B0(&resources->secondary_material, resources->secondary_id);

    resources->effect_id = (D_001ED980.asset1DC << 16) | 0x68003059u;
    resources->effect = func_0E8100(resources->effect_id);
    resources->material_id = (D_001ED980.asset1E0 << 16) | 0x50003459u;
    func_145FA0(&resources->material, resources->material_id);

    D_00166348 = func_0EB508(
        context->count * sizeof(int), 0, D_00178998, 953);
    memset(D_00166348, 0, context->count * sizeof(int));
}

/* USA LEVEL_22 links 600 of 600 bytes with gnu-ee-trial-divpad.
   97 differing words, first at +0x8.
   Recover the base-address lifetime across the two coordinate-table loads and
   verify the distinct packed operands for the LEVEL_23 placement. */
