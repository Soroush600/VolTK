// SingleScalarVolume.core.h

#include "VolumeData.h"
#include "Vector4.h"

// 抽象类，定义访问接口
class VolumeAccess
{
public:
	VolumeAccess(){}
	virtual ~VolumeAccess(){}

	// 访问数据原有的采样点
	virtual float GetScalarValue(int x,int y,int z)=0;
	// 插值访问
	virtual float GetScalarValue(Vector4 pos)=0;
	// 计算法向
	virtual Vector4 GetNormal(Vector4 pos)=0;
};

// 在模版类中具体实现不同数据类型的访问
template <typename T>
class T_VolumeAccess : public VolumeAccess
{
private:
	T* m_data;
	int m_dims[3];
	float m_spacings[3];
	int m_incs[3];
public: 
	T_VolumeAccess(void* data,const int* dims,const float* spacings)
	{
		m_data=(T*)data;
		m_dims[0]=dims[0];m_dims[1]=dims[1];m_dims[2]=dims[2];
		m_spacings[0]=spacings[0];m_spacings[1]=spacings[1];m_spacings[2]=spacings[2];

		m_incs[0]=1;
		m_incs[1]=m_dims[0];
		m_incs[2]=m_dims[0]*m_dims[1];

	}
	virtual ~T_VolumeAccess(){}

	virtual float GetScalarValue(int x,int y,int z)
	{
		return (float)m_data[x+(y+z*m_dims[1])*m_dims[0]];
	}

	virtual float GetScalarValue(Vector4 pos)
	{
		if (pos[0]<0 || pos[0]>=m_dims[0]-1 || pos[1]<0 || pos[1]>=m_dims[1]-1 || pos[2]<0 || pos[2]>=m_dims[2]-1) return 0.0f;

		float a,b,c,d;
		int ipos[3];
		float fpos1,fpos2;

		T* ptr=m_data;

		ipos[0]=(int)pos[0]; ipos[1]=(int)pos[1]; ipos[2]=(int)pos[2];
		ptr+=ipos[0]+ipos[1]*m_incs[1]+ipos[2]*m_incs[2];

		fpos2=pos[0]-ipos[0];
		fpos1=1.0f-fpos2;

		a=ptr[0]*fpos1+ptr[1]*fpos2;
		b=ptr[m_incs[1]]*fpos1+ptr[m_incs[1]+1]*fpos2;
		c=ptr[m_incs[2]]*fpos1+ptr[m_incs[2]+1]*fpos2;
		d=ptr[m_incs[1]+m_incs[2]]*fpos1+ptr[m_incs[1]+m_incs[2]+1]*fpos2;   

		fpos2=pos[1]-ipos[1];
		fpos1=1.0f-fpos2;

		a=a*fpos1+b*fpos2;
		c=c*fpos1+d*fpos2;

		fpos2=pos[2]-ipos[2];
		fpos1=1.0f-fpos2;

		return a*fpos1+c*fpos2;
	}

	virtual Vector4 GetNormal(Vector4 pos)
	{
		Vector4 curPos;
		Vector4 sample1,sample2;

		curPos=pos;
		curPos[0]-=1.0f;
		sample1[0]=this->GetScalarValue(curPos);
		curPos=pos;
		curPos[0]+=1.0f;
		sample2[0]=this->GetScalarValue(curPos);

		curPos=pos;
		curPos[1]-=1.0f;
		sample1[1]=this->GetScalarValue(curPos);
		curPos=pos;
		curPos[1]+=1.0f;
		sample2[1]=this->GetScalarValue(curPos);

		curPos=pos;
		curPos[2]-=1.0f;
		sample1[2]=this->GetScalarValue(curPos);
		curPos=pos;
		curPos[2]+=1.0f;
		sample2[2]=this->GetScalarValue(curPos);

		sample1[3]=0.0;
		sample2[3]=0.0;

		sample2=sample2-sample1;
		sample2[0]/=m_spacings[0];
		sample2[1]/=m_spacings[1];
		sample2[2]/=m_spacings[2];

		sample2.Normalize();

		return sample2;
	}

};

// static 表示va这个全局变量只在当前源文件中使用
static VolumeAccess *va;

// 用C语言的风格实现核心函数，也用了static这个关键字，表示函数只在当前源文件中使用（每次包含都是独立的）。inline表示尽可能使用内联方式编译，提高效率。

// 核心函数，取制定位置处的数据值 (恰好处于原样本点处的情况)
static inline float GetScalarValue(int x,int y,int z)
{
	if (va) return va->GetScalarValue(x,y,z); else return 0.0f;
}

// 核心函数，取制定位置处的数据值 (需要插值的情况)
static inline float GetScalarValue(Vector4 pos)
{
	if (va) return va->GetScalarValue(pos); else return 0.0f;
}

// 核心函数，取制定位置处的法向值
static inline Vector4 GetNormal(Vector4 pos)
{
	if (va) return va->GetNormal(pos); else return Vector4();
}

// 绘制前的准备 （主要是准备va）
static bool SingleScalarVolumePrepare(VolumeData *volume)
{
	if (!volume) return false;
	VolumeData::DataType type=volume->GetDataType();

	va=0;

	void *data;
	int dims[3];
	float spacings[3];
	data=volume->GetData();
	volume->GetDimensions(dims);
	volume->GetSpacings(spacings);

	// 根据不同的数据类型对va进行不同的实例化
	if (type.isFloat) va=new T_VolumeAccess<float>(data,dims,spacings);
	else if (type.isSigned)
	{
		if (type.bitsPerSample==8) va=new T_VolumeAccess<char>(data,dims,spacings);
		else if (type.bitsPerSample==16) va=new T_VolumeAccess<short>(data,dims,spacings);
		else if (type.bitsPerSample==32) va=new T_VolumeAccess<int>(data,dims,spacings);
	}
	else
	{
		if (type.bitsPerSample==8) va=new T_VolumeAccess<unsigned char>(data,dims,spacings);
		else if (type.bitsPerSample==16) va=new T_VolumeAccess<unsigned short>(data,dims,spacings);
		else if (type.bitsPerSample==32) va=new T_VolumeAccess<unsigned int>(data,dims,spacings);
	}

	return true;
}

// 绘制后的清理
static void SingleScalarVolumeClear()
{
	if (va) delete va;
}