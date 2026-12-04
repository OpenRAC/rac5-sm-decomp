/* USA LEVEL_07:0x173A10, 760-byte body.
 * pinned, gnu-ee-trial, -O2 -G0. 696 bytes, 165 differing words,
 * first difference +0x0. Named import sites are still shifted.
 * Reopen: Recover the collision result and position scratch layouts and the
 * byte-valued epsilon helper form.
 */
typedef struct {
    unsigned char padding00[0x3C];
    void *positionSource;
    unsigned char padding40[4];
    unsigned char adjustPosition;
} State;

typedef struct {
    unsigned char padding00[0x30];
    float position[3];
    unsigned char padding3C[0x18];
    State *state;
} Object;

typedef struct {
    unsigned char padding00[0xC];
    float baseHeight;
} Pool;

extern Pool D_00244FF8;
extern void *memset(void *area, int byte, unsigned int size);
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern float fabsf(float value);
extern void func_086FC0(void *source, float *position);
extern int func_030A18(State *state, float *position, int flags);
extern int func_020C30(float *distance, void *result, float *position,
                       int mask, int filter, float height);
extern unsigned char func_173D58(Object *object, int position);

int func_173A10(Object *object)
{
    State *state = object->state;
    unsigned int attempt = 0;
    float position[4];
    float originalX, originalZ, offsetX, offsetZ;
    float result[8];
    float distance, angle, radius;

    do {
        memset(position, 0, sizeof(position));
        position[3] = 1.0f;
        if (state->positionSource == 0) {
            angle = (float)rand() * 4.6566128730773926e-10f;
            angle = (angle + angle) * 3.1415927f;
            position[0] = cosf(angle);
            position[2] = sinf(angle);
            radius = ((float)rand() * 4.6566128730773926e-10f) * 5.0f + 5.0f;
            position[0] = position[0] * radius + object->position[0];
            position[2] = position[2] * radius;
            position[2] += object->position[2];
        } else {
            func_086FC0(state->positionSource, position);
        }

        position[1] = object->position[1];
        originalX = position[0];
        originalZ = position[2];
        func_030A18(state, position, 0);

        if (state->adjustPosition) {
            offsetX = originalX - position[0];
            if (!(fabsf(offsetX) <= 0.00001f)) {
                offsetZ = originalZ - position[2];
                if (!(fabsf(offsetZ) <= 0.00001f)) {
                    position[0] += offsetX * 0.4f;
                    position[2] += offsetZ * 0.4f;
                }
            }
        }

        position[1] = object->position[1] + 0.25f;
        distance = 100.0f;
        func_020C30(&distance, result, position, 0x28, 0,
                    position[1] - D_00244FF8.baseHeight);
        if (!(0.5f < distance) && func_173D58(object, (int)position))
            return 1;
        attempt++;
    } while (attempt < 10);

    memset(position, 0, sizeof(position));
    position[0] = object->position[0];
    position[3] = 1.0f;
    position[2] = object->position[2];
    func_030A18(state, position, 0);
    ((float *)state)[0] = position[0];
    ((float *)state)[1] = position[2];
    return 0;
}
