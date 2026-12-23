/* RAC5 role
 * Symbol: func_0FD140
 * Name: EvaluateShakeOffset
 * Kind: inferred
 * Subsystem: Animation / Shake effect
 * Confidence: medium
 * Behavior: Evaluates one queued shake. It turns four rotating pairs by one
 *   step, sums their second members in two groups, steps a damped oscillator,
 *   and writes a rotation about the third axis and an offset along the first
 *   two axes, all scaled by the given weight.
 * Evidence: Several accepted object updates of this level queue this
 *   function together with a preset of their class. The four pairs are
 *   advanced by a rotation, so their members are sine waves, and the last two
 *   values of the entry behave as a damped spring. That the result shakes an
 *   object is inferred from this shape.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FD140, LEVEL_21.REL + 0x0FD140; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FD140 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float real;
    float imaginary;
    float cosine;
    float sine;
} Term;

typedef struct {
    char pad00[0x40];
    float kick;
    float sine;
    float cosine;
    float lift;
} Preset;

typedef struct {
    const Preset *preset;
    Term terms[4];
    float x;
    float y;
} Entry;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 position;
} Transform;

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Rotate(Term *term)
{
    float real = term->real;
    float imaginary = term->imaginary;
    float cosine = term->cosine;
    float sine = term->sine;

    term->real = cosine * real - sine * imaginary;
    term->imaginary = cosine * imaginary + sine * real;
}

static __inline__ float Sum(const Term *term, const Term *end)
{
    float sum = term->imaginary;

    for (term++; term != end; term++) {
        sum += term->imaginary;
    }
    return sum;
}

static __inline__ void Step(Entry *entry, const Preset *preset)
{
    float sine = preset->sine;
    float cosine = preset->cosine;
    float y = (entry->y + entry->x * sine) * cosine;
    float x = y + entry->x * cosine;

    entry->x = x;
    entry->y = y - x * sine;
}

void func_0FD140(Transform *out, Entry *entry, float weight)
{
    const Preset *preset = entry->preset;
    Term *term;
    Term *end;
    float angle;
    float rise;
    float cosine;
    float sine;
    float drop;

    for (term = entry->terms; term != entry->terms + 4; term++) {
        Rotate(term);
    }
    term = entry->terms;
    end = entry->terms + 2;
    angle = term->imaginary;
    for (term++; term != end; term++) {
        angle += term->imaginary;
    }
    angle *= weight;
    rise = Sum(entry->terms + 2, entry->terms + 4);
    cosine = 1.0f / Sqrt(angle * angle + 1.0f);
    sine = angle * cosine;
    drop = cosine - 1.0f;
    Set(&out->up, sine, cosine, 0.0f);
    Set(&out->right, cosine, -out->up.x, 0.0f);
    Set(&out->front, 0.0f, 0.0f, 1.0f);
    entry->y += preset->kick * sine;
    Step(entry, preset);
    Set(&out->position, weight * entry->x, weight * (rise + drop * preset->lift), 0.0f);
}
