// RxVol.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"

#include "GLUTSceneContainer.h"
#include "Scene.h"




// 有了容器类GLUTSceneContainer，main函数就变得简单了（如果你看过其他使用glut进行编程的例子的话）
int main(int argc,char** argv)
{
	glutInit(&argc,argv);

	Scene* scene=new Scene; /// new一个Scene

    
    
	GLUTSceneContainer *mainWindow=GLUTSceneContainer::GetMainWindow();
	mainWindow->SetTitle("Test Window");
	mainWindow->SetScene(scene); /// 加入到容器mainWindow当中

    


	mainWindow->Create(100,100);

}
