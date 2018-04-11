// VolumeData.cpp
#include "StdAfx.h"
#include "VolumeData.h"
#include <malloc.h>

const VolumeData::DataType VolumeData::dtFloat32={true,true,32};
const VolumeData::DataType VolumeData::dtInt8={false,true,8};
const VolumeData::DataType VolumeData::dtUint8={false,false,8};
const VolumeData::DataType VolumeData::dtInt16={false,true,16};
const VolumeData::DataType VolumeData::dtUint16={false,false,16};
const VolumeData::DataType VolumeData::dtInt32={false,true,32};
const VolumeData::DataType VolumeData::dtUint32={false,false,32};

VolumeData::VolumeData()
{
	m_Dims[0]=m_Dims[1]=m_Dims[2]=0;
	m_Spacings[0]=m_Spacings[1]=m_Spacings[2]=1.0f;
	m_DataType=dtInt8;
	m_Data=0;
}

VolumeData::~VolumeData()
{
	Clean();
}

void VolumeData::Clean()
{
	if (m_Data)
	{
		free(m_Data);
		m_Data=0;
	}
}

void VolumeData::_allocate()
{
	Clean();
	m_Data=malloc((m_DataType.bitsPerSample>>3)*m_Dims[0]*m_Dims[1]*m_Dims[2]);
}


VolumeData::DataType VolumeData::GetDataType() const
{
	return m_DataType;
}

void VolumeData::SetDataType(DataType type)
{
	m_DataType=type;
}

void VolumeData::GetDimensions(int *dims) const
{
	dims[0]=m_Dims[0]; dims[1]=m_Dims[1]; dims[2]=m_Dims[2];
}

void VolumeData::SetDimensions(const int *dims)
{
	m_Dims[0]=dims[0]; m_Dims[1]=dims[1]; m_Dims[2]=dims[2];
}

void VolumeData::GetSpacings(float *spacings) const
{
	spacings[0]=m_Spacings[0]; spacings[1]=m_Spacings[1]; spacings[2]=m_Spacings[2];
}

void VolumeData::SetSpacings(const float *spacings)
{
	m_Spacings[0]=spacings[0]; m_Spacings[1]=spacings[1]; m_Spacings[2]=spacings[2];
}

void* VolumeData::GetData() const
{
	return m_Data;
}

template<typename T>
void t_GetMinMaxValue(T* data,unsigned size,double &minVal, double &maxVal)
{
	unsigned i;
	T min_v,max_v;
	min_v=max_v=*data;

	T* pData=data+1;

	for (i=1;i<size;i++,pData++)
	{
		if (min_v>*pData) min_v=*pData;
		if (max_v<*pData) max_v=*pData;
	}

	minVal=min_v;
	maxVal=max_v;
}

void VolumeData::GetMinMaxValue(double &minVal, double &maxVal)
{
	unsigned size=m_Dims[0]*m_Dims[1]*m_Dims[2];
	if (m_DataType.isFloat) t_GetMinMaxValue((float*)m_Data,size,minVal,maxVal);
	else if (m_DataType.isSigned)
	{
		if (m_DataType.bitsPerSample==8) t_GetMinMaxValue((char*)m_Data,size,minVal,maxVal);
		else if (m_DataType.bitsPerSample==16) t_GetMinMaxValue((short*)m_Data,size,minVal,maxVal);
		else if (m_DataType.bitsPerSample==32) t_GetMinMaxValue((int*)m_Data,size,minVal,maxVal);
	}
	else
	{
		if (m_DataType.bitsPerSample==8) t_GetMinMaxValue((unsigned char*)m_Data,size,minVal,maxVal);
		else if (m_DataType.bitsPerSample==16) t_GetMinMaxValue((unsigned short*)m_Data,size,minVal,maxVal);
		else if (m_DataType.bitsPerSample==32) t_GetMinMaxValue((unsigned int*)m_Data,size,minVal,maxVal);
	}
}

void VolumeData::WriteRawFile(FILE *fp) const
{
	if (m_Data)
	{
		fwrite(m_Data,m_DataType.bitsPerSample>>3,m_Dims[0]*m_Dims[1]*m_Dims[2],fp);
	}
}

void VolumeData::ReadRawFile(FILE *fp)
{
	_allocate();
	fread(m_Data,m_DataType.bitsPerSample>>3,m_Dims[0]*m_Dims[1]*m_Dims[2],fp);
}

void VolumeData::WriteStructuredFile(const char* filename) const
{
	if (m_Data)
	{
		FILE *fp;
		fp=fopen(filename,"wb");
		fwrite(m_Dims,sizeof(int),3,fp);
		fwrite(m_Spacings,sizeof(float),3,fp);
		fwrite(&m_DataType,sizeof(DataType),1,fp);
		fwrite(m_Data,m_DataType.bitsPerSample>>3,m_Dims[0]*m_Dims[1]*m_Dims[2],fp);
		fclose(fp);
	}
}

void VolumeData::ReadStructuredFile(const char* filename)
{
	FILE *fp;
	fp=fopen(filename,"rb");
	fread(m_Dims,sizeof(int),3,fp);
	fread(m_Spacings,sizeof(float),3,fp);
	fread(&m_DataType,sizeof(DataType),1,fp);
	_allocate();
	fread(m_Data,m_DataType.bitsPerSample>>3,m_Dims[0]*m_Dims[1]*m_Dims[2],fp);
	fclose(fp);

}