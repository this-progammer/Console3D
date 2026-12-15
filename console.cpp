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
    int x;
    int y;
    int w;
    int h;
}viewport_t;
/*Alloc_Viewport()*/
viewport_t* Alloc_Viewport();

void Viewport_Resize( viewport_t* v, int nW, int nH ) {
    
}

void Create_Viewport( viewport_t* v, int x, int y, int w, int h ) {
    
}

void ViewportAdd_Camera( viewport_t* v, camera_t* camera ) {
    
}


typedef struct plane_s {
    int pnts[3];
    vec3_t va;
    vec3_t vb;
    vec3_t vc;
}plane_t;

void Free_Plane( plane_t* p ) {
    free( p );
}

/*Alloc_Plane()*/
plane_t* Alloc_Plane() {
    plane_t* p = (plane_t*)malloc(sizeof(*p));
    return p;
}

void DrawChar(const char* c) {
    std::cout << c << std::endl;
}

// 
// wind to planes together
void Make_Face(plane_t* p1, plane_t* p2){
}

void Plane_Flip( plane_t* p ) {
    for( int i = 0; i < 3; i++ ) {
        p->va[i] = -p->va[i];
        p->vb[i] = -p->vb[i];
        p->vc[i] = -p->vc[i];
    }
}

void PrintPlane( plane_t* p ) {
  std::cout << "Plane :" << " ( " << p->pnts[0] << " " << p->pnts[1] << " " << p->pnts[2] << " " << " ) " << " ( " << p->va[0] << " " << p->va[1] << " " << p->va[2] << " " << " ) " << " ( " << p->vb[0] << " " << p->vb[1] << " " << p->vb[2] << " " << " ) " << " ( " << p->vc[0] << " " << p->vc[1] << " " << p->vc[2] << " " << " ) " << std::endl;
}

void PlaneMake_Points(plane_t* p, int px, int py, int pz) {
    for( int i = 0; i < 3; i++ ) {
        p->pnts[0] = px; p->pnts[1] = py; p->pnts[2] = pz;
    }
}

void PlaneMake_Winding(plane_t* p) {
    for( int i = 0; i < 3; i++ ) {
        p->va[i] = 1.0f; p->vb[i] = 0.0f; p->vc[i] = -1.0f;
    }
}

void Draw_Lines( plane_t* p ) {
    const char* edge = "|";
    if( p == NULL ) {
        Free_Plane( p );
        return;
    }
  for( int d = 0; d < 3; d++ ) {
    for( int i = 0; i < p->va[d]; i++ ){
        DrawChar( edge );
        for( int j = 0; j < p->vb[d]; j++ ) {
            DrawChar( edge );
            for( int k = 0; k < p->vc[d]; k++ ) {
                DrawChar( edge );
            }
        }
    }
  }
}

void Draw_Point( int point ) {
    const char* pnt = "[]";
    if(!point) {
        return;
    }
    for( int i = 0; i < point; i++ ) {
        DrawChar( pnt );
    }
}

void Draw_Plane( plane_t* p ) {
    Draw_Point( p->pnts[0] );
    Draw_Point( p->pnts[1] );
    Draw_Point( p->pnts[2] );
    Draw_Lines( p );
}

int main() {
    plane_t* p = Alloc_Plane();
    PlaneMake_Points( p, 1, 1, 1 );
    Plane_Flip( p );
    PlaneMake_Winding( p );
    PrintPlane( p );
    Draw_Plane( p );
    return 0;
}
