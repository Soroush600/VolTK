/*
vtkWin32RenderWindowInteractor
自定义交互器
*/
#pragma once

#include <Windows.h>

class vtkWin32RenderWindow;

class vtkWin32RenderWindowInteractor
{
public:
    vtkWin32RenderWindowInteractor(void);
    ~vtkWin32RenderWindowInteractor(void);

    void SetRenderWindow(vtkWin32RenderWindow*);

    static LRESULT CALLBACK GLWindowProc(HWND hwnd, UINT msg, 
        WPARAM wParam, LPARAM lParam);

private:
    vtkWin32RenderWindow *win32Container;
};

