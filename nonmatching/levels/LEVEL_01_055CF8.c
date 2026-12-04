/*
 * USA LEVEL_01.REL candidate [0x055CF8, 0x055E80).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 388 / 392 bytes.
 * First differing word at +0xC.
 * Check the final helper's two variants and reconstruct the shared
 * adjustment layout before retrying the guard and FP scheduling.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Hit Hit;

typedef struct {
    char pad_00[0x102];
    short h102;
    char pad_104[0x30];
    int w134;
    char pad_138[0x30];
    int w168;
    char pad_16C[0x198];
    float f304, f308, f30C, f310;
} Obj;

extern const float D_0020E254;
extern const float D_0020E258;
extern const Vec4 D_00217E78;

extern int func_055730(float, float, float, Vec3 *, Vec3 *, Vec4 *, Hit *, int *);
extern int func_054C60(Obj *, int, int);

int func_055CF8(Obj *obj)
{
    unsigned char *state = (unsigned char *)obj;
    Vec4 *position = (Vec4 *)(state + 0x30);
    Vec3 *normal = (Vec3 *)(state + 0x2f4);
    Vec4 *adjustment;
    Vec4 contact;
    float dot;
    int result;
    int kind;

    if (obj->w168 != 2)
        return 0;
    result = func_055730(0.0f, 0.75f, 3.0f, (Vec3 *)position, normal,
                         &contact, 0, &kind);
    if (func_054C60(obj, result, kind) || result != 0)
        return 0;

    adjustment = (Vec4 *)(state + 0xc5c);
    position->x = contact.x;
    position->w = contact.w;
    position->y = contact.y;
    position->z = contact.z;
    *(int *)(state + 0xc6c) = 4;
    dot = normal->x * adjustment->x + normal->y * adjustment->y +
          normal->z * adjustment->z;
    if (dot <= D_0020E254)
        *(float *)(state + 0x144) = 0.23333799839019775f;
    else if (dot <= D_0020E258)
        *(float *)(state + 0x144) = 0.1000019907951355f;
    else
        *(float *)(state + 0x144) = 0.0f;

    adjustment->x = D_00217E78.x;
    adjustment->y = D_00217E78.y;
    adjustment->z = D_00217E78.z;
    adjustment->w = D_00217E78.w;
    return 1;
}
