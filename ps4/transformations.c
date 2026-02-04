#include "transformations.h"
#include <stdlib.h>
#include <string.h>

struct bmp_image* flip_horizontally(const struct bmp_image* image) {


    if (image == NULL) {
        return NULL;
    }

    struct bmp_image* flipped_image = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    flipped_image->header = (struct bmp_header*)malloc(sizeof(struct bmp_header));
    memcpy(flipped_image->header, image->header, sizeof(struct bmp_header));

    uint32_t width = image->header->width;
    uint32_t height = image->header->height;

    flipped_image->data = (struct pixel*)malloc(width * height * sizeof(struct pixel));

    for (uint32_t y = 0; y < height; y++) {
        for (uint32_t x = 0; x < width; x++) {
            uint32_t original_index = y * width + x;
            uint32_t flipped_index = y * width + (width - 1 - x);
            flipped_image->data[flipped_index] = image->data[original_index];
        }
    }

    return flipped_image;
}

struct bmp_image* flip_vertically(const struct bmp_image* image) {
    if (image == NULL) {
        return NULL;
    }

    struct bmp_image* flipped_image = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    flipped_image->header = (struct bmp_header*)malloc(sizeof(struct bmp_header));
    memcpy(flipped_image->header, image->header, sizeof(struct bmp_header));

    uint32_t width = image->header->width;
    uint32_t height = image->header->height;

    flipped_image->data = (struct pixel*)malloc(width * height * sizeof(struct pixel));

    for (uint32_t y = 0; y < height; y++) {
        for (uint32_t x = 0; x < width; x++) {
            uint32_t original_index = y * width + x;
            uint32_t flipped_index = (height - 1 - y) * width + x;
            flipped_image->data[flipped_index] = image->data[original_index];
        }
    }

    return flipped_image;
}

struct bmp_image* rotate_right(const struct bmp_image* image) {
    if (image == NULL) {
        return NULL;
    }

    struct bmp_image* rotated_image = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    rotated_image->header = (struct bmp_header*)malloc(sizeof(struct bmp_header));
    memcpy(rotated_image->header, image->header, sizeof(struct bmp_header));

    uint32_t original_width = image->header->width;
    uint32_t original_height = image->header->height;

    rotated_image->header->width = original_height;
    rotated_image->header->height = original_width;

    rotated_image->data = (struct pixel*)malloc(original_width * original_height * sizeof(struct pixel));

    for (uint32_t y = 0; y < original_height; y++) {
        for (uint32_t x = 0; x < original_width; x++) {
            uint32_t original_index = y * original_width + x;
            uint32_t rotated_index = (original_width - 1 - x) * original_height + y;
            rotated_image->data[rotated_index] = image->data[original_index];
        }
    }

    return rotated_image;
}

struct bmp_image* rotate_left(const struct bmp_image* image) {
    if (image == NULL) {
        return NULL;
    }

    struct bmp_image* rotated_image = (struct bmp_image*)malloc(sizeof(struct bmp_image));
    rotated_image->header = (struct bmp_header*)malloc(sizeof(struct bmp_header));
    memcpy(rotated_image->header, image->header, sizeof(struct bmp_header));

    uint32_t original_width = image->header->width;
    uint32_t original_height = image->header->height;

    rotated_image->header->width = original_height;
    rotated_image->header->height = original_width;

    rotated_image->data = (struct pixel*)malloc(original_width * original_height * sizeof(struct pixel));

    for (uint32_t y = 0; y < original_height; y++) {
        for (uint32_t x = 0; x < original_width; x++) {
            uint32_t original_index = y * original_width + x;
            uint32_t rotated_index = x * original_height + (original_height - 1 - y);
            rotated_image->data[rotated_index] = image->data[original_index];
        }
    }

    return rotated_image;
}