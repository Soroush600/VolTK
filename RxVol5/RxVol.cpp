// RxVol.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"

#include "GLUTSceneContainer.h" // 容器还是要有的
#include "IsosurfaceVRScene.h" // 要放到容器里的场景
#include "VolumeData.h" // 数据

int main(int argc,char** argv)
{
	glutInit(&argc,argv);

	VolumeData* data=new VolumeData;
	data->ReadStructuredFile("..//res//cthead.dat"); //读一个数据，这是需要事先准备好的

	IsosurfaceVRScene* scene=new IsosurfaceVRScene;
	scene->SetBackGroundColor(0.5f,0.5f,0.5f); // 设了一个灰色背景（默认是黑色的）
	//scene->SetData(data);

	GLUTSceneContainer *mainWindow=GLUTSceneContainer::GetMainWindow();
	mainWindow->SetTitle("Test Window");
	mainWindow->SetScene(scene);
	mainWindow->Create(100,100);

	return 0;
}