//一个抽象的“场景”类
#pragma once

class AbstractScene
{
public:
	AbstractScene(){}
	virtual ~AbstractScene(){}

	// 初始化，渲染，改变窗口大小，清理
	virtual void Init(){};
	virtual void Render()=0;
	virtual void Resize(int width, int height)=0;
	virtual void Destroy(){};

	// 下面各个接口中redisplay变量用来返回是否需要刷新屏幕的信息
	virtual void Keyboard ( unsigned char key, int x, int y, bool &redisplay) {}
	virtual void Speckey(int key, int x, int y, bool &redisplay) {}

	virtual void LButtonDown(int x, int y, bool &redisplay){}
	virtual void LButtonUp(int x, int y, bool &redisplay){}

	virtual void MButtonDown(int x, int y, bool &redisplay){}
	virtual void MButtonUp(int x, int y, bool &redisplay){}

	virtual void RButtonDown(int x, int y, bool &redisplay){}
	virtual void RButtonUp(int x, int y, bool &redisplay){}

	virtual void Wheel(int value, bool &redisplay){}

	virtual void MouseMove(int x, int y, bool &redisplay){}

};