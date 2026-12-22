/* RAC5 role
 * Symbol: func_06DE70
 * Name: TestBoxAgainstViewPlanes
 * Kind: descriptive
 * Subsystem: Rendering / Culling
 * Confidence: high
 * Behavior: Tests an axis-aligned box, given as minimum and maximum corners,
 *   against the four planes at offset 0x60 of the current view. For each plane
 *   it picks the corner farthest along the plane normal and the opposite one
 *   into D_001ED280. Returns 0 as soon as the far corner is behind a plane, 1
 *   when the opposite corner is behind any plane, and 2 when the box is in
 *   front of all four.
 * Evidence: The two signed distances use the plane's three components and
 *   its fourth value, and D_001A55F8 points to the structure that other bodies
 *   read at 0x60 to 0xB0 as four-float records. The names of the planes are
 *   not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x06DE70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x06DE70 */
typedef struct {
    float x, y, z, d;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[4];
} View;

extern View *D_001A55F8;
extern float D_001ED280[6];

int func_06DE70(float *box)
{
    View *v = D_001A55F8;
    int result = 2;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        const float *corner = D_001ED280;

        if (v->planes[i].x >= 0.0f) {
            D_001ED280[0] = box[3];
            D_001ED280[3] = box[0];
        } else {
            D_001ED280[0] = box[0];
            D_001ED280[3] = box[3];
        }
        if (v->planes[i].y >= 0.0f) {
            D_001ED280[1] = box[4];
            D_001ED280[4] = box[1];
        } else {
            D_001ED280[1] = box[1];
            D_001ED280[4] = box[4];
        }
        if (v->planes[i].z >= 0.0f) {
            D_001ED280[2] = box[5];
            D_001ED280[5] = box[2];
        } else {
            D_001ED280[2] = box[2];
            D_001ED280[5] = box[5];
        }
        if (v->planes[i].x * corner[0] + v->planes[i].y * corner[1] + v->planes[i].z * corner[2] + v->planes[i].d < 0.0f)
            return 0;
        if (v->planes[i].x * corner[3] + v->planes[i].y * corner[4] + v->planes[i].z * corner[5] + v->planes[i].d < 0.0f)
            result = 1;
    }
    return result;
}
