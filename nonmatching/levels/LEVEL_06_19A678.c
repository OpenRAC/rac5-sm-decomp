/* USA LEVEL_06 0x19A678, 556 bytes. GNU EE divpad emits 504 bytes and
 * first differs at +0x00 in its frame size. The named math calls move with
 * the shorter code. Revisit the vector setup and loop-invariant float lifetimes
 * when a source form or qualified compiler control accounts for the saved FPRs. */
typedef struct RenderContext RenderContext;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object {
    char pad00[0x20];
    Vec3 velocity;
    char pad2C[4];
    Vec3 position;
} Object;

extern unsigned int D_001F7BC4;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float radicand);
extern void func_094020(RenderContext *, Vec3 *, unsigned int, unsigned int, int,
                        float, float, float, float, float, float, float, float);

void func_19A678(RenderContext *context, Object *object)
{
    Vec3 position;
    unsigned int i;

    position.x = object->position.x + object->velocity.x * 0.2f;
    position.y = object->position.y + object->velocity.y * 0.2f;
    position.z = object->position.z + object->velocity.z * 0.2f;
    for (i = 0; i < 3; ++i) {
        float width = (float)rand() * 4.656612873077393e-10f * 0.25f + 0.5f;
        float height = (float)rand() * 4.656612873077393e-10f * 0.3f + 0.2f;
        float angle = (float)rand() * 4.656612873077393e-10f * 6.2831855f + -3.1415927f;
        float cosine = cosf(angle);
        float sine = sqrtf(1.0f - cosine * cosine);

        if (angle < 0.0f) {
            sine = -sine;
        }
        func_094020(context, &position, D_001F7BC4, 0xffffffffu, 0,
                    width, height, cosine, sine, 0.5f, 1.0f, 0.0f, 1.0f);
    }
}
