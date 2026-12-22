/* RAC5 role
 * Symbol: func_0F1888
 * Name: AddOrientedEffectRecord
 * Kind: descriptive
 * Subsystem: Effects / Draw requests
 * Confidence: medium
 * Behavior: Builds a draw request from the kind, texture number, a value and
 *   a flag, and sets bit 0 of its flags byte. When the request resolves to a
 *   handle it adds one record with three vectors, a color, a width, a start
 *   and end value and an angle to that handle's block. When no handle is
 *   available it does nothing.
 * Evidence: func_0F1608 packs the request word from a clamped kind and a
 *   texture table, func_09D330 returns -1 on failure, and func_0F16C8 writes
 *   the vectors, the color and the sine and cosine of the angle into a new
 *   record. The meaning of the start and end values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0F1888; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0F1888 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int word;
    unsigned int pad_04;
    unsigned char pad_08[2];
    unsigned char flags;
    unsigned char pad_0B[5];
} Request;

extern void func_0F1608(Request *request, int kind, int texture, int x, int flag);
extern int func_09D330(Request *request);
extern void func_0F16C8(int handle, Vec3 *a, Vec3 *b, float width, unsigned int color, float end, float start,
                        float angle, Vec3 *c);

void func_0F1888(int kind, Vec3 *a, Vec3 *b, float width, unsigned int color, float end, float start, float angle,
                 int texture, Vec3 *c, int x, int flag)
{
    Request request;
    int handle;

    func_0F1608(&request, kind, texture, x, flag);
    request.flags |= 1;
    handle = func_09D330(&request);
    if (handle != -1)
        func_0F16C8(handle, a, b, width, color, end, start, angle, c);
}
