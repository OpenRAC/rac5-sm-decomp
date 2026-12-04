/* USA LEVEL_01.REL, 0x06D420. Build a strip origin, basis and five
 * directions, and encode the first style. */
typedef struct {
    float x, y, z;
} StripPoint;

typedef struct {
    unsigned short rgba;
    unsigned short reserved;
    float y;
    float direction_scale;
} StripStyle;

typedef struct {
    StripPoint origin;
    StripPoint tangent;
    StripPoint bitangent;
    StripPoint directions[5];
    StripStyle styles[0];
} StripInput;

extern StripPoint D_00217E88;
extern float sqrtf(float);
extern float sinf(float);
extern float cosf(float);

static __inline__ void cross(StripPoint *out, const StripPoint *left,
                             const StripPoint *right)
{
    out->x = left->y * right->z - left->z * right->y;
    out->y = left->z * right->x - left->x * right->z;
    out->z = left->x * right->y - left->y * right->x;
}

void func_06D420(StripInput *out, const StripPoint *origin, const StripPoint *axis,
                 float y, float direction_scale, float alpha)
{
    StripPoint unit;
    float reciprocal;
    float square;
    unsigned int i;

    out->origin.x = origin->x;
    out->origin.y = origin->y;
    out->origin.z = origin->z;
    square = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
    reciprocal = 1.0f / sqrtf(square);
    unit.x = reciprocal * axis->x;
    unit.y = reciprocal * axis->y;
    unit.z = reciprocal * axis->z;

    cross(&out->bitangent, &D_00217E88, &unit);
    square = out->bitangent.x * out->bitangent.x
           + out->bitangent.y * out->bitangent.y
           + out->bitangent.z * out->bitangent.z;
    if (!(square < 0.0000002384185791015625f)) {
        reciprocal = 1.0f / sqrtf(square);
        out->bitangent.x *= reciprocal;
        out->bitangent.y *= reciprocal;
        out->bitangent.z *= reciprocal;
    }

    cross(&out->tangent, &unit, &out->bitangent);
    out->styles[0].direction_scale = direction_scale;
    out->styles[0].y = y;
    out->styles[0].rgba = ((unsigned int)(int)(alpha * 15.0f) << 12) | 0xFFF;
    for (i = 0; i < 5; ++i) {
        float angle = ((float)i / 5.0f) * 6.283185482025146484375f;
        float sine = sinf(angle);
        float cosine;

        out->directions[i].x = sine * out->tangent.x;
        out->directions[i].y = sine * out->tangent.y;
        out->directions[i].z = sine * out->tangent.z;
        cosine = cosf(angle);
        out->directions[i].x += cosine * out->bitangent.x;
        out->directions[i].y += cosine * out->bitangent.y;
        out->directions[i].z += cosine * out->bitangent.z;
    }
}

/* Local linked comparison at LEVEL_01: 888 of 872 bytes, 173 differing words, first at +0x8.
 * Recover the normalized vector lifetimes and the named sqrtf call sites.
 */
