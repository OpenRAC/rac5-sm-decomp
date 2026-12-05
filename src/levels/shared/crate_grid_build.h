    int itemCount;
    GridItem *items;
    int groupCount;
    GroupRecord *records;
    Group *groups;
    int capacity;
    int i;
    int j;
    unsigned char *buffer;
    CrateNode *nodes;
    CrateNode *node;
    CrateNode *end;

    if (D_00398818.loaded == 0) {
        func_1CB590();
    }

    items = spec->items;
    itemCount = spec->itemCount;
    func_1CB100(&scene->grid, items, itemCount, config->scale);

    groupCount = spec->groupCount;
    records = spec->groups;
    groups = func_10F7A0(groupCount * sizeof(Group), 0, D_0022A410, 0x2F8);

    capacity = 0;
    for (i = 0; i != groupCount; i++) {
        Group *group = &groups[i];
        unsigned short *cell;
        unsigned short *cellEnd;
        int maxCount;

        func_0340B8(group, records[i].model, 0xFFFF);

        cell = scene->grid.cells;
        cellEnd = cell + scene->grid.width * scene->grid.height;
        maxCount = 0;
        if (cell != cellEnd) {
            unsigned char *indices = scene->grid.indices;
            do {
                unsigned char *p = indices + cell[0];
                unsigned char *pEnd = indices + cell[1];
                int count = 0;
                while (p != pEnd) {
                    if (((GridItem *)((char *)items + (*p << 7)))->group == i) {
                        count++;
                    }
                    p++;
                }
                if (count >= maxCount) {
                    maxCount = count;
                }
                cell++;
            } while (cell != cellEnd);
        }
        group->capacity = maxCount;
        capacity += maxCount;
    }

    buffer = func_10F7A0(capacity * 16, 0, D_0022A410, 0x31C);
    for (j = 0; j != groupCount; j++) {
        groups[j].buffer = buffer;
        buffer += groups[j].capacity * 16;
    }

    nodes = func_10F7A0(itemCount * 8, 0, D_0022A410, 0x326);
    node = nodes;
    end = nodes + itemCount;
    while (node != end) {
        node->active = 0;
        node++;
    }

    scene->spec = spec;
    scene->groups = groups;
    scene->nodes = nodes;
    scene->config = config;

    if (config->useDimColors != 0) {
        scene->word44 = (D_00206D90.asset->word00 & 0x00FEFEFEU) >> 1;
        scene->word48 = D_00398818.word18;
        scene->word4C = D_00398818.word20;
    } else {
        scene->word44 = D_00206D90.asset->word00;
        scene->word48 = D_00206D90.asset->word04;
        scene->word4C = D_00206D90.asset->word0C;
    }
