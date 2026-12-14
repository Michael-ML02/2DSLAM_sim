#ifndef ROBOT_H
#define ROBOT_H


typedef struct{
    double x_pos;
    double y_pos;
    double heading_angle;
    matrix *rangefinder;
} robot;


//Creates a robot at coordinates (x,y) facing the direction specified by the heading angle (Relative to east (1,0))
robot create_robot(double x, double y, double heading);


//Create 16 lines originating from each of the four cardinal direction of the input robot in a 15-27 degree arc. Each line represents one laser from the rangefinder.
//Each line is stored in one row of a matrix.
matrix* build_rangefinder();


//Takes distance snapshots from the robots current position using the rangefinder lines. Returns a vector of distance values with length == rows of rangefinder matrix.
matrix* robot_measure_dist();


//Same as measure dist but returns the coordinates of the collision points instead of the distances
matrix* robot_return_point_cloud();


//Check whether a circle of radius r collides with any surrounding objects
void check_robot_collision();























#endif