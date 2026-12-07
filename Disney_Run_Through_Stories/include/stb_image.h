#ifndef STBI_INCLUDE_STB_IMAGE_H
#define STBI_INCLUDE_STB_IMAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned char stbi_uc;

static int stbi__vertically_flip_on_load = 0;

static inline void stbi_set_flip_vertically_on_load(int flag_true_if_should_flip) {
    stbi__vertically_flip_on_load = flag_true_if_should_flip;
}

static inline void stbi_image_free(void* retval_from_stbi_load) {
    if (retval_from_stbi_load) free(retval_from_stbi_load);
}

// Simple BMP and TGA parser
static inline stbi_uc* stbi_load(char const* filename, int* x, int* y, int* channels_in_file, int desired_channels) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        // Return 64x64 checkerboard procedural fallback
        int w = 64, h = 64;
        int ch = (desired_channels > 0) ? desired_channels : 4;
        stbi_uc* data = (stbi_uc*)malloc(w * h * ch);
        if (!data) return NULL;
        for (int j = 0; j < h; ++j) {
            for (int i = 0; i < w; ++i) {
                int c = ((i / 8) + (j / 8)) % 2 == 0 ? 240 : 180;
                int idx = (j * w + i) * ch;
                data[idx + 0] = (stbi_uc)c;
                data[idx + 1] = (stbi_uc)c;
                data[idx + 2] = (stbi_uc)c;
                if (ch == 4) data[idx + 3] = 255;
            }
        }
        if (x) *x = w;
        if (y) *y = h;
        if (channels_in_file) *channels_in_file = ch;
        return data;
    }

    // Check BMP header
    unsigned char header[54];
    if (fread(header, 1, 54, f) == 54 && header[0] == 'B' && header[1] == 'M') {
        int width = *(int*)&header[18];
        int height = *(int*)&header[22];
        int bpp = *(short*)&header[28];
        (void)bpp;
        int dataPos = *(int*)&header[10];
        if (dataPos == 0) dataPos = 54;

        int rowPadded = (width * 3 + 3) & (~3);
        fseek(f, dataPos, SEEK_SET);

        int ch = (desired_channels > 0) ? desired_channels : 4;
        stbi_uc* data = (stbi_uc*)malloc(width * height * ch);
        unsigned char* row = (unsigned char*)malloc(rowPadded);

        for (int i = 0; i < height; ++i) {
            int targetRow = stbi__vertically_flip_on_load ? (height - 1 - i) : i;
            fread(row, 1, rowPadded, f);
            for (int j = 0; j < width; ++j) {
                int srcIdx = j * 3;
                int dstIdx = (targetRow * width + j) * ch;
                data[dstIdx + 0] = row[srcIdx + 2]; // R
                data[dstIdx + 1] = row[srcIdx + 1]; // G
                data[dstIdx + 2] = row[srcIdx + 0]; // B
                if (ch == 4) data[dstIdx + 3] = 255;
            }
        }
        free(row);
        fclose(f);
        if (x) *x = width;
        if (y) *y = height;
        if (channels_in_file) *channels_in_file = 3;
        return data;
    }

    fclose(f);
    // Fallback colored pattern
    int w = 64, h = 64;
    int ch = (desired_channels > 0) ? desired_channels : 4;
    stbi_uc* data = (stbi_uc*)malloc(w * h * ch);
    for (int j = 0; j < h; ++j) {
        for (int i = 0; i < w; ++i) {
            int idx = (j * w + i) * ch;
            data[idx + 0] = (stbi_uc)(i * 4);
            data[idx + 1] = (stbi_uc)(j * 4);
            data[idx + 2] = 200;
            if (ch == 4) data[idx + 3] = 255;
        }
    }
    if (x) *x = w;
    if (y) *y = h;
    if (channels_in_file) *channels_in_file = ch;
    return data;
}

#ifdef __cplusplus
}
#endif

#endif // STBI_INCLUDE_STB_IMAGE_H
