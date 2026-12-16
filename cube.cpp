#include <iostream>

//
// 3D Cube in console

#define SIDE_X 0

typedef struct cube_s {
    const char* name;
    int points[8];
    int edges[12];
    int point;
    int edge;
}cube_t;

cube_t* Alloc_Cube() {
    cube_t* c = (cube_t*)malloc(sizeof(*c));
    return c;
}

void Free_Cube( cube_t* c ) {
    free( c );
}

const char* g_cPoint = "[]";

void Create_Cube(cube_t* c, const char* name) {
    c = Alloc_Cube();
    c->name = name;
    for( int i = 0; i < 8; i++ ) {
        for( int j = 0; j < c->points[i]; j++ ) {
            c->points[0] = 0; c->points[1] = 1; c->points[2] = 0;
            c->points[2] = -1; c->points[3] = 0; c->points[4] = 1;
            c->points[5] = -0; c->points[6] = 1; c->points[7] = -1;
        }
    }
    for( int k = 0; k < 12; k++ ) {
        for( int n = 0; n < c->edges[k]; n++ ) {
            c->edges[0] = 0; c->edges[1] = 1; c->edges[2] = 2;
            c->edges[3] = 3; c->edges[4] = 4; c->edges[5] = 5;
            c->edges[6] = 6; c->edges[7] = 7; c->edges[8] = 8;
            c->edges[9] = 9; c->edges[10] = 10; c->edges[11] = 11;
        }
    }
    //Free_Cube( c );
}

void Print_Cube( cube_t* c ) {
    for( int i = 0; i < 8; i++ ) {
        std::cout << "Cube Points : " << c->points[i] << std::endl;
    }
    for( int j = 0; j < 12; j++ ) {
        std::cout << "Cube Edges : " << c->edges[j] << std::endl;
    }
    std::cout << c->name << std::endl;
}

void Draw(cube_t* c) {
}

int main() {
    cube_t* c;
    Create_Cube( c, "cube_dummy");
    Print_Cube( c );
    return 0;
}
/*
OUTPUT: 

Cube Points : 0
Cube Points : 0
Cube Points : -1118302240
Cube Points : 32764
Cube Points : 0
Cube Points : 0
Cube Points : 33
Cube Points : 0
Cube Edges : -1117868032
Cube Edges : 32764
Cube Edges : 16
Cube Edges : 0
Cube Edges : 395049983
Cube Edges : 0
Cube Edges : 6
Cube Edges : 0
Cube Edges : 4096
Cube Edges : 0
Cube Edges : 17
Cube Edges : 0
/tmp/main

[Execution complete with exit code 0]
*/
