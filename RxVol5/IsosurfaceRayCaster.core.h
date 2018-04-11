// IsosurfaceRayCaster.core.h
#include "IsosurfaceRayCaster.h"
#include "Vector4.h"
#include "Vector3.h"

// 下面两个函数是由数据访问模块实现的，前面已经给出
static inline float GetScalarValue(Vector4 pos);
static inline Vector4 GetNormal(Vector4 pos);

// 全局静态变量，用来暂存绘制过程中所需的参数
static float sampleDistance;
static float isovalue;
static Vector4 baseColor;
static Vector3 ambient;
static Vector3 diffuse;
static Vector3 specular;
static float specular_power;
static Vector4 light_direction;
static float spec_threshold;

#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif

// 核心函数，取指定位置处的颜色，主要做的Phong Shading的工作
static inline Vector4 GetColor(const Vector4& pos,const Vector4& CameraDirection,bool increasing)
{
	float n_dot_l;
	float n_dot_h;
	Vector4 normal=GetNormal(pos);
	Vector3 k=ambient;
	Vector3 b;
	n_dot_l=normal*light_direction;
	if ((n_dot_l>0.0f && increasing) || (n_dot_l<0.0f && !increasing))
	{
		n_dot_l=n_dot_l>0?n_dot_l:-n_dot_l;
		k+=diffuse*n_dot_l;
		Vector4 HalfwayVector=light_direction+CameraDirection;
		HalfwayVector.Normalize();
		n_dot_h=normal*HalfwayVector;
		if (n_dot_h<0) n_dot_h=-n_dot_h;
		if (n_dot_h > spec_threshold)
		{
			b=specular*powf(n_dot_h,specular_power);
		}
	}
	Vector4 result=baseColor;
	result[0]=k[0]*result[0]+b[0];
	result[1]=k[1]*result[1]+b[1];
	result[2]=k[2]*result[2]+b[2];
	return result;
}

// 核心函数，控制整个一条光线的投射过程
static inline Vector4 CastRay(const Vector4& voxel_zero,const Vector4& voxel_unit,const Vector4& CameraDirection,float tnear,float tfar)
{
	float t=tnear;
	Vector4 pos=voxel_zero + voxel_unit * t;
	Vector4 voxel_step=voxel_unit*sampleDistance;

	// 以需求驱动的方式由数据访问模块取得第一个样本值
	float scalar1=GetScalarValue(pos);
	Vector4 pos1=pos;
	t += sampleDistance;
	pos += voxel_step;
	while(t<tfar)
	{
		// 以需求驱动的方式由数据访问模块取得样本值
		float scalar=GetScalarValue(pos);
		// 判断是否和等值面相交
		if ((scalar>=isovalue && scalar1<=isovalue) || (scalar<=isovalue && scalar1>=isovalue))
		{
			// 线性估计，得到交点
			Vector4 isoPos=(isovalue-scalar1)/(scalar-scalar1)*(pos-pos1)+pos1;
			return GetColor(isoPos,CameraDirection,scalar1<=isovalue);
		}
		scalar1=scalar;
		pos1=pos;
		t += sampleDistance;
		pos += voxel_step;
	}
	return Vector4(0.0f,0.0f,0.0f,0.0f);

}

// 绘制前的准备，由_renderCore在合适的时机调用
static bool IsosurfaceRayCasterPrepare(IsosurfaceRayCaster *RayCaster)
{
	if (!RayCaster) return false;

	//将参数拷贝到全局变量中

	sampleDistance=RayCaster->GetSampleDistance();
	isovalue=RayCaster->GetIsovalue();

	RayCaster->GetSurfaceColor(baseColor[0],baseColor[1],baseColor[2]);
	baseColor[3]=1.0f;

	float lightColor[3];
	RayCaster->GetLightColor(lightColor[0],lightColor[1],lightColor[2]);
	float LightIntensity=RayCaster->GetLightIntensity();

	lightColor[0]*=LightIntensity;
	lightColor[1]*=LightIntensity;
	lightColor[2]*=LightIntensity;

	float f_ambient=RayCaster->GetAmbient();

	ambient[0]=f_ambient*lightColor[0];
	ambient[1]=f_ambient*lightColor[1];
	ambient[2]=f_ambient*lightColor[2];

	float f_diffuse=RayCaster->GetDiffuse();

	diffuse[0]=f_diffuse*lightColor[0];
	diffuse[1]=f_diffuse*lightColor[1];
	diffuse[2]=f_diffuse*lightColor[2];

	float f_specular=RayCaster->GetSpecular();

	specular[0]=f_specular*lightColor[0];
	specular[1]=f_specular*lightColor[1];
	specular[2]=f_specular*lightColor[2];

	specular_power=RayCaster->GetSpecularPower();

	spec_threshold=powf(0.001f/max(max(specular[0],specular[1]),specular[2]),1.0f/specular_power);

	RayCaster->GetLightDirection(light_direction[0],light_direction[1],light_direction[2]);
	light_direction[3]=0.0f;

	return true;
}