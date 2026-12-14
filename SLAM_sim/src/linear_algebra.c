#include "linear_algebra.h"
#include <stdio.h>
#include <stdlib.h>




/*
------------------------------------------------------
Helper functions

------------------------------------------------------
*/


//Returns product of the M'th row of matrix A and the N'th col of matrix B.
//Index of the element in the m'th row and n'th column is: (m - 1) * total_cols + (n - 1)
//This results in M'th row having indices: (M - 1) * cols + i (as i iterates over columns)
//N'th column has indices: (N - 1) + cols * j (as j operates over rows) but for matrices that can be multiplied cols(A) == rows(B)
double matrix_dotproduct(matrix *A, matrix *B, int M, int N){
    
    if( (A->rows < M) || (B->cols < N) ){
        printf("Invalid input: M, N must be less than rows of A, cols of B!");

    }
    else{
    
        double result = 0;

        int indA = (M - 1)*(A->cols); //Hypothetical 5x4 4x3: access 2nd row and 3rd col: (2-1)*4 = 4
        int indB = (N - 1); // (3-1) = 2
        for ( int i = 0; i < A->cols; i++ ){
            
            result += ( A->data[ indA + i ] ) * ( B->data[ indB + i*(B->cols) ] );

        }
        
        return result;
    }
};
    
 













/*
------------------------------------------------------
Matrix creation methods

------------------------------------------------------
*/
matrix *alloc_matrix(int M, int N){

    matrix new_matrix = {0};
    new_matrix.rows = M;
    new_matrix.cols = N;

    int mem_ptr = calloc(M*N, sizeof(double));
    if(!mem_ptr){
        printf("Memory allocation failure in 'alloc_matrix()'");
        return NULL;
    }
    else{
        new_matrix.data = mem_ptr;
        return &new_matrix;
    }

};


/*
------------------------------------------------------
Matrix operations

------------------------------------------------------
*/

matrix *naive_mult_matrix(matrix *A, matrix *B){
    if(A->cols != B->rows){
        printf("Invalid matrix dimensions: Cols of A must be equal to Rows of B!");
    }
    else{
        


    }
};

