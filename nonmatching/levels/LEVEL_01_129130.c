/* USA LEVEL_01.REL at 0x129130. Retained C candidate.
 * Pinned link: 488 of 408 bytes, 119 differing words, first at +0x8.
 * Reopen when this check is possible. Recover per-row lifetimes for the in-place call and resolve the separate trailing region.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_129130(Vec3 out[3], const Vec3 in[3], float x, float y,
                 float z, float sine, float cosine)
{
    float t = 1.0f - cosine;
    float tx = t * x;
    float ty = t * y;
    float tz = t * z;
    float sx = sine * x;
    float sy = sine * y;
    float sz = sine * z;
    float xx = tx * x + cosine;
    float yy = ty * y + cosine;
    float zz = tz * z + cosine;
    float xy = tx * y;
    float yz = ty * z;
    float xz = tx * z;
    Vec3 a = in[0];
    Vec3 b = in[1];
    Vec3 c = in[2];

    out[0].y = (a.x * (xy + sz) + a.y * yy) + a.z * (yz - sx);
    out[1].y = (b.x * (xy + sz) + b.y * yy) + b.z * (yz - sx);
    out[0].x = (a.x * xx + a.y * (xy - sz)) + a.z * (xz + sy);
    out[0].z = (a.x * (xz - sy) + a.y * (yz + sx)) + a.z * zz;
    out[1].x = (b.x * xx + b.y * (xy - sz)) + b.z * (xz + sy);
    out[1].z = (b.x * (xz - sy) + b.y * (yz + sx)) + b.z * zz;
    out[2].x = (c.x * xx + c.y * (xy - sz)) + c.z * (xz + sy);
    out[2].y = (c.x * (xy + sz) + c.y * yy) + c.z * (yz - sx);
    out[2].z = (c.x * (xz - sy) + c.y * (yz + sx)) + c.z * zz;
}
