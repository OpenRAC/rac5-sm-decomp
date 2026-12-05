    State *state = object->state;
    Mat matrix;
    Mat *linked;
    Vec4 row;
    const SoundPreset *sound;

    if (object->mode == 7) {
        sound = (const SoundPreset *)D_001F7BBC;
        if (sound != 0) {
            func_07A5B0(object, D_001F7BBC, 0, 0, 0, 0, 0, 1,
                        sound->f14, sound->f18, sound->f1c, sound->f20);
        }
        func_195868(object, 4, D_002141C0, D_00214200, 0, D_002141E8,
                    D_00214210, &D_00383C90, D_002141D0);
        func_076268(object, 1);
    } else if (state->linkedMatrix != 0 && state->updateMatrix != 0) {
        func_076A90(object, &matrix, 6);
        CopyVec4(&row, &matrix.row[1]);
        CopyVec3(&matrix.row[1], &matrix.row[2]);
        CopyVec3(&matrix.row[2], &matrix.row[0]);
        CopyVec3(&matrix.row[0], &row);

        linked = state->linkedMatrix;
        linked->row[2].x = object->transform.row[2].x;
        linked->row[2].y = object->transform.row[2].y;
        linked->row[2].z = object->transform.row[2].z;
        linked->row[2].w = object->transform.row[2].w;
        linked->row[0].x = object->transform.row[0].x;
        linked->row[0].y = object->transform.row[0].y;
        linked->row[0].z = object->transform.row[0].z;
        linked->row[0].w = object->transform.row[0].w;
        linked->row[1].x = object->transform.row[1].x;
        linked->row[1].y = object->transform.row[1].y;
        linked->row[1].z = object->transform.row[1].z;
        linked->row[1].w = object->transform.row[1].w;
        linked->row[3].x = object->transform.row[3].x;
        linked->row[3].y = object->transform.row[3].y;
        linked->row[3].z = object->transform.row[3].z;
        linked->row[3].w = object->transform.row[3].w;
        func_11B638(state->linkedMatrix, &matrix, &object->transform);
    }
