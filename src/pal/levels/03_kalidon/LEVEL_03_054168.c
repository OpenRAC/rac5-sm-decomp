/* RAC5 role
 * Symbol: func_055CF8
 * Name: SnapToGround
 * Kind: descriptive
 * Subsystem: Player / Ground
 * Confidence: high
 * Behavior: In movement state 2, test for ground and move to an accepted contact. Choose
 *   a landing value of about 0.23334, 0.100002 or zero and reset the adjustment vector.
 * Evidence: func_053BA0 supplies the contact and func_0530D0 can reject it. The normal
 *   dotted with the adjustment selects between the two thresholds. Only a snap returns
 *   one.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0542F0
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

extern const float D_00227154;
extern const float D_00227158;
extern Vec4 D_00230D78;

extern int func_053BA0(float, float, float, Vec3 *, Vec3 *, Vec4 *, Hit *, int *);
extern int func_0530D0(Obj *, int, int);

int func_055CF8(Obj *obj)
{
    unsigned char *state = (unsigned char *)obj;
    Vec4 *position;
    Vec3 *normal;
    Vec4 *adjustment;
    Vec4 *reset;
    Vec4 contact;
    float dot;
    int result;
    int kind;

    if (obj->w168 != 2)
        return 0;
    position = (Vec4 *)(state + 0x30);
    normal = (Vec3 *)(state + 0x2f4);
    result = func_053BA0(0.0f, 0.75f, 3.0f, (Vec3 *)position, normal,
                         &contact, 0, &kind);
    if (!func_0530D0(obj, result, kind) && result == 0) {

        adjustment = (Vec4 *)(state + 0xc5c);
        position->x = contact.x;
        position->y = contact.y;
        position->z = contact.z;
        position->w = contact.w;
        *(int *)(state + 0xc6c) = 4;
        dot = normal->x * adjustment->x + normal->y * adjustment->y +
              normal->z * adjustment->z;
        if (dot <= D_00227154)
            *(float *)(state + 0x144) = 0.23333797f;
        else if (dot <= D_00227158)
            *(float *)(state + 0x144) = 0.1000019907951355f;
        else
            *(float *)(state + 0x144) = 0.0f;

        reset = (Vec4 *)(state + 0xc5c);
        reset->x = D_00230D78.x;
        reset->y = D_00230D78.y;
        reset->z = D_00230D78.z;
        reset->w = D_00230D78.w;
        return 1;
    }
    return 0;
}
