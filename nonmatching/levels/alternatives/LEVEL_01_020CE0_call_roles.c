/* USA LEVEL_01.REL:0x020CE0, 208 bytes, pinned GNU EE and GNU assembler.
 * The representative links exactly. The other 19 placements differ by four
 * relocation words starting at +0x04. Accepted controls establish the mesh
 * pointer's role. Reopen with independent controls for the two local calls.
 */

typedef struct CollisionMesh CollisionMesh;

typedef struct {
    float normal[3];
    unsigned int surface;
    const void *object;
    int hit_kind;
} Contact;

extern CollisionMesh *D_00206D9C;

extern int func_1161A0(float distance, float *hit_distance, float *normal,
                       unsigned int *surface, const float *origin, const float *direction,
                       const CollisionMesh *mesh, unsigned int reject_flags);
extern int func_020DB0(float distance, float *output, Contact *contact,
                      const float *origin, const float *direction,
                      unsigned int filter_mask, unsigned int filter_value,
                      unsigned int reject_flags);

int func_020CE0(float distance, float *output, Contact *contact,
               const float *origin, const float *direction,
               unsigned int filter_mask, unsigned int filter_value,
               unsigned int reject_flags)
{
    int hit = 0;
    int more;

    if (func_1161A0(distance, &distance, contact->normal, &contact->surface,
                    origin, direction, D_00206D9C, reject_flags)) {
        hit = 1;
        contact->hit_kind = hit;
    }
    more = func_020DB0(distance, output, contact, origin, direction,
                     filter_mask, filter_value, reject_flags) != 0;
    return more | hit;
}
