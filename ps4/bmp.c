#include "bmp.h"
#include <stdlib.h>
#include <string.h>

struct bmp_header* read_bmp_header(FILE* stream) {
    if (stream == NULL) {
        return NULL;
    }

    struct bmp_header* header = malloc(sizeof(struct bmp_header));
    if (header == NULL) {
        return NULL;
    }

    if (fread(header, sizeof(struct bmp_header), 1, stream) != 1) {
        free(header);
        return NULL;
    }

    if (header->type != 0x4D42) {  // "BM" v little endian
        free(header);
        fprintf(stderr, "Error: This is not a BMP file.\n");
        return NULL;
    }

    return header;
}

struct pixel* read_data(FILE* stream, const struct bmp_header* header) {
    if (stream == NULL || header == NULL) {
        return NULL;
    }

    int width = header->width;
    int height = header->height;
    int padding = (4 - (width * 3) % 4) % 4;

    struct pixel* data = malloc(width * height * sizeof(struct pixel));
    if (data == NULL) {
        return NULL;
    }

    for (int i = 0; i < height; i++) {
        if (fread(&data[i * width], sizeof(struct pixel), width, stream) != width) {
            free(data);
            fprintf(stderr, "Error: Corrupted BMP file.\n");
            return NULL;
        }
        fseek(stream, padding, SEEK_CUR);
    }

    return data;
}

struct bmp_image* read_bmp(FILE* stream) {
    if (stream == NULL) {
        return NULL;
    }

    struct bmp_header* header = read_bmp_header(stream);
    if (header == NULL) {
        return NULL;
    }

    struct pixel* data = read_data(stream, header);
    if (data == NULL) {
        free(header);
        return NULL;
    }

    struct bmp_image* image = malloc(sizeof(struct bmp_image));
    if (image == NULL) {
        free(header);
        free(data);
        return NULL;
    }

    image->header = header;
    image->data = data;

    return image;
}

bool write_bmp(FILE* stream, const struct bmp_image* image) {
    if (stream == NULL || image == NULL) {
        return false;
    }

    // Write header
    if (fwrite(image->header, sizeof(struct bmp_header), 1, stream) != 1) {
        return false;
    }

    // Write pixel data
    if (fwrite(image->data, sizeof(struct pixel), image->header->width * image->header->height, stream) != image->header->width * image->header->height) {
        return false;
    }

    return true;
}

void free_bmp_image(struct bmp_image* image) {
    if (image == NULL) {
        return;
    }

    // Free pixel data
    if (image->data != NULL) {
        free(image->data);
        image->data = NULL;
    }

    // Free header
    if (image->header != NULL) {
        free(image->header);
        image->header = NULL;
    }

    // Free image structure
    free(image);
}