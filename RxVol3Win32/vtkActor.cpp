#include "vtkActor.h"
#include "GL/glut.h"

#include "vtkOpenGLRenderer.h"

vtkActor::vtkActor(void)
{
    this->Mapper = nullptr;
}


vtkActor::~vtkActor(void)
{
}
//
void vtkActor::Render(vtkOpenGLRenderer* ren)
{

}
//
void vtkActor::SetMapper(vtkOpenGLPolyDataMapper* temp_mapper)
{
    this->Mapper = temp_mapper;
}
//
void vtkActor::vtkOpenGLDraw()
{
    glBegin(GL_QUADS);

    glColor3f(1.0f,0.0f,0.0f);
    glVertex3f(-1.0f,-1.0f,-1.0f);
    glVertex3f(1.0f,-1.0f,-1.0f);
    glVertex3f(1.0f,1.0f,-1.0f);
    glVertex3f(-1.0f,1.0f,-1.0f);

    glColor3f(0.0f,1.0f,0.0f);
    glVertex3f(-1.0f,-1.0f,-1.0f);
    glVertex3f(-1.0f,1.0f,-1.0f);
    glVertex3f(-1.0f,1.0f,1.0f);
    glVertex3f(-1.0f,-1.0f,1.0f);

    glColor3f(0.0f,0.0f,1.0f);
    glVertex3f(-1.0f,-1.0f,-1.0f);
    glVertex3f(-1.0f,-1.0f,1.0f);
    glVertex3f(1.0f,-1.0f,1.0f);
    glVertex3f(1.0f,-1.0f,-1.0f);

    glColor3f(0.0f,1.0f,1.0f);
    glVertex3f(1.0f,1.0f,1.0f);
    glVertex3f(-1.0f,1.0f,1.0f);
    glVertex3f(-1.0f,-1.0f,1.0f);
    glVertex3f(1.0f,-1.0f,1.0f);

    glColor3f(1.0f,0.0f,1.0f);
    glVertex3f(1.0f,1.0f,1.0f);
    glVertex3f(1.0f,-1.0f,1.0f);
    glVertex3f(1.0f,-1.0f,-1.0f);
    glVertex3f(1.0f,1.0f,-1.0f);

    glColor3f(1.0f,1.0f,0.0f);
    glVertex3f(1.0f,1.0f,1.0f);
    glVertex3f(1.0f,1.0f,-1.0f);
    glVertex3f(-1.0f,1.0f,-1.0f);
    glVertex3f(-1.0f,1.0f,1.0f);

    glEnd();
}
