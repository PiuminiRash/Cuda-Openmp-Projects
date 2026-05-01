# 6CS005 Portfolio – High Performance Computing

## Overview
This portfolio demonstrates parallel computing techniques using CPU and GPU programming. It includes four tasks implemented using Pthreads, OpenMP, and CUDA.

Each task processes data efficiently by dividing the workload across multiple threads or GPU cores.

## Project Structure
6CS005_Portfolio/
├── Task1_Pthreads_WordCount/
├── Task2_OpenMP_Matrix/
├── Task3_CUDA_PasswordCrack/
└── Task4_CUDA_Sobel/

## Task 1 – Word Count (Pthreads)
Counts word frequencies in a text file using Pthreads.

Run:
gcc src/word_count.c -o task1 -pthread
./task1 data/input.txt 4

Output:
output/result.txt

## Task 2 – Matrix Operations (OpenMP)
Performs matrix operations using OpenMP.

Operations:
Addition, Subtraction, Element-wise multiplication, Element-wise division, Transpose, Matrix multiplication.

Run:
gcc src/matrix_ops.c -o task2 -fopenmp -lm
./task2 data/matrices.txt 4

Output:
output/results.txt

## Task 3 – Password Cracking (CUDA)
Decrypts passwords using CUDA GPU processing.

Run:
nvcc src/password_crack.cu -o task3
./task3 data/passwords.txt

Output:
output/decrypted.txt

## Task 4 – Sobel Edge Detection (CUDA)
Applies Sobel edge detection to a PNG image using CUDA.

Input:
images/input/input.png

Run:
nvcc src/sobel.cu -o task4
./task4

Output:
images/output/sobel_output.png

## Technologies Used
C, Pthreads, OpenMP, CUDA, File Handling, Image Processing.

## Notes
Ensure input files exist before running programs.
