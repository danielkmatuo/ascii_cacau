#define STB_IMAGE_IMPLEMENTATION

#include "utils.h"
#include "stb_image.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image>\n", argv[0]);
        return EXIT_FAILURE;
    } 

    char* path = get_file_path(argv[1]);

    if (path == NULL) {
        fprintf(stderr, "Could not find file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    printf("Found file %s", argv[1]);
    
    int width, height, channels = 0;
    stbi_uc* pixel_data = stbi_load(path, &width, &height, &channels, 4); //4 color components (RGBA)
    
    free(path);

    return EXIT_SUCCESS;
}
