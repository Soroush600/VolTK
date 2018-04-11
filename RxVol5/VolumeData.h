// VolumeData.h

#ifndef _VolumeData_h
#define _VolumeData_h

#include <stdio.h>
class VolumeData
{
public:
	// 这里采用一个结构体来表示数据类型，将 char, unsigned char, short, unsigned short, int, unsigend int, float 按照isFloat, isSigned, bitsPersSample 三个要素来表示
	struct DataType
	{
		bool isFloat;
		bool isSigned;
		int bitsPerSample;
	};
	// 为每种数据类型定义一个常量，方便使用
	static const DataType dtFloat32,dtInt8,dtUint8,dtInt16,dtUint16,dtInt32,dtUint32;

	VolumeData();
	virtual ~VolumeData();

	void Clean();

	DataType GetDataType() const;
	void SetDataType(DataType type);

	void GetDimensions(int *dims) const;
	void SetDimensions(const int *dims);

	void GetSpacings(float *spacings) const;
	void SetSpacings(const float *spacings);

	void* GetData() const;

	// 由于经常要计算体数据的最大最小值，在此提供一个接口。
	void GetMinMaxValue(double &minVal, double &maxVal);

	// 有了下面几个函数就可以方便地从磁盘读取和向磁盘写入数据了。

	// 根据已经设置的Dimensions 和 Spacings 进行 Raw File 的读写。
	void WriteRawFile(FILE *fp) const;
	void ReadRawFile(FILE *fp);

	// 这里定义了一种文件格式，将Dimensions和Spacigns也一同保存在文件中，可以通过这两个函数读写
	void WriteStructuredFile(const char* filename) const;
	void ReadStructuredFile(const char* filename);


private:
	void _allocate();

	DataType m_DataType;

	int m_Dims[3];
	float m_Spacings[3];

	void *m_Data;

};

#endif