/* RAC5 role
 * Symbol: GenerateNewPube__FP4PUBEUiUif
 * Name: GenerateNewPube
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Builds a random strand of points. It limits the length to 35,
 *   raises it to the next multiple of four, stores it with the given float
 *   value, and picks a random start point and heading. Each further point lies
 *   three units along the heading, which turns sharply every time the point
 *   index is a multiple of the kink argument and drifts slightly otherwise.
 *   Unused points are placed at 255, 208, 0.
 * Evidence: The boot symbol table names this address, and JigglePube uses
 *   the same record with a point count and 40 points. All random values come
 *   from rand. How the float value is used is not established here.
 * Scope: SCUS_976.15, BOOT 0x01E80478, one placement
 */

/* USA boot 0x01E80478, 692 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned int count;
    float speed;
    char pad[8];
    VEC3 pts[40];
} PUBE;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);

void GenerateNewPube__FP4PUBEUiUif(PUBE *p, unsigned int kink, unsigned int len, float f)
{
    unsigned int x, y;
    unsigned int i;
    unsigned int j;
    float angle;

    if (len > 35)
        len = 35;
    len = len + 4 - len % 4;
    p->count = len;
    p->speed = f;
    x = rand() % 480 + 16;
    y = rand() % 384 + 16;
    angle = (float)(rand() % 628) / 100.0f;
    p->pts[0].x = x;
    p->pts[0].y = y;
    for (i = 1; i < len; i++) {
        if (i % kink == 0)
            angle += (float)(rand() % 628) / 400.0f;
        else
            angle += (float)(rand() % 628) / 10000.0f - 0.0628f;
        p->pts[i].x = (short)(p->pts[i - 1].x + cosf(angle) * 3.0f);
        p->pts[i].y = (short)(p->pts[i - 1].y + sinf(angle) * 3.0f);
    }
    for (j = len; j < 40; j++) {
        p->pts[j].x = 255.0f;
        p->pts[j].y = 208.0f;
        p->pts[j].z = 0.0f;
    }
}
