struct Ref {
    char pad[6];
    unsigned char b6;
};

struct Ent {
    char pad[0x28];
    unsigned char b28;
};

struct Obj {
    char pad0[0x30];
    float fx;
    float fy;
    float fz;
    char pad1[9];
    unsigned char b45;
    char pad2[14];
    struct Ref *r54;
    struct Ent *r58;
};


static __inline__ float DistSq(float *a, float *b)
{
    float dx;
    float dy;
    float dz;

    dx = a[0] - b[0];
    dy = a[1] - b[1];
    dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int Result(int same, int near)
{
    if (same) {
        if (near)
            return 1;
    } else if (near == 0) {
        return 1;
    }
    return 0;
}
