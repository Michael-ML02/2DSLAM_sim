#ifndef GEOMETRY_H
#define GEOMETRY_H

typedef struct{
    double x0;
    double y0;
} point;

typedef enum{
    NEITHER, HORIZONTAL, VERTICAL
} linetype;

typedef struct{
    double x0;
    double y0;
    double x1;
    double y1;
    double grad_y;
    linetype type;
} line;

typedef struct{
    double x0;
    double y0;
    double a;
} circle;

typedef struct{
    double x0;
    double y0;
    double x1;
    double y1;
} rectangle;

typedef enum{
    LINE = 0, RECTANGLE = 1, CIRCLE = 2, POINT = 3

} shape_id; 

typedef union shape_union{
    line l;
    rectangle r;
    circle c;
    point p;
} shapes;

typedef struct{
    
    shape_id id;
    shapes data;

} object;





/*Section 2: Shape creation functions

-------------------------------------------------------------------

*/

//Calculate the gradient of the line between two points and return the line.
line create_line(double x0, double x1,double y0 ,double y1);




//Returns the rectangle with sides of length x0-x1, y0-y1 and the bottom-left corner situated at x0, y0 (Top right corner situated at x1,y1). x0 != x1 and y0 != y1.
rectangle create_rectangle(double x0, double x1, double y0, double y1);





//Returns the ellipse centered at x0,y0 and radiuses a_x, b_y.
circle create_circle(double x0, double y0, double r);





//Left undefined
void create_polygon();


void parametric_shape();


/*Section 3: Shape intersection

---------------------------------------------------------------------------------------

*/




//Check whether the lines l1 and l2 intersect if they intersect returns the coordinates of the intersection point x,y
point *line_line_intersect(line l1, line l2);





point *line_rect_intersect(line l1, rectangle r1);





point *line_circle_intersect(line l1, circle c1);





//Check for the first intersection between a ray/line and an object shape inside the simulation. Return the coordinates of the intersection. If no intersection is found, return the coordinates of the last allowed point along the ray
point *naive_ray_object_intersect(line l1, object *object_list[]);


/*Section 4: Transformations (Moving and rotating shapes)

---------------------------------------------------------------------------------

*/


/*Section 5: Helper functions*/

//Computes the 2D matrix multiplication A*B for two row major matrices. Where A_arr and B_arr are pointers to arrays containing the elements.
double *mat_mult_2D(double *A_arr, double *B_arr);


double *mat_inv_2D(double *A_arr);

//Computes the solution to the matrix equation Ax = B for 2x2 matrices.
//Does this by computing the inverse of A and forming x = A**(-1) * B 
double *solve_linear_2D_eq(double *A_arr, double *B_arr);












#endif







