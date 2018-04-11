#pragma once

#include "GL\glut.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"



// 这个地方下次才会用到，扩展了glut的滚轮功能
#if !defined(GLUT_WHEEL_UP)
#  define GLUT_WHEEL_UP   3
#  define GLUT_WHEEL_DOWN 4
#endif

// 开始定义我们的容器
class GLUTSceneContainer
{
public:
	// 还记得我们是单窗口吧，就从这里返回窗口的单例
	static GLUTSceneContainer* GetMainWindow()
	{
		if (!s_pMainWindow)
			s_pMainWindow=new GLUTSceneContainer;
		return s_pMainWindow;
	}

	void SetSize(int width,int height)
	{
		m_Size[0]=width;
		m_Size[1]=height;
	}
	void GetSize(int &width,int &height) const
	{
		width=m_Size[0];
		height=m_Size[1];
	}
	void SetTitle(const char* title)
	{
		strcpy(m_Title,title);
	}
	const char* GetTitle() const
	{
		return m_Title;
	}
	// 窗口创建的一大串都放在这里了哦！
	void Create(int posX=0,int posY=0)
	{
		glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
		glutInitWindowPosition(posX,posY);
		glutInitWindowSize(m_Size[0],m_Size[1]);
		m_WindowID=glutCreateWindow(m_Title);
		if (m_FullScreen) glutFullScreen();
		// 设置用来处理各种事件的回调函数，这些事件一少部分由容器处理，大部分要有容器内的场景处理
		glutDisplayFunc(s_display); // 每次用来刷新的
		glutKeyboardFunc(s_keyboard); // 键盘按下的
		glutSpecialFunc(s_speckey); // 特殊键按下的
		glutReshapeFunc(s_reshape); // 窗口大小改变的
		glutMouseFunc(s_mouse); // 鼠标事件
		glutMotionFunc(s_motion); // 鼠标移动事件
		glutMainLoop(); // 其实吧，这个循环一进直到程序退出就再没有出来过。
	}

	// 回调函数的实现，稍稍做一些初步的处理，其他的将来留给场景来做，我们还没有场景呢，所以先留些空白吧。
	static void s_display()
	{
		glutSwapBuffers();
	}
	static void s_keyboard ( unsigned char key, int x, int y)
	{
		if (key==27) Exit(0);
	}
	static void s_speckey(GLint key, GLint x, GLint y)
	{

	}
	static void s_reshape(int width, int height)
	{

	}
	static void s_mouse(int button, int state, int x, int y)
	{

	}
	static void s_motion(int x, int y)
	{
	}

private:
	// 写单例的时候，构造和析构要放在private里哦！
	GLUTSceneContainer()
	{
		m_Size[0]=640;
		m_Size[1]=480;
		m_Title[0]=0;
		m_FullScreen=false;
		m_WindowID=0;
	}
	virtual ~GLUTSceneContainer()
	{
	}
	static GLUTSceneContainer *s_pMainWindow;
	static void Exit(int i)
	{
		if (s_pMainWindow) delete s_pMainWindow;
		exit(i);
	}

	char m_Title[1024];
	int m_Size[2];
	bool m_FullScreen;
	int m_WindowID;


};

GLUTSceneContainer* GLUTSceneContainer::s_pMainWindow=0;