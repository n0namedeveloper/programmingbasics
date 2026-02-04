#include <stdio.h>
#include <stdlib.h>
#include "bmp.h"
#include "transformations.h"
#include <string.h>

int main() {
    FILE* input_file = fopen("assets/cherry.bmp", "rb");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Cannot open input file.\n");
        return 1;
    }

    struct bmp_image* original_image = read_bmp(input_file);
    fclose(input_file);

    if (original_image == NULL) {
        fprintf(stderr, "Error: Failed to read BMP image.\n");
        return 1;
    }

    // Flip horizontally
    struct bmp_image* flipped_horizontally = flip_horizontally(original_image);
    FILE* output_file_flipped_horizontally = fopen("output_flipped_horizontally.bmp", "wb");
    write_bmp(output_file_flipped_horizontally, flipped_horizontally);
    fclose(output_file_flipped_horizontally);
    free_bmp_image(flipped_horizontally);

    // Flip vertically
    struct bmp_image* flipped_vertically = flip_vertically(original_image);
    FILE* output_file_flipped_vertically = fopen("output_flipped_vertically.bmp", "wb");
    write_bmp(output_file_flipped_vertically, flipped_vertically);
    fclose(output_file_flipped_vertically);
    free_bmp_image(flipped_vertically);

    // Rotate right
    struct bmp_image* rotated_right = rotate_right(original_image);
    FILE* output_file_rotated_right = fopen("output_rotated_right.bmp", "wb");
    write_bmp(output_file_rotated_right, rotated_right);
    fclose(output_file_rotated_right);
    free_bmp_image(rotated_right);

    // Rotate left
    struct bmp_image* rotated_left = rotate_left(original_image);
    FILE* output_file_rotated_left = fopen("output_rotated_left.bmp", "wb");
    write_bmp(output_file_rotated_left, rotated_left);
    fclose(output_file_rotated_left);
    free_bmp_image(rotated_left);

    // Free the original image
    free_bmp_image(original_image);

    printf("Image transformations completed successfully.\n");

    return 0;
}