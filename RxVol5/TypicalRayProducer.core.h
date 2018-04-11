// TypicalRayProducer.core.h
#include "TypicalRayProducer.h"
 
// 这个函数由光线投射模块提供
static inline Vector4 CastRay(const Vector4& voxel_zero,const Vector4& voxel_unit,const Vector4& CameraDirection,float tnear,float tfar);
 
// 全局静态变量，用来暂存绘制过程中所需的参数
static Matrix4x4 P2MMatrix;
static Matrix4x4 M2VMatrix;
static int Volume_Dims[3];
 
static Vector4 EyePos;
 
#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif
 
#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif
 
// 一个核心函数，由像素位置计算光线原点、光线方向、相机方向、光线的远近参数值
static inline void ProduceRay(float pixX,float pixY, Vector4& voxel_zero,Vector4& voxel_unit, Vector4& CameraDirection, float& tnear, float& tfar)
{
     Vector4 model_pix=P2MMatrix*Vector4(pixX,pixY,0.0f);
     model_pix*=1.0f/model_pix[3];
 
     CameraDirection=model_pix-EyePos;
     CameraDirection.Normalize();
 
     voxel_zero=M2VMatrix*EyePos;
     voxel_unit=M2VMatrix*CameraDirection;
 
float t1,t2;
 
     t1=-voxel_zero[0]/voxel_unit[0];
     t2=(Volume_Dims[0]-1.0f-voxel_zero[0])/voxel_unit[0];
 
     float tminX=min(t1,t2);
     float tmaxX=max(t1,t2);
 
     t1=-voxel_zero[1]/voxel_unit[1];
     t2=(Volume_Dims[1]-1.0f-voxel_zero[1])/voxel_unit[1];
    
     float tminY=min(t1,t2);
     float tmaxY=max(t1,t2);
 
     t1=-voxel_zero[2]/voxel_unit[2];
     t2=(Volume_Dims[2]-1.0f-voxel_zero[2])/voxel_unit[2];
 
     float tminZ=min(t1,t2);
     float tmaxZ=max(t1,t2);
 
     tnear=max(max(tminX, tminY), max(tminX, tminZ));
     tnear=max(tnear,0.0f);
     tfar=min(min(tmaxX,tmaxY),min(tmaxX,tmaxZ));
 
 
}
 
// 包含的这个头文件是用来实现线程的，后面介绍
#include "SPMD.h"
 
// 线程入口，也可以说是一个核心函数，
void GenerateImage_MT(int NumberOfThreads , int ThreadID ,void* userData )
{
     TypicalRayProducer *RayProducer=(TypicalRayProducer *)userData;
 
     int imageSize[2];
     int imageOrigin[2];
 
     RayProducer->GetImageInUseSize(imageSize);
     RayProducer->GetImageOrigin(imageOrigin);
     float* image=RayProducer->GetImageData();
     if (!image) return;
 
     int i,j;
     // 生成这个线程所辖的各条光线
     for (j=imageOrigin[1];j<imageOrigin[1]+imageSize[1];j++)
     {
         for (i=imageOrigin[0]+ThreadID;i<imageOrigin[0]+imageSize[0];i+=NumberOfThreads)
         {
              Vector4 voxel_zero, voxel_unit, CameraDirection;
              float tnear,tfar;
              ProduceRay(i+0.5f,j+0.5f,voxel_zero,voxel_unit,CameraDirection,tnear,tfar);
              Vector4 value(0.0f,0.0f,0.0f,0.0f);
              if (tnear<tfar) value= CastRay(voxel_zero,voxel_unit,CameraDirection,tnear,tfar); // 以需求驱动的方式调用光线投射模块
              // 把计算结果汇总到图像数组当中
              float *pImage=image+(i-imageOrigin[0]+(j-imageOrigin[1])*imageSize[0])*4;
              pImage[0]=max(min(value[0],1.0f),0.0f);
              pImage[1]=max(min(value[1],1.0f),0.0f);
              pImage[2]=max(min(value[2],1.0f),0.0f);
              pImage[3]=max(min(value[3],1.0f),0.0f);
         }
     }
}
 
// 作为入口的核心函数，接受一个总的需求，即“生成图像”
static inline void GenerateImage(TypicalRayProducer *RayProducer)
{
     // 复制参数到全局变量
     if (!RayProducer) return;
     RayProducer->UpdateMatrixAndBounds();
     P2MMatrix=RayProducer->GetPixelsToModelMatrix();
     M2VMatrix=RayProducer->GetModelToVolumeMatrix();
     float Volume_Spacings[3];
     RayProducer->GetVolSize(Volume_Dims,Volume_Spacings);
 
     EyePos[0]=P2MMatrix[8]/P2MMatrix[11];
     EyePos[1]=P2MMatrix[9]/P2MMatrix[11];
     EyePos[2]=P2MMatrix[10]/P2MMatrix[11];
     EyePos[3]=1.0f;
 
     // 启动多线程，进行图像生成过程
     LaunchSPMD(GenerateImage_MT,RayProducer);
}