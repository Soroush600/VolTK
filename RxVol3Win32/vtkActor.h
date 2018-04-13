/*
vtkActor

*/
#pragma once

#include "vtkOpenGLPolyDataMapper.h"


class vtkOpenGLRenderer;

class vtkActor
{
public:
    vtkActor(void);
    ~vtkActor(void);

    void vtkOpenGLDraw();
    void SetMapper(vtkOpenGLPolyDataMapper*);
    void Render(vtkOpenGLRenderer*);

private:
    vtkOpenGLPolyDataMapper *Mapper;
};

