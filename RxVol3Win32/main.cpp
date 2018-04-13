#include "vtkWin32RenderWindow.h"
#include "vtkOpenGLRenderer.h"

#include "vtkWin32RenderWindowInteractor.h"
#include "vtkActor.h"

#pragma comment(linker, "/entry:mainCRTStartup /subsystem:windows")
// 有了容器类GLUTSceneContainer，main函数就变得简单了（如果你看过其他使用glut进行编程的例子的话）
int main()
{
    vtkActor *pActor = new vtkActor;

    vtkOpenGLRenderer* scene=new vtkOpenGLRenderer; /// new一个Scene
    scene->AddActor(pActor);

    vtkWin32RenderWindowInteractor *pInt = new vtkWin32RenderWindowInteractor();

    vtkWin32RenderWindow *mainWindow=vtkWin32RenderWindow::GetMainWindow();     
    //pInt->SetRenderWindow(mainWindow); //BUG
    mainWindow->SetInteractor(pInt);
    mainWindow->SetTitle(L"VTK Window");
    mainWindow->AddRenderer(scene); /// 加入到容器mainWindow当中
    mainWindow->Create(200,200);

    return 0;
}
