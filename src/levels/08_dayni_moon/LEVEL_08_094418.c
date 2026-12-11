/* USA LEVEL_08.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_08C320.c
   (LEVEL_01.REL 0x08C320, matched in PR #475), placed at 0x094418. Calls and data
   use this module's local addresses. */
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
extern struct M30 D_0028CAB0[];
extern int D_0023F14C;
extern void func_094368(void *dst, void *src);
extern void func_136A60(void *dst, void *a, void *b);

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
    sk = ((struct Skel **)*mm)[D_0023F14C];
    func_094368(out, (char *)D_0028CAB0 + off);
    parent = BoneAt(sk, idx)->parent;
    while (parent != 0xFF) {
        func_094368(tmp, &D_0028CAB0[parent]);
        func_136A60(out, out, tmp);
        parent = BoneAt(sk, parent)->parent;
    }
}
