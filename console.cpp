#include <iostream>

//
// drawing in console for 3D

#define PLANE_SELECT 1

//
// Axis
#define XY 1
#define XZ 2
#define YZ 3

//
// redefs
typedef float vec3_t[3];


int GetXY() {
    return XY;
}

int GetXZ() {
    return XZ;
}

int GetYZ() {
    return YZ;
}

void DrawXY() {
    vec3_t xy =  { 1.0f, 0.0f, 0.0f };
        for( int i = 0; i < 3; i++ ) {
            float f = ( ( xy[i] ) * 2.0f / 0.5f );
        }
    char x[9*2] = { "_________________" };
    char y[9*2] = {
        "|\n"
        "|\n"
        "|\n"
        "|\n"
        "|\n"
        "|\n"
        "|\n"
        "|"
    };
    for( int j = 0; j < 3; j++) {
        for( int i = 0; i < xy[j]; i++ ) {
            std::cout << y << std::endl;
            std::cout << x << std::endl;
        }   
    }
}

void DrawXZ() {
}

void DrawZ() {
    vec3_t z = { 0.0f, 0.0f, 1.0f };
        for( int i = 0; i < 3; i++ ) {
            float f = ( ( z[i] ) * 2.0f + 1.0f / -0.5f );
        }
    char c[9*2] = {
        "/\n"
        "/\n"
        "/\n"
        "/\n"
        "/\n"
        "/\n"
        "/\n"
        "/\n"
        "/"
    };
    for( int k = 0; k < 3; k++ ) {
        for( int j = 0; j < z[k]; j++ ) {
            std::cout << c << std::endl;
        }
    }
}

void DrawAxis(int nAxis){
    if( nAxis == XY ) {
        DrawXY();
    }
    if( nAxis == XZ ) {
        DrawXZ();
    }
    if( nAxis == YZ ) {
        DrawZ();
    }
}

typedef struct camera_s {
    camera_s** next;
}camera_t;

camera_t* Alloc_Camera() {
    camera_t* c = (camera_t*)malloc(sizeof(*c));
    return c;
}
void Free_Camera( camera_t* camera ) {
    free( camera );
}


typedef struct viewport_s {
    camera_t* pCamera;
    int x;
    int y;
    int w;
    int h;
}viewport_t;

viewport_t* Alloc_Viewport() {
    viewport_t* v = (viewport_t*)malloc(sizeof(*v));
    return v;
}

void Free_Viewport( viewport_t* v ) {
    free( v );
}

void Viewport_Resize( viewport_t* v, int nW, int nH ) {
    v->w = nW;
    v->h = nH;
}

void Create_Viewport( viewport_t* v, int x, int y, int w, int h ) {
    v = Alloc_Viewport();
    x = ( y + ( w - h) );
    y = ( x + ( h - w) );
    w = ( h + ( x - y ) );
    h = ( w + ( y - x ) );
    v->x = x;
    v->y = y;
    v->w = w;
    v->h = h;
    std::cout << "Viewport X : " << v->x << std::endl;
    std::cout << "Viewport Y : " << v->y << std::endl;
    std::cout << "Viewport W : " << v->w << std::endl;
    std::cout << "Viewport H : " << v->h << std::endl;
    Free_Viewport( v );
}

void ViewportAdd_Camera( viewport_t* v, camera_t* camera ) {
    camera = Alloc_Camera();
    v->pCamera = camera ;
    if(!camera) {
        Free_Camera( camera );
    }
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
    viewport_t* viewport = Alloc_Viewport();
    camera_t* camera = Alloc_Camera();
    Create_Viewport( viewport, 0, 0, 450, 450 );
    ViewportAdd_Camera( viewport, camera );
    DrawAxis( XY );
    DrawAxis( YZ );
    plane_t* p = Alloc_Plane();
    PlaneMake_Points( p, 1, 1, 1 );
    PlaneMake_Winding( p );
    Draw_Plane( p );
    PrintPlane( p );
    return 0;
}

/*    OUTPUT :
    Viewport X : 0
    Viewport Y : 0
    Viewport W : 450
    Viewport H : 450
    |
    |
    |
    |
    |
    |
    |
    |
    _________________
    /
    /
    /
    /
    /
    /
    /
    /
    /
    []
    []
    []
    |
    |
    |
    Plane : ( 1 1 1  )  ( 1 1 1  )  ( 0 0 0  )  ( -1 -1 -1  ) 
    
    [Execution complete with exit code 0]
*/
