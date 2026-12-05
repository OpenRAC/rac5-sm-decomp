extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern float fabsf(float);
extern void qsort(void *base, unsigned int nmemb, unsigned int size, int (*compar)(const void *, const void *));

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct OutPos {
    float x;
    float z;
} OutPos;

typedef struct Obj167F58 {
    unsigned char *linked;
    OutPos *p04;
} Obj167F58;

extern int func_16E138(const void *a, const void *b);
extern int func_0346E8(void *p04, void *pos);
extern unsigned char func_033F80(unsigned char *p04, float *pos, int frame, int zero);

static __inline__ float WrapAngle(float a)
{
    float r = fmodf(a, 6.2831854820251465f);
    if (r < -3.1415927410125732f) {
        r += 6.2831854820251465f;
    } else if (r >= 3.1415927410125732f) {
        r -= 6.2831854820251465f;
    }
    return r;
}

int func_16D728(Obj167F58 *o, float *angles, unsigned int count, unsigned int selfIdx, Vec3 *center, float radius)
{
    float cand[16];
    float used[8];
    /* The placement helpers use X and Z. Their copy still spans four words. */
    float testPos[4];
    float selfAng = angles[selfIdx];
    unsigned int numUsed = 0;
    unsigned int numCand;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; i++) {
        if (i != selfIdx) {
            float diff = angles[i] - selfAng;
            cand[numUsed * 2] = WrapAngle(diff + 0.5235987901687622f);
            cand[numUsed * 2 + 1] = WrapAngle(diff - 0.5235987901687622f);
            used[numUsed] = WrapAngle(diff);
            numUsed++;
        }
    }

    numCand = numUsed * 2;
    qsort(cand, numCand, 4, func_16E138);

    for (j = 0; j < numCand; j++) {
        int ok = 1;
        unsigned int k;

        for (k = 0; k < numUsed; k++) {
            if (fabsf(used[k] - cand[j]) < 0.5235987901687622f) {
                ok = 0;
                break;
            }
        }

        if (ok != 0) {
            float ang = cand[j] + selfAng;
            testPos[0] = center->x + radius * cosf(ang);
            testPos[1] = center->y;
            testPos[2] = center->z + radius * sinf(ang);
            if (func_0346E8(o->p04, testPos) != 0) {
                angles[selfIdx] = ang;
                func_033F80((unsigned char *)o->p04, testPos, (int)(o->linked + 0x30), 0);
                return 1;
            }
        }
    }

    return 0;
}
