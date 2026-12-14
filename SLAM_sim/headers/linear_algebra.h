#ifndef LINEAR_ALGEBRA_H
#define LINEAR_ALGEBRA_H

#include <lapacke.h>
#include <cblas.h>

//matrix with M rows, N cols.
//Data is row-major.
typedef struct{
    double *data;
    int rows;
    int cols;
} matrix;

/*typedef union {
    
    struct{
        double m11, m12, 
               m21, m22;
    };
    
    double arr[4];
    double arr[2][2];

} matrix2d; */

matrix *alloc_matrix(int M, int N);

void free_matrix(matrix *A);


//Returns a pointer to the matrix A*B if it exists.
//If the result cannot be computed the pointer is returned as 'NULL'
//Remember that all matrix pointers must be freed after usage is finished.
matrix *mult_matrix(matrix *A, matrix *B);


//Returns a pointer to the inverse of a square matrix A if it exists.
//If the inverse does not exist the pointer is returned as 'NULL'
//Remember that all matrix pointers must be freed after usage is finished.
matrix *inv_matrix(matrix *A);








/*Helper functions: 
-------------------------------------------------------------------------
Functions that are not accessed by the end user but used as parts of the solution to other problems

-------------------------------------------------------------------------
*/


//Returns product of the M'th row of matrix A and the N'th col of matrix B.
double matrix_dotproduct(matrix *A, matrix *B, int M, int N);












#endif