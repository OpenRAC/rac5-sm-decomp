/* USA LEVEL_01.REL:0x08C320, 252-byte body. Exact with gnu-ee-trial-divpad-blockmove, flags -fexceptions.
 * The element offset is computed into a local between the two table reads, which fixes the entry scheduling tie.
 */
/* LEVEL_01:0x08C320 -- builds a bone's world matrix by walking its parent chain. */
struct Bone {
    char pad[0x44];
    unsigned char parent;
    char pad45[0xB];
};
struct Skel {
    char pad[8];
    struct Bone *bones;
};
struct Mdl {
    struct Skel **set;
};
struct Inst {
    char pad[0x14];
    struct Mdl **m14;
    struct Mdl **m18;
};
struct M30 {
    char b[0x30];
};
extern struct M30 D_0023D830[];
extern int D_001F628C;
extern void func_08C270(void *dst, void *src);
extern void func_1257D0(void *dst, void *a, void *b);

static __inline__ struct Bone *BoneAt(struct Skel *sk, unsigned int i)
{
    return &sk->bones[i];
}

void func_08C320(struct Inst *inst, void *out, int idx)
{
    struct Skel *sk;
    int off;
    struct Mdl **mm;
    unsigned parent;
    float tmp[16];

    mm = inst->m18;
    if (mm == 0) {
        mm = inst->m14;
    }
    off = idx * 0x30;
    sk = ((struct Skel **)*mm)[D_001F628C];
    func_08C270(out, (char *)D_0023D830 + off);
    parent = BoneAt(sk, idx)->parent;
    while (parent != 0xFF) {
        func_08C270(tmp, &D_0023D830[parent]);
        func_1257D0(out, out, tmp);
        parent = BoneAt(sk, parent)->parent;
    }
}
