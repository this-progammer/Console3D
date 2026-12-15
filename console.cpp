#include <iostream>

//
// drawing in console for 3D

#define PLANE_SELECT 1

//
// redefs
typedef float vec3_t[3];



typedef struct camera_s {
    camera_s** next;
}camera_t;
/*Alloc_Camera()*/
camera_t* Alloc_Camera();


typedef struct viewport_s {
    camera_t* pCamera;
}viewport_t;
/*Alloc_Viewport()*/
viewport_t* Alloc_Viewport();


typedef struct plane_s {
    int pnts[3];
    vec3_t va;
    vec3_t vb;
    vec3_t vc;
}plane_t;
/*Alloc_Plane()*/
plane_t* Alloc_Plane() {
    plane_t* p = (plane_t*)malloc(sizeof(*p));
    return p;
}

void Make_Face(plane_t* p1, plane_t* p2){
}

void PrintPlane( plane_t* p ) {
    for( int j = 0; j < 3; j++ ) {
        p->pnts[0] = 1; 
        p->pnts[1] = 2; 
        p->pnts[2] = 3;
        p->va[0] = 1.0f; p->va[1] = 0.0f; p->va[2] = 0.0f;
        p->vb[j] = ( 0.0f, 1.0f, 0.0f );
        p->vc[j] = ( 0.0f, 0.0f, 1.0f );
    }
  std::cout << "Plane :" << " ( " << p->pnts[0] << " " << p->pnts[1] << " " << p->pnts[2] << " " << " ) " << " ( " << p->va[0] << " " << p->va[1] << " " << p->va[2] << " " << " ) " << " ( " << p->vb[0] << " " << p->vb[1] << " " << p->vc[2] << " " << " ) " << " ( " << p->vc[0] << " " << p->vc[1] << " " << p->vc[2] << " " << " ) " << std::endl;
}


int main() {
    plane_t* p = Alloc_Plane();
    PrintPlane( p );
    return 0;
}

