// IsosurfaceVRScene.h

#ifndef __IsosurfaceVRScene_h
#define __IsosurfaceVRScene_h

#include "Scene.h"

class VolumeData;
class IsosurfaceRayCaster;
class TypicalRayProducer;

class IsosurfaceVRScene : public Scene
{
public:
	IsosurfaceVRScene();
	virtual ~IsosurfaceVRScene();

	// 数据访问部分并没专门实现接口类，由场景类直接管理数据
	void SetData(VolumeData *data);

	// 背景颜色——场景自身的参数
	void SetBackGroundColor(float r,float g, float b);
	void GetBackGroundColor(float& r,float& g,float& b);

	// 光线投射模块的参数
	void SetIsovalue(float isovalue);
	float GetIsovalue();

	void SetSurfaceColor(float r,float g,float b);
	void GetSurfaceColor(float &r,float &g,float &b);

	void SetLightDirection(float x,float y,float z);
	void SetLightIntensity(float intensity);
	void SetLightColor(float r,float g,float b);

	void SetAmbient(float value);
	float GetAmbient();

	void SetDiffuse(float value);
	float GetDiffuse();

	void SetSpecular(float value);
	float GetSpecular();

	void SetSpecularPower(float value);
	float GetSpecularPower();

	void  SetSampleDistance(float sd);
	float GetSampleDistance();

	// 处理初始化和改变大小的事件
	virtual void Init();
	virtual void Resize(int width, int height);

protected:
	// 重新实现由Scene抽象出的绘制场景内容函数，替换掉默认的彩色六面体
	virtual void RenderContent();
	virtual void GetSize3D(float size[3]);

private:
	// 绘制主控函数
	bool _renderCore();

	// 数据
	VolumeData* m_Data;
	// 光线投射接口对象
	IsosurfaceRayCaster* m_RayCaster;
	// 光线产生接口对象
	TypicalRayProducer* m_RayProducer;

	// 背景颜色
	float m_BackgroundColor[3];

};

#endif