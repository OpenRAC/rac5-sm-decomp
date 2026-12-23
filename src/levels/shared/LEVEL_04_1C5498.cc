/* RAC5 role
 * Symbol: func_1C5498
 * Name: SetForwardAxis
 * Kind: descriptive
 * Subsystem: Vector math / Basis
 * Confidence: high
 * Behavior: Gives a basis a new forward axis. When all three components are
 *   within 0.00001 of the current forward axis nothing changes. Otherwise the
 *   new axis is stored and the right axis is recomputed as the cross product
 *   of the up axis and the new forward axis.
 * Evidence: The three axes are 16 bytes apart at +0x00, +0x10 and +0x20 as
 *   in the first rows of a matrix. The up axis is not made orthogonal again
 *   and nothing is normalized. Which object owns the basis is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C5498, LEVEL_08.REL + 0x1EE618,
 *   LEVEL_24.REL + 0x1940C0; 3 complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x1C5498 */
// LEVEL_04:0x1C5498 -- turns a basis to a new forward axis when it differs from the current one.
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Basis {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
};

inline bool Near(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

inline bool Same(const Vec3 &a, const Vec3 &b)
{
    return Near(a.x, b.x) && Near(a.y, b.y) && Near(a.z, b.z);
}

inline void Copy(Vec3 &out, const Vec3 &v)
{
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

inline void Cross(Vec3 &out, const Vec3 &a, const Vec3 &b)
{
    out.x = a.y * b.z - a.z * b.y;
    out.y = a.z * b.x - a.x * b.z;
    out.z = a.x * b.y - a.y * b.x;
}

extern "C" void func_1C5498(Basis *basis, const Vec3 *forward)
{
    if (!Same(basis->forward, *forward)) {
        Copy(basis->forward, *forward);
        Cross(basis->right, basis->up, basis->forward);
    }
}
