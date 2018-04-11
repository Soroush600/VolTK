// TypicalRayProducer.h

#ifndef __TypicalRayProducer_h
#define __TypicalRayProducer_h

#include "Matrix4x4.h"

class TypicalRayProducer
{
public:
	TypicalRayProducer();
	virtual ~TypicalRayProducer();

	void SetViewPort(int width,int height);  
	void SetVolSize(const int volDims[3],const float volSpacings[3]);
	void GetVolSize(int volDims[3], float volSpacings[3]);

	void SetViewMatrix(const Matrix4x4& ViewMatrix);
	void SetProjectionMatrix(const Matrix4x4& ProjectionMatrix);

	void UpdateMatrixAndBounds();

	// 两个关键矩阵
	const Matrix4x4& GetPixelsToModelMatrix() {return m_PixelsToModelMatrix;}
	const Matrix4x4& GetModelToVolumeMatrix() {return m_ModelToVolumeMatrix;}

	// 取包围盒信息
	void GetImageInUseSize(int imageSize[2]);
	void GetImageOrigin(int imageOrigin[2]);

	// 绘制后可以从这里以数组形式取回绘制结果
	float *GetImageData() { return m_ImageData; }

	// 把数组绘制到屏幕上
	void RenderImage();

private:
	// 计算矩阵
	void _calculateMatrix();
	// 计算包围盒
	bool _calculateBounds();

	int m_ViewPort[2];  // 总视口大小
	int m_VolDims[3]; // 体数据大小
	float m_VolSpacings[3]; // 体数据精度信息
	float m_VolSize[3]; // 体数据物理尺寸

	// 由场景得到的两个矩阵
	Matrix4x4 m_ViewMatrix;
	Matrix4x4 m_ProjectionMatrix;

	// 绘制时所关心的两个关键矩阵及其逆矩阵
	Matrix4x4 m_PixelsToModelMatrix;
	Matrix4x4 m_ModelToPixelsMatrix;

	Matrix4x4 m_ModelToVolumeMatrix;
	Matrix4x4 m_PixelsToViewMatrix;

	// 相机（观察点）位置
	Vector4 m_CameraPos;

	// 包围盒信息
	int m_ImageInUseSize[2];
	int m_ImageOrigin[2];

	// 图像数据 （仅储存包围盒内的部分）
	float *m_ImageData;

};

#endif