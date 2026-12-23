/* RAC5 role
 * Symbol: func_1586C8
 * Name: SpawnMushroomCloudSmoke
 * Kind: descriptive
 * Subsystem: Moby / MushroomCloud
 * Confidence: high
 * Behavior: Creates the smoke particles of a mushroom cloud for one frame
 *   from a count for the cloud and a count for the ring. A tuned part of each
 *   count is late smoke and comes from the pool D_002D67CC, the rest comes
 *   from the pool D_002D67C8. It takes blocks of records until the count is
 *   reached or a pool is empty; the first records of a block become cloud
 *   smoke and the others ring smoke. When a block holds only cloud smoke the
 *   loop ends and the remaining records are not created.
 * Evidence: The update callback of the class MushroomCloud calls it with two
 *   counts of its tuning. func_088C08 is PAR_Emit, which returns a block of
 *   records and its length; func_158910 fills cloud smoke and func_158C20
 *   smoke on a ring, both with a flag for the late colors.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1586C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1586C8 */
typedef struct {
    int data[18];
} Smoke;

typedef struct {
    char pad00[0x28];
    float late_part;
    char pad2C[0x2C];
    float ring_late_part;
} Tuning;

typedef struct {
    char pad00[0x18];
    Tuning *tuning;
} Emitter;

extern int D_002D67C8;
extern int D_002D67CC;

extern unsigned int func_18A360(float value) __attribute__((const));
extern Smoke *func_088C08(unsigned int *count, int pool, int wanted);
extern void func_158910(Emitter *emitter, Smoke *start, Smoke *end, long late);
extern void func_158C20(Emitter *emitter, Smoke *start, Smoke *end, int late);

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_1586C8(Emitter *emitter, unsigned int smoke, unsigned int ring)
{
    unsigned int late_smoke = func_18A360(smoke * emitter->tuning->late_part);
    unsigned int normal_smoke = smoke - late_smoke;
    unsigned int late_ring = func_18A360(ring * emitter->tuning->ring_late_part);
    unsigned int normal_ring = ring - late_ring;
    unsigned int late = late_smoke + late_ring;
    unsigned int normal = normal_smoke + normal_ring;

    while (late != 0) {
        unsigned int count;
        unsigned int left;
        unsigned int part;
        Smoke *smoke_start;
        Smoke *ring_start;
        Smoke *end;

        smoke_start = func_088C08(&count, D_002D67CC, late);
        if (count == 0)
            break;
        left = count;
        part = Min(left, late_smoke);
        end = smoke_start + part;
        func_158910(emitter, smoke_start, end, 1);
        left -= part;
        late_smoke -= part;
        if (left == 0)
            break;
        part = Min(left, late_ring);
        ring_start = end;
        end += part;
        func_158C20(emitter, ring_start, end, 1);
        late_ring -= part;
        late -= count;
    }
    while (normal != 0) {
        unsigned int count;
        unsigned int left;
        unsigned int part;
        Smoke *smoke_start;
        Smoke *ring_start;
        Smoke *end;

        smoke_start = func_088C08(&count, D_002D67C8, normal);
        if (count == 0)
            break;
        left = count;
        part = Min(left, normal_smoke);
        end = smoke_start + part;
        func_158910(emitter, smoke_start, end, 0);
        left -= part;
        normal_smoke -= part;
        if (left == 0)
            break;
        part = Min(left, normal_ring);
        ring_start = end;
        end += part;
        func_158C20(emitter, ring_start, end, 0);
        normal_ring -= part;
        normal -= count;
    }
}
