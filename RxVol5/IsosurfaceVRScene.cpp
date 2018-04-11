// IsosurfaceVRScene.cpp
#include "StdAfx.h"
#include "IsosurfaceVRScene.h"
#include "IsosurfaceRayCaster.h"
#include "TypicalRayProducer.h"
#include "VolumeData.h"

#include "GL/glew.h"

IsosurfaceVRScene::IsosurfaceVRScene()
{
	m_Data=NULL;
	m_BackgroundColor[0]=m_BackgroundColor[1]=m_BackgroundColor[2]=0.0f;

	m_RayCaster=new IsosurfaceRayCaster;
	m_RayProducer=new TypicalRayProducer;
}

IsosurfaceVRScene::~IsosurfaceVRScene()
{
	delete m_RayProducer;
	delete m_RayCaster;
}

void IsosurfaceVRScene::SetData(VolumeData *data)
{
	m_Data=data;
	SetSize3DModified();

	if (!data) return;

	int dims[3];
	float spacings[3];
	m_Data->GetDimensions(dims);
	m_Data->GetSpacings(spacings);

	// 将尺寸信息传递给光线生成模块
	m_RayProducer->SetVolSize(dims,spacings);
	// 为光线投射模块初始化采样距离
	m_RayCaster->SetSampleDistance(sqrt((spacings[0]*spacings[0]+spacings[1]*spacings[1]+spacings[2]*spacings[2]))/3);

	double minValue,maxValue;
	data->GetMinMaxValue(minValue,maxValue);
	// 为光线投射模块初始化等值面值
	m_RayCaster->SetIsovalue((float)(maxValue+minValue)*0.5f);

}

void IsosurfaceVRScene::SetBackGroundColor(float r,float g, float b)
{
	m_BackgroundColor[0]=r; m_BackgroundColor[1]=g; m_BackgroundColor[2]=b;
}

void IsosurfaceVRScene::GetBackGroundColor(float& r,float& g, float& b)
{
	r=m_BackgroundColor[0]; g=m_BackgroundColor[1]; b=m_BackgroundColor[2];
}

void IsosurfaceVRScene::SetIsovalue(float isovalue)
{
	m_RayCaster->SetIsovalue(isovalue);
}
float IsosurfaceVRScene::GetIsovalue()
{
	return m_RayCaster->GetIsovalue();
}
void IsosurfaceVRScene::SetSurfaceColor(float r,float g,float b)
{
	m_RayCaster->SetSurfaceColor(r,g,b);
}
void IsosurfaceVRScene::GetSurfaceColor(float &r,float &g,float &b)
{
	m_RayCaster->GetSurfaceColor(r,g,b);
}

void IsosurfaceVRScene::SetLightDirection(float x,float y,float z)
{
	m_RayCaster->SetLightDirection(x,y,z);
}
void IsosurfaceVRScene::SetLightIntensity(float intensity)
{
	m_RayCaster->SetLightIntensity(intensity);
}
void IsosurfaceVRScene::SetLightColor(float r,float g,float b)
{
	m_RayCaster->SetLightColor(r,g,b);
}
void IsosurfaceVRScene::SetAmbient(float value)
{
	m_RayCaster->SetAmbient(value);
}
float IsosurfaceVRScene::GetAmbient()
{
	return m_RayCaster->GetAmbient();
}
void IsosurfaceVRScene::SetDiffuse(float value)
{
	m_RayCaster->SetDiffuse(value);
}
float IsosurfaceVRScene::GetDiffuse()
{
	return m_RayCaster->GetDiffuse();
}
void IsosurfaceVRScene::SetSpecular(float value)
{
	m_RayCaster->SetSpecular(value);
}
float IsosurfaceVRScene::GetSpecular()
{
	return m_RayCaster->GetSpecular();
}
void IsosurfaceVRScene::SetSpecularPower(float value)
{
	m_RayCaster->SetSpecularPower(value);
}
float IsosurfaceVRScene::GetSpecularPower()
{
	return m_RayCaster->GetSpecularPower();
}

void IsosurfaceVRScene::Init()
{
	glewInit(); // 初始化glew
}

void IsosurfaceVRScene::Resize(int width, int height)
{
	Scene::Resize(width,height);
	m_RayProducer->SetViewPort(width,height); //为光线生成模块设置视口大小
}

void  IsosurfaceVRScene::SetSampleDistance(float sd)
{
	m_RayCaster->SetSampleDistance(sd);
}
float IsosurfaceVRScene::GetSampleDistance()
{
	return m_RayCaster->GetSampleDistance();
}

// 这里真正进入绘制代码，这个函数做一些openGL的状态设置
void IsosurfaceVRScene::RenderContent()
{
	glClearColor(m_BackgroundColor[0], m_BackgroundColor[1], m_BackgroundColor[2], 1.0f);
	glClearDepth(1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// 为光线产生模块设置矩阵
	m_RayProducer->SetViewMatrix(this->GetViewMatrix());
	m_RayProducer->SetProjectionMatrix(this->GetProjectionMatrix());

	// 计算光源方向并为光线投射模块设置。这里让光源永远对着正前方
	Matrix4x4 ivm=this->GetViewMatrix(); ivm.Inverse();
	m_RayCaster->SetLightDirection(-ivm[8],-ivm[9],-ivm[10]);

	// 调用绘制主控流程，如果绘制成功，则将结果显示在屏幕上
	if (_renderCore()) m_RayProducer->RenderImage();

}

// 由数据计算场景目标大小
void IsosurfaceVRScene::GetSize3D(float size[3])
{
	int dims[3];
	float spacings[3];
	if (m_Data)
	{
		m_Data->GetDimensions(dims);
		m_Data->GetSpacings(spacings);
	}

	size[0]=dims[0]*spacings[0];
	size[1]=dims[1]*spacings[1];
	size[2]=dims[2]*spacings[2];
}

// 后面的代码实现主控流程

// 首先把各个模块提供的核心函数包含进来，前面说过，核心函数的整合方式就是通过简单的包含
#include "SingleScalarVolume.core.h"
#include "IsosurfaceRayCaster.core.h"
#include "TypicalRayProducer.core.h"

bool IsosurfaceVRScene::_renderCore()
{
	// 进行各个模块绘制前的准备
	if (!SingleScalarVolumePrepare(m_Data)) return false;
	if (!IsosurfaceRayCasterPrepare(m_RayCaster)) return false;
	// 绘制：需求驱动意味着这里只要出发一个总的需求就可以了。
	GenerateImage(m_RayProducer);
	// 进行各个模块绘制后的清理
	SingleScalarVolumeClear();
	return true;
}