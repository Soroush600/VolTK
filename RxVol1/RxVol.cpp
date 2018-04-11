// RxVol.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"

#include "GLUTSceneContainer.h"



// 有了容器类GLUTSceneContainer，main函数就变得简单了（如果你看过其他使用glut进行编程的例子的话）
int main(int argc,char** argv)
{
	glutInit(&argc,argv);

	GLUTSceneContainer *mainWindow=GLUTSceneContainer::GetMainWindow();
	mainWindow->SetTitle("Vol Window");
	mainWindow->Create(100,100);

}
