#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cuda_runtime.h>

#define MAX_PASSWORD_LEN 32

// 🔥 Decrypt logic (simple: -1 shift)
__device__ char decryptChar(char c) {
    return c - 1;
}

__global__ void crackKernel(char *passwords, char *results, int count, int len) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < count) {
        for (int i = 0; i < len; i++) {
            char ch = passwords[idx * len + i];

            // REAL CRACKING
            if (ch != '\0') {
                results[idx * len + i] = decryptChar(ch); 
            } else {
                results[idx * len + i] = '\0';
            }
        }
    }
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <password_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("File not found\n");
        return 1;
    }

    int count = 0;
    char temp[MAX_PASSWORD_LEN];

    // Count passwords
    while (fscanf(file, "%31s", temp) == 1) {
        count++;
    }

    rewind(file);

    int len = MAX_PASSWORD_LEN;
    int totalSize = count * len;

    char *h_passwords = (char *)calloc(totalSize, sizeof(char));
    char *h_results = (char *)calloc(totalSize, sizeof(char));

    // Read passwords
    for (int i = 0; i < count; i++) {
        fscanf(file, "%31s", &h_passwords[i * len]);
    }

    fclose(file);

    char *d_passwords, *d_results;

    cudaMalloc((void **)&d_passwords, totalSize);
    cudaMalloc((void **)&d_results, totalSize);

    cudaMemcpy(d_passwords, h_passwords, totalSize, cudaMemcpyHostToDevice);

    int threads = 256;
    int blocks = (count + threads - 1) / threads;

    crackKernel<<<blocks, threads>>>(d_passwords, d_results, count, len);
    cudaDeviceSynchronize();

    cudaMemcpy(h_results, d_results, totalSize, cudaMemcpyDeviceToHost);

    FILE *out = fopen("6CS005_Portfolio/Task3_CUDA_PasswordCrack/output/decrypted.txt", "w");

    for (int i = 0; i < count; i++) {
        fprintf(out, "Password %d: %s\n", i + 1, &h_results[i * len]);
    }

    fclose(out);

    cudaFree(d_passwords);
    cudaFree(d_results);
    free(h_passwords);
    free(h_results);

    printf("Task 3 completed (Decryption done)\n");

    return 0;
}
