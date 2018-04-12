/*
vtkWin32RenderWindow
自定义win32 window
*/
#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>//数学相关？

class vtkRenderer; // 这个叫前向声明
class vtkWin32RenderWindowInteractor;

class vtkWin32RenderWindow
{
public:
    static vtkWin32RenderWindow* GetMainWindow(); 
    void SetSize(int width,int height);
    void GetSize(int &width,int &height) const;
    void SetTitle(const WCHAR* title);
    const WCHAR* GetTitle() const;

    // 下面两个函数是新加的
    void AddRenderer(vtkRenderer* scene);
    vtkRenderer* GetRenderer() const;

    void Create(int posX=0,int posY=0);

    void SetInteractor(vtkWin32RenderWindowInteractor*);
private:
    vtkWin32RenderWindow(void);
    ~vtkWin32RenderWindow(void);

    static vtkWin32RenderWindow *s_pMainWindow;
    static void Exit(int i);

    HINSTANCE hInstance;
    HINSTANCE hPrevInstance;
    LPSTR lpCmdLine;
    int nShowCmd;

    // 增加一个成员
    vtkRenderer *m_Scene;

    int m_Size[2];
    bool redis;
    WCHAR m_Title[1024];

    vtkWin32RenderWindowInteractor *win32_Interactor;
};

