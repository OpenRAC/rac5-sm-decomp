/* RAC5 role
 * Symbol: func_0149C8
 * Name: StepAlongLoop
 * Kind: descriptive
 * Subsystem: Moby / Path following
 * Confidence: high
 * Behavior: Moves a position along a closed list of points by one step of
 *   the given length, forward or backward. It reports the progress as a
 *   fraction of the list when asked, moves on to the next segment and snaps to
 *   its point when the distance from the start of the segment exceeds its
 *   length, and can return the unit direction of the step. It returns 1 when
 *   the current point is the last one in the travel direction.
 * Evidence: The record holds the point array at +0x04 and a halfword count
 *   at +0x14; the index byte wraps at both ends of the count. Its caller
 *   scales the step and then moves a second point toward the returned
 *   position.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0149C8, LEVEL_02.REL + 0x015590,
 *   LEVEL_03.REL + 0x0148C8 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0149C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ Vec4 *GetNext(Path *path, int i)
{
    int next = i + 1;
    Vec4 *points = path->points;

    if (next < path->count) {
        points += next;
    }
    return points;
}

static __inline__ Vec4 *GetPrevious(Path *path, int i)
{
    int next = i - 1;
    Vec4 *points = path->points;

    if (next >= 0) {
        points += next;
    } else {
        int last = path->count - 1;

        points += last;
    }
    return points;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float sq = LengthSq(v);
    float scale;

    if (sq < 2.3841858e-07f) {
        return;
    }
    scale = length / sqrtf(sq);
    Set(v, v->x * scale, v->y * scale, v->z * scale);
}

static __inline__ void Normalize(Vec3 *d, Vec3 *v)
{
    float sq = LengthSq(v);
    float scale;

    if (sq < 2.3841858e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(sq);
    Set(d, scale * v->x, scale * v->y, scale * v->z);
}

int func_0149C8(Vec3 *pos, Path *path, unsigned char *index, int forward, Vec3 *direction, float *progress, float speed)
{
    Vec3 offset;
    Vec3 step;
    Vec3 move;
    Vec3 *from;
    Vec3 *to;
    float total;
    float done;
    float part;

    if (forward) {
        to = (Vec3 *)GetNext(path, *index);
    } else {
        to = (Vec3 *)GetPrevious(path, *index);
    }
    from = (Vec3 *)&path->points[*index];
    Subtract(&step, to, from);
    total = LengthSq(&step);
    Subtract(&offset, from, pos);
    done = LengthSq(&offset);
    if (progress != 0) {
        *progress = (float)*index;
        part = sqrtf(done / total);
        if (forward) {
            *progress += part;
        } else {
            *progress += 1.0f - part;
        }
        *progress /= (float)(path->count - 1);
    }
    if (done >= total) {
        Copy(pos, to);
        if (forward) {
            ++*index;
            if (*index >= path->count) {
                *index = 0;
            }
        } else {
            if (*index - 1 >= 0) {
                --*index;
            } else {
                *index = path->count - 1;
            }
        }
        if (forward) {
            to = (Vec3 *)GetNext(path, *index);
        } else {
            to = (Vec3 *)GetPrevious(path, *index);
        }
        from = (Vec3 *)&path->points[*index];
    }
    Subtract(&move, to, from);
    SetLength(&move, speed);
    Set(pos, pos->x + move.x, pos->y + move.y, pos->z + move.z);
    if (direction != 0) {
        Normalize(direction, &move);
    }
    if (forward ? *index == path->count - 1 : *index == 0) {
        return 1;
    }
    return 0;
}
