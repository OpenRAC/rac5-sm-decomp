/* RAC5 role
 * Symbol: func_1DF9B8
 * Name: PrepareGradientKeySlopes
 * Kind: descriptive
 * Subsystem: Effects / Key curves
 * Confidence: high
 * Behavior: Prepares a key curve for evaluation. It stores the two header
 *   ranges scaled by 2 to the power -31, forces the key times to increase
 *   within 0 to 1, records each key's next time (a very large value for the
 *   last key), and stores the slope of the value and of the four packed color
 *   channels per unit of time. The end key for the slope is the first one at
 *   least one minimum step later; slopes stay zero when the interval is too
 *   short.
 * Evidence: Each 36-byte key is clamped against the previous time and 1.0,
 *   its color word is split into four bytes, and the differences are
 *   multiplied by the inverse of the time interval. The 2 to the power -31
 *   factor fits scaling an integer random number, but its reader was not
 *   checked.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1DF9B8, LEVEL_02.REL + 0x1F4650,
 *   LEVEL_03.REL + 0x1F4788 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1DF9B8 */
typedef struct Key {
    float time;
    unsigned int color;
    float value;
    float next_time;
    float value_slope;
    float color_slope[4];
} Key;

typedef struct Curve {
    float start_min;
    float start_max;
    float range_min;
    float range_max;
    Key *keys;
    int count;
    float start_step;
    float range_step;
} Curve;

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ float ClampTo(const float *v, const float *lo, float hi)
{
    return *Clamp(v, lo, &hi);
}

static __inline__ void SetFloat(float *dst, float v)
{
    *dst = v;
}

#define CH0(k) ((float)((k)->color & 0xFF))
#define CH1(k) ((float)(((k)->color >> 8) & 0xFF))
#define CH2(k) ((float)(((k)->color >> 16) & 0xFF))
#define CH3(k) ((float)(((k)->color >> 24) & 0xFF))

void func_1DF9B8(Curve *h)
{
    float last_time;
    float min_step;
    float time;
    float d;
    float inv;
    int i;
    int n;
    Key *e;
    Key *q;
    Key *end;

    h->start_step = (h->start_max - h->start_min) * 4.656612873077393e-10f;
    h->range_step = (h->range_max - h->range_min) * 4.656612873077393e-10f;
    min_step = 1.0f / *Min(&h->start_max, &h->start_min);
    last_time = 0.0f;
    n = h->count;
    end = h->keys + n;
    for (i = 0; i < n; i++) {
        e = &h->keys[i];
        time = ClampTo(&e->time, &last_time, 1.0f);
        last_time = time;
        SetFloat(&e->time, time);
        e->value_slope = 0;
        e->color_slope[0] = 0;
        e->color_slope[1] = 0;
        e->color_slope[2] = 0;
        e->color_slope[3] = 0;
        if (i == n - 1) {
            e->next_time = 1.0000000150474662e+30f;
        } else {
            e->next_time = ClampTo(&e[1].time, &e->time, 1.0f);
            for (q = e + 1; q < end - 1; q++) {
                if (min_step <= ClampTo(&q->time, &e->time, 1.0f) - time)
                    break;
            }
            d = ClampTo(&q->time, &e->time, 1.0f) - time;
            if (d > 0.00048828125f) {
                inv = 1.0f / d;
                e->value_slope = (q->value - e->value) * inv;
                e->color_slope[0] = (CH0(q) - CH0(e)) * inv;
                e->color_slope[1] = (CH1(q) - CH1(e)) * inv;
                e->color_slope[2] = (CH2(q) - CH2(e)) * inv;
                e->color_slope[3] = (CH3(q) - CH3(e)) * inv;
            }
        }
    }
}
