// IsosurfaceRayCaster.h
#ifndef __IsosurfaceRayCaster_h
#define __IsosurfaceRayCaster_h

#include "Matrix4x4.h"

class IsosurfaceRayCaster
{
public:
	IsosurfaceRayCaster();
	virtual ~IsosurfaceRayCaster();

	// 采样间距
	void  SetSampleDistance(float sd) {m_SampleDistance = sd;}
	float GetSampleDistance() { return m_SampleDistance;}

	// 等值面值
	void SetIsovalue(float isovalue) {m_Isovalue=isovalue;}
	float GetIsovalue() { return m_Isovalue;}

	// 等值面颜色
	void SetSurfaceColor(float r,float g,float b);
	void GetSurfaceColor(float &r,float &g,float &b);

	// 光源方向、强度、颜色
	void SetLightDirection(float x,float y,float z);
	void GetLightDirection(float &x,float &y,float &z);
	void SetLightIntensity(float intensity){m_LightIntensity=intensity;}
	float GetLightIntensity() {return m_LightIntensity;}
	void SetLightColor(float r,float g,float b);
	void GetLightColor(float &r,float &g, float &b);

	// 环境反射强度
	void SetAmbient(float value) { m_Ambient = value; }
	float GetAmbient() { return m_Ambient; }

	//漫反射强度
	void SetDiffuse(float value) { m_Diffuse = value; }
	float GetDiffuse() { return m_Diffuse; }

	//镜面反射强度
	void SetSpecular(float value) { m_Specular = value; }
	float GetSpecular() { return m_Specular; }

	//镜面反射幂参数（聚集度）
	void SetSpecularPower(float value)   { m_SpecularPower = value; }
	float GetSpecularPower() { return m_SpecularPower; } 

	// 下面的接口允许交互地改变光线方向
	void MakeReference();
	void RotateLightDirection(const Matrix4x4& matrix);

private:
	// 等值面值
	float m_Isovalue;
	// 表面颜色
	float m_SurfaceColor[3];
	// 光线方向
	Vector4 m_LightDirection;
	// 老的光线方向 （RotateLightDirection用到）
	Vector4 m_OldLightDirection;
	// 光源强度
	float m_LightIntensity;
	// 光源颜色
	float m_LightColor[3];

	// 环境反射强度
	float m_Ambient;
	//漫反射强度
	float m_Diffuse;
	//镜面反射强度
	float m_Specular;
	//镜面反射幂参数（聚集度）
	float m_SpecularPower;
	// 采样间距
	float m_SampleDistance;
};

#endif