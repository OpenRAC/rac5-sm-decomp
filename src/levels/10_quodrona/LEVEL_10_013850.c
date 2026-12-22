/* RAC5 role
 * Symbol: func_013850
 * Name: SteerDirectionTowardTarget
 * Kind: descriptive
 * Subsystem: Vector math / Steering
 * Confidence: high
 * Behavior: Moves a 2D direction toward a target direction with one damped
 *   spring per axis. The settings give stiffness, damping and a speed limit;
 *   the number of spring steps is the frame time in 60 Hz frames, at most two.
 *   When the target points away from the current direction, the sideways part
 *   of the target is used instead, or the perpendicular when that part is too
 *   small. The direction is renormalized at the end and the velocity pair is
 *   updated in place.
 * Evidence: The code computes the dot product, the perpendicular fallback,
 *   the clamped velocity and the final division by sqrtf; D_001F829C is scaled
 *   by 59.998802 to get the frame count. The only caller passes the x and z
 *   parts of an object's direction. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x013850; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x013850 */
typedef struct V2 { float x, y; } V2;
typedef struct Lim { float a, b, lim; } Lim;

extern float sqrtf(float x);
extern float D_001F829C;

static inline float Dot(const V2 *a, const V2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline unsigned char Norm(V2 *w)
{
    float len2;
    float inv;

    len2 = Dot(w, w);
    if (len2 < 2.3841858e-7f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    w->x = inv * w->x;
    w->y = inv * w->y;
    return 1;
}

static inline void Axis(float *a, float *b, float tv, const Lim *D)
{
    int n;
    int two;
    int cnt;
    int i;
    float v;
    float k0 = D->a;
    float k1 = D->b;
    float lim = D->lim;

    n = (int)(D_001F829C * 59.998802f);
    two = 2;
    cnt = *Min(&n, &two);
    for (i = 0; i < cnt; i++) {
        v = (tv - *a) * k0 - *b * k1;
        *b = v;
        if (lim < v)
            *b = lim;
        else if (v < -lim)
            *b = -lim;
        *a = *a + *b;
    }
}

static inline void Slide(V2 *A, V2 *B, const V2 *T, const Lim *D)
{
    Axis(&A->x, &B->x, T->x, D);
    Axis(&A->y, &B->y, T->y, D);
}

void func_013850(V2 *A, V2 *B, const V2 *C, const Lim *D)
{
    float dot;
    float inv;
    V2 w;

    dot = Dot(A, C);
    if (dot < 0.0f) {
        dot = -dot;
        w.x = C->x + A->x * dot;
        w.y = C->y + A->y * dot;
        if (!Norm(&w)) {
            w.x = -A->y;
            w.y = A->x;
        }
        Slide(A, B, &w, D);
    } else {
        Slide(A, B, C, D);
    }
    inv = 1.0f / sqrtf(Dot(A, A));
    A->x = inv * A->x;
    A->y = inv * A->y;
}
