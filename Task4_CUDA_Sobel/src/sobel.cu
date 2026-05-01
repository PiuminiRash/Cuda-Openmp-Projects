#include <stdio.h>
#include <cuda_runtime.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../include/stb_image_write.h"

// Sobel kernel
__global__ void sobelKernel(unsigned char *input, unsigned char *output, int width, int height) {

    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x > 0 && x < width-1 && y > 0 && y < height-1) {

        int Gx[3][3] = {
            {-1,-2,-1},
            { 0, 0, 0},
            { 1, 2, 1}
        };

        int Gy[3][3] = {
            {-1, 0, 1},
            {-2, 0, 2},
            {-1, 0, 1}
        };

        int sumX = 0;
        int sumY = 0;

        for(int i = -1; i <= 1; i++){
            for(int j = -1; j <= 1; j++){

                int pixel = input[(y+i)*width + (x+j)];

                sumX += pixel * Gx[i+1][j+1];
                sumY += pixel * Gy[i+1][j+1];
            }
        }

        int magnitude = sqrtf(sumX*sumX + sumY*sumY);

        if(magnitude > 255) magnitude = 255;

        output[y*width + x] = (unsigned char)magnitude;
    }
}

int main() {

    int width, height, channels;

    // Load image
    unsigned char *inputImage = stbi_load(
        "6CS005_Portfolio/Task4_CUDA_Sobel/images/input/input.png",
        &width, &height, &channels, 1
    );

    if (!inputImage) {
        printf("Image load failed\n");
        return 1;
    }

    int size = width * height;

    unsigned char *outputImage = (unsigned char*)malloc(size);

    unsigned char *d_input, *d_output;

    cudaMalloc((void**)&d_input, size);
    cudaMalloc((void**)&d_output, size);

    cudaMemcpy(d_input, inputImage, size, cudaMemcpyHostToDevice);

    dim3 threads(16,16);
    dim3 blocks((width+15)/16, (height+15)/16);

    sobelKernel<<<blocks, threads>>>(d_input, d_output, width, height);
    cudaDeviceSynchronize();

    cudaMemcpy(outputImage, d_output, size, cudaMemcpyDeviceToHost);

    // Save output
    stbi_write_png(
        "6CS005_Portfolio/Task4_CUDA_Sobel/images/output/sobel_output.png",
        width, height, 1, outputImage, width
    );

    // Free memory
    stbi_image_free(inputImage);
    free(outputImage);
    cudaFree(d_input);
    cudaFree(d_output);

    printf("Task 4 completed (Sobel applied)\n");

    return 0;
}
