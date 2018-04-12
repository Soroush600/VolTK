#include "vtkWin32RenderWindow.h"

#include "vtkRenderer.h"
#include "vtkWin32RenderWindowInteractor.h"


#include "stdlib.h"
#include "stdio.h"
#include "string.h"

vtkWin32RenderWindow* vtkWin32RenderWindow::GetMainWindow()
{
    if (!s_pMainWindow)
        s_pMainWindow=new vtkWin32RenderWindow;
    return s_pMainWindow;
}

void vtkWin32RenderWindow::SetInteractor(vtkWin32RenderWindowInteractor*pInt)
{
    win32_Interactor = pInt;    
}

void vtkWin32RenderWindow::Create(int posX,int posY)
{
    //register window 注册一个窗口
    WNDCLASSEX wndclass;
    wndclass.cbClsExtra = 0;//0表示不需要额外的存储空间
    wndclass.cbSize	= sizeof(WNDCLASSEX);//表示结构体有多大
    wndclass.cbWndExtra = 0;
    wndclass.hbrBackground = NULL;
    wndclass.hCursor = LoadCursor(NULL,IDC_ARROW);//修改一个系统鼠标光标
    wndclass.hIcon = NULL;//大图标
    wndclass.hIconSm = NULL;//小图标
    wndclass.hInstance = hInstance;//程序实例
    //wndclass.lpfnWndProc = NULL;//widnows窗口事件获取 回调函数
    wndclass.lpfnWndProc = &win32_Interactor->GLWindowProc;//widnows窗口事件获取 用户自定义回调函数
    wndclass.lpszClassName = L"GLWindow";//注册一个名字
    wndclass.lpszMenuName = NULL;//菜单
    wndclass.style = CS_VREDRAW | CS_HREDRAW;//class style 水平重绘/垂直重绘
    ATOM atom = RegisterClassEx(&wndclass);//注册
    if (!atom)
    {
        return ;
    }
    //create window
    HWND hwnd = CreateWindowEx(NULL,
        L"GLWindow",//上面注册的名字
        m_Title,//显示在窗口左上角的文字
        WS_OVERLAPPEDWINDOW,//窗口风格
        posX,posY,
        m_Size[0],m_Size[1],//宽/高
        NULL,//父窗口
        NULL,//菜单
        hInstance,
        NULL);
    //create opengl render context
    HDC dc = GetDC(hwnd);
    PIXELFORMATDESCRIPTOR pfd;
    memset(&pfd,0,sizeof(PIXELFORMATDESCRIPTOR));
    pfd.nVersion = 1;
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.iLayerType = PFD_MAIN_PLANE;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;

    int pixelFormat = ChoosePixelFormat(dc,&pfd);
    SetPixelFormat(dc,pixelFormat,&pfd);

    HGLRC rc = wglCreateContext(dc);
    wglMakeCurrent(dc,rc);//setup opengl context complate//dc rc 作为当前渲染方式
    //opengl init
    if (m_Scene) m_Scene->Init();// 给Scene一个初始化的机会

    //glMatrixMode(GL_PROJECTION);//tell the gpu processer that i would select the project
    //gluPerspective(50.0f, 800.0f/600.0f, 1.0f, 1000.0f);//set some value to project
    //glMatrixMode(GL_MODELVIEW);//TELL ....model view matrix
    //glLoadIdentity();
    //gluLookAt(0.0 , 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0); //缩放窗口 
    //glClearColor(0.1,0.4,0.6,1.0);//set clear color for background

    // show window
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);    

    MSG msg;  

    while (true)//死循环 每一秒约60次（可能不同）
    {
        if (PeekMessage(&msg,//抓消息
            NULL,NULL,NULL,
            PM_REMOVE//抓到消息之后将其移除掉
            ))
        {
            if(msg.message==WM_QUIT)
            {
                break;
            }
            TranslateMessage(&msg);//如果不是呢？先转换成应用程序类型的消息
            DispatchMessage(&msg);//然后派发我自己
        }      


        if (s_pMainWindow->m_Scene) 
            s_pMainWindow->m_Scene->Render(); 

        SwapBuffers(dc);
    }
}


vtkWin32RenderWindow::vtkWin32RenderWindow(void)
{
    m_Scene=0;
    m_Size[0]=640;
    m_Size[1]=480;
    redis=false;

    win32_Interactor = new vtkWin32RenderWindowInteractor;
}

vtkWin32RenderWindow::~vtkWin32RenderWindow(void)
{

}

void vtkWin32RenderWindow::AddRenderer(vtkRenderer* scene)
{
    m_Scene=scene;
}

vtkRenderer* vtkWin32RenderWindow::GetRenderer() const
{
    return m_Scene;
}

void vtkWin32RenderWindow::SetSize(int width,int height)
{
    m_Size[0]=width;
    m_Size[1]=height;
}

void vtkWin32RenderWindow::GetSize(int &width,int &height) const
{
    width=m_Size[0];
    height=m_Size[1];
}

void vtkWin32RenderWindow::SetTitle(const WCHAR* title)
{
    wcscpy(m_Title,title);
}

const WCHAR* vtkWin32RenderWindow::GetTitle() const
{
    return m_Title;
}

vtkWin32RenderWindow* vtkWin32RenderWindow::s_pMainWindow=0;

void vtkWin32RenderWindow::Exit(int i)
{
    if (s_pMainWindow) delete s_pMainWindow;
    exit(i);
}