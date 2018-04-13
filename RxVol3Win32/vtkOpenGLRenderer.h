// vtkOpenGLRenderer.h
#ifndef __Scene_h
#define __Scene_h

#include "vtkRenderer.h"
#include "Quaternion.h"

#include "vtkActor.h"

class vtkOpenGLRenderer : public vtkRenderer
{
public:
	vtkOpenGLRenderer();
	virtual ~vtkOpenGLRenderer();

	// 设置视场角大小
	void SetFovy(float fovy);

	// 设置旋转和放缩的交互精度，平移总是与鼠标保持同步，因此不需要单独设置一个精度参数。
	void SetRotateRadPerPixel(float radPerPixel) { m_RadPerPixel=radPerPixel;}
	float GetRotateRadPerPixel() { return m_RadPerPixel; }

	void SetScaleRatePerPixel(float scaleRatePerPixel) { m_ScaleRatePerPixel=scaleRatePerPixel;}
	float GetScaleRatePerPixel() { return m_ScaleRatePerPixel; }

	// 当前的参数
	void GetTranslate(float translate[3]);
	float GetScale() { return m_Scale;}
	const Quaternion& GetRotation() { return m_Rotation; }

	void SetTranslate(const float translate[3]);
	void SetScale(float scale);
	void SetRotation(const Quaternion& rotation);

	// 当前的矩阵
	const Matrix4x4& GetViewMatrix();
	const Matrix4x4& GetProjectionMatrix();

	// 初始Z向平移量，相机和世界原点的默认距离，可以看成一个外参数。
	float GetZTranslateBase() { return m_ZTranslateBase;}

	// 视口大小
	void GetViewPort(float* viewport) { viewport[0]=m_ViewPort[0]; viewport[1]=m_ViewPort[1];}

	// 视场角
	float GetFovy() {return m_Fovy;}

	// 消息响应
	virtual void Render();
	virtual void Resize(int width, int height);

	virtual void LButtonDown(int x, int y, bool &redisplay);
	virtual void LButtonUp(int x, int y, bool &redisplay);

	virtual void MButtonDown(int x, int y, bool &redisplay);
	virtual void MButtonUp(int x, int y, bool &redisplay);

	virtual void RButtonDown(int x, int y, bool &redisplay);
	virtual void RButtonUp(int x, int y, bool &redisplay);

	virtual void MouseMove(int x, int y, bool &redisplay);


    //  [4/13/2018 winston-pc]
    void AddActor(vtkActor *p);

protected:
	// 由子类具体绘制具体的内容
	virtual void RenderContent();
	// 由子类来估计目标的大小(用三个方向的包围盒表示)
	virtual void GetSize3D(float size3D[3]);
	void SetSize3DModified();
	// 下面两个变量用来在交互中记录参考点的鼠标位置，子类也可能用到，因此写成protected
	int m_OldMouseX,m_OldMouseY;

private:
	// 初始化
	void _calculateCamera();
	// 更新矩阵
	void _calculateMatrix();
	// 在交互中，记录参考点位置状态
	void _makeReference();

private:
	// 视口大小
	int m_ViewPort[2];

	// 视场角
	float m_Fovy;

	// 相机内参数，最近最远平面的距离
	float m_Near, m_Far;

	// 相机外参数,初始Z向平移量
	float m_ZTranslateBase;

	// 相机外参数, 平移，放缩，旋转
	float m_Translate[3];
	float m_Scale;
	Quaternion m_Rotation;

	// 更新标志
	bool m_NeedCalculateCamera; // 需不需要重新初始化？
	bool m_NeedCalculateMatrix; // 需不需要重新计算矩阵？

	// 矩阵
	Matrix4x4 m_ViewMatrix;
	Matrix4x4 m_ProjectionMatrix;

	////// 交互中用到的一些变量

	// 交互精度参数：旋转一个，放缩一个
	float m_RadPerPixel;
	float m_ScaleRatePerPixel;

	// 暂时记录参考点位置状态
	float m_OldTranslate[3];
	float m_OldScale;
	Quaternion m_OldRotation;  

	// 交互中的状态：正在旋转？放缩？平移？
	bool m_Rotating;
	bool m_Scaling;
	bool m_Moving;

    vtkActor *p_actor;
};

#endif