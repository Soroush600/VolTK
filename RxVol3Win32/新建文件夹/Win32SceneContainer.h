#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>//数学相关？

class AbstractScene; // 这个叫前向声明
class Win32SceneContainer
{
public:
    static Win32SceneContainer* GetMainWindow(); 
    void SetSize(int width,int height);
    void GetSize(int &width,int &height) const;
    void SetTitle(const WCHAR* title);
    const WCHAR* GetTitle() const;

    // 下面两个函数是新加的
    void SetScene(AbstractScene* scene);
    AbstractScene* GetScene() const;

    void Create(int posX=0,int posY=0);
private:
    Win32SceneContainer(void);
    ~Win32SceneContainer(void);

    static Win32SceneContainer *s_pMainWindow;
    static void Exit(int i);

    HINSTANCE hInstance;
    HINSTANCE hPrevInstance;
    LPSTR lpCmdLine;
    int nShowCmd;

    // 增加一个成员
    AbstractScene *m_Scene;

    int m_Size[2];
    bool redis;
    WCHAR m_Title[1024];

};

