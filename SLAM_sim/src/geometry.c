#include "geometry.h"
#include <math.h>
#include <stdio.h>




#define tol pow(10,-12)

line create_line(double x0, double x1,double y0 ,double y1){
    
    line new_line = {0};
    new_line.x0 = x0;
    new_line.y0 = y0;
    new_line.x1 = x1;
    new_line.y1 = y1;

    if((x1-x0) < tol){
        
        new_line.type = VERTICAL;
        return new_line;
    }
    else if((y1-y0) < tol){
        
        new_line.type = HORIZONTAL;
        return new_line;

    }
    else{
        
        new_line.type = NEITHER;
        new_line.grad_y = (y1 - y0) / (x1-x0);
        return new_line;
    }
    
    
};


rectangle create_rectangle(double x0, double x1, double y0, double y1){

    if((x1-x0 < tol) || (y1-y0 < tol)){

        printf("Error in function 'create_rectangle' : x1-x0 or y1-y0 cannot be zero.");
    }
    else{
        
        rectangle new_rect = {0};
        new_rect.x0 = x0;
        new_rect.x1 = x1;
        new_rect.y0 = y0;
        new_rect.y1 = y1;

        return new_rect;
    };
    
};


circle create_circle(double x0, double y0, double r){

    circle new_circle = {0};
    new_circle.a = r;
    new_circle.x0 = x0;
    new_circle.y0 = y0;
    return new_circle;
};

//Finds the solution to the matrix equation Ax = B for 2x2 matrices
//Arrays should be given in row-major form. So that A_arr[0] = m_11 , A_arr[1] = m_12 etc...
//Computes the 2D matrix multiplication A*B for two row major matrices. Where A_arr and B_arr are pointers to arrays containing the elements.
double *mat_mult_2D(double *A_arr, double *B_arr){

    double new_arr[4] = {0};
    new_arr[0] = A_arr[0]*B_arr[0] + A_arr[1]*B_arr[2];
    new_arr[1] = A_arr[0]*B_arr[1] + A_arr[1]*B_arr[3];
    new_arr[2] = A_arr[2]*B_arr[0] + A_arr[3]*B_arr[2];
    new_arr[3] = A_arr[2]*B_arr[1] + A_arr[3]*B_arr[3];
    return &new_arr;

};


double *mat_inv_2D(double *A_arr){
    
    double new_arr[4] = {0};
    double det = ( A_arr[0]*A_arr[3] ) - ( A_arr[1]*A_arr[2] );

    new_arr[0] = A_arr[3] / det;
    new_arr[3] = A_arr[0] / det;
    new_arr[1] = -A_arr[1] / det;
    new_arr[2] = -A_arr[2] / det;

    return &new_arr;

};

//Computes the solution to the matrix equation Ax = B for 2x2 matrices.
//Does this by computing the inverse of A and forming x = A**(-1) * B 
double *solve_linear_2D_eq(double *A_arr, double *B_arr){
    
    double *Ainv = mat_inv_2D(A_arr);
    double *x = mat_mult_2D(Ainv,B_arr);

    return x;
};



//Please write a function to solve line intersections
point* line_line_intersect(line l1, line l2){

    point new_point = {0};
    
    //Create arrays for solving linear system:
    double A[4] = {-l1.grad_y, 1, -l2.grad_y, 1};
    double B[4] = {(l1.y0 - l1.grad_y*l1.x0), 0, (l2.y0 - l2.grad_y*l2.x0), 0 };

    //Augment equations if either line is horizontal or vertical:

    switch(l1.type){

    case HORIZONTAL:
    
    if(l2.type == VERTICAL){
        
        new_point.x0 = l2.x0;
        new_point.y0 = l1.y0;
        return &new_point;
    
    }
    
    else if(l2.type == HORIZONTAL){
        
        return NULL;
    
    }
    
    A[0] = 0;
    A[1] = 1;
    B[0] = l1.y0;
    
    break;
    
    case VERTICAL:
    
    if(l2.type == HORIZONTAL){
        new_point.x0 = l1.x0;
        new_point.y0 = l2.y0;
        return &new_point;
    }
    else if(l2.type == VERTICAL){
        return NULL;
    }
    A[0] = 1;
    A[1] = 0;
    B[0] = l1.x0;
    break;
    
    };

    switch(l2.type){

        case HORIZONTAL:

        A[2] = 0;
        A[3] = 1;
        B[2] = l2.y0;

        case VERTICAL:
        A[2] = 1;
        A[3] = 0;
        B[2] = l2.x0;
    }

    double *solmat = solve_linear_2D_eq(A,B);
    new_point.x0 = solmat[0];
    new_point.y0 = solmat[2];
    return &new_point;


};
    
    

/*Comments for next time:
Maybe a vector representation approach is more useful for the shapes? (Not circle ofc) (Defined by a start point and endpoint and gradient).

This way i can have coordinate limits for each line. And also a way to track angles between lines, orthogonality, horizontal and vertical lines easier.

Cons:
-Slightly harder computations
-More memory needed


*/




