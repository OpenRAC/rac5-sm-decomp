/* RAC5 role
 * Symbol: func_020250
 * Name: GatherSphereContacts
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Runs the sphere query of func_020020 into six contact slots and
 *   copies the useful ones to the output list, which it returns the length of.
 *   Unused slots and slots with almost no depth are skipped. A contact is
 *   dropped when the list already holds one with a similar direction and a
 *   smaller fourth component; otherwise it replaces every listed contact with
 *   a similar direction.
 * Evidence: Each slot's fourth component is preset to 1e30 and tested
 *   afterwards, the similarity test is a positive dot product of the first
 *   three components, and removed entries are filled with the last list entry.
 *   Whether the fourth component is a depth or a distance is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x020250; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x020250 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern char D_001CDEC0[];
extern void func_020020(Vec4 *contacts, void *handler, float *pos, int a, int b, int c, float radius);

static __inline__ float Dot3(Vec4 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void ClearContacts(Vec4 *p, Vec4 *end)
{
    for (; p != end; p++) {
        p->w = 1e30f;
    }
}

int func_020250(Vec4 *out, float *pos, int a, int b, int c, float radius)
{
    Vec4 contacts[6];
    Vec4 *cur;
    Vec4 *p;
    Vec4 *q;
    Vec4 *end;
    int covered;

    ClearContacts(contacts, contacts + 6);
    func_020020(contacts, D_001CDEC0, pos, a, b, c, radius);
    cur = out;
    end = contacts + 6;
    for (p = contacts; p != end; p++) {
        if (p->w == 1e30f || p->w < 2.384185791015625e-07f) {
            continue;
        }
        covered = 0;
        q = out;
        goto check;
        do {
            q++;
check:
            if (q == cur) {
                goto checked;
            }
        } while (!(Dot3(p, q) > 2.384185791015625e-07f && q->w < p->w));
        covered = 1;
checked:
        if (covered) {
            continue;
        }
        for (q = out; q != cur;) {
            if (Dot3(p, q) > 2.384185791015625e-07f) {
                cur--;
                *q = *cur;
            } else {
                q++;
            }
        }
        *cur = *p;
        cur++;
    }
    return cur - out;
}
