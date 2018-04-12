#include "Win32SceneContainer.h"
#include "Scene.h"

#pragma comment(linker, "/entry:mainCRTStartup /subsystem:windows")
// 有了容器类GLUTSceneContainer，main函数就变得简单了（如果你看过其他使用glut进行编程的例子的话）
int main()
{
    Scene* scene=new Scene; /// new一个Scene

    Win32SceneContainer *mainWindow=Win32SceneContainer::GetMainWindow();
    mainWindow->SetTitle(L"Test Window");
    mainWindow->SetScene(scene); /// 加入到容器mainWindow当中
    mainWindow->Create(200,200);

    return 0;
}
