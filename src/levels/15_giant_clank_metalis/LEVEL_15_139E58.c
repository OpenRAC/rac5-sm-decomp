/* Reconstructed from the USA Giant Clank Mini Grid callback.
 * The configuration points to the dimensions, object ID and sampler slot.
 * The dispatcher also supplies a cell index, which this callback ignores.
 */
struct GridDimensions {
    int width;
    int height;
    int object_id;
    int slot;
};

struct GridConfig {
    int header;
    struct GridDimensions *dimensions;
};

struct Item;

extern struct Item *func_105538(int object_id);
extern void func_105510(struct Item *object, int slot,
                        struct GridConfig *config);

void func_139E58(struct GridConfig *config, int cell_index)
{
    struct GridDimensions *dimensions = config->dimensions;
    struct Item *object = func_105538(dimensions->object_id);

    if (object != 0) {
        func_105510(object, dimensions->slot, config);
    }
}
