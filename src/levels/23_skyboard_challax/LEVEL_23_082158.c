/* RAC5 role
 * Symbol: func_082158
 * Name: BuildBoneMatrix
 * Kind: descriptive
 * Subsystem: Animation / Bone matrices
 * Confidence: high
 * Behavior: Writes the matrix of one bone to the output. Builds it from the
 *   bone's component row, then combines it with the matrix of each parent bone
 *   up to the root, where the parent number is 0xFF.
 * Evidence: D_0020ECB0 holds one 0x30-byte component row per bone and
 *   func_0820A8 turns a row into a matrix. func_116480 multiplies two affine
 *   transforms. The skeleton is picked by D_001C968C from the animation at
 *   +0x18 of the instance, or from the one at +0x14 when that is null; the
 *   parent number is the byte at +0x44 of a 0x50-byte bone record.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x082158; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x082158 */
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
extern struct M30 D_0020ECB0[];
extern int D_001C968C;
extern void func_0820A8(void *dst, void *src);
extern void func_116480(void *dst, void *a, void *b);

static __inline__ struct Bone *BoneAt(struct Skel *sk, unsigned int i)
{
    return &sk->bones[i];
}

void func_082158(struct Inst *inst, void *out, int idx)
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
    sk = ((struct Skel **)*mm)[D_001C968C];
    func_0820A8(out, (char *)D_0020ECB0 + off);
    parent = BoneAt(sk, idx)->parent;
    while (parent != 0xFF) {
        func_0820A8(tmp, &D_0020ECB0[parent]);
        func_116480(out, out, tmp);
        parent = BoneAt(sk, parent)->parent;
    }
}
