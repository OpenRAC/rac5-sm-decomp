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
