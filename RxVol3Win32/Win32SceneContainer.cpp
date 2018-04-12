#include "Win32SceneContainer.h"

#include "AbstractScene.h"

#include "stdlib.h"
#include "stdio.h"
#include "string.h"

Win32SceneContainer* Win32SceneContainer::GetMainWindow()
{
    if (!s_pMainWindow)
        s_pMainWindow=new Win32SceneContainer;
    return s_pMainWindow;
}

//callback
LRESULT CALLBACK GLWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_LBUTTONDOWN:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            printf("push on me %d,%d\n",x,y);
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->LButtonDown(x,y,redis);
        }
        break;
    case WM_LBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->LButtonUp(x,y,redis);
        }
        break;
    case WM_RBUTTONDOWN:
        {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        bool redis=false;
        if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
            Win32SceneContainer::GetMainWindow()->GetScene()->RButtonDown(x,y,redis);
        }
        break;
    case WM_RBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->RButtonUp(x,y,redis);
        }
        break;
    case WM_MBUTTONDOWN:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->MButtonDown(x,y,redis);
        }
        break;
    case WM_MBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->MButtonUp(x,y,redis);
        }        
        break;
    case WM_MOUSEWHEEL:
        {
            bool redis=false;
            if (wParam>0)
            {
                if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                    Win32SceneContainer::GetMainWindow()->GetScene()->Wheel(+1,redis);
            }
            else
            {
                if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                    Win32SceneContainer::GetMainWindow()->GetScene()->Wheel(-1,redis);
            }
        }        
        break;
    case WM_MOUSEMOVE:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( Win32SceneContainer::GetMainWindow()->GetScene()) 
                Win32SceneContainer::GetMainWindow()->GetScene()->MouseMove(x,y,redis);
        }
        break;
    case WM_CLOSE:
        PostQuitMessage(0);//
        break;
    default:
        break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);//用windows系统默认消息处理函数
}

void Win32SceneContainer::Create(int posX,int posY)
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
    wndclass.lpfnWndProc = &GLWindowProc;//widnows窗口事件获取 用户自定义回调函数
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


Win32SceneContainer::Win32SceneContainer(void)
{
    m_Scene=0;
    m_Size[0]=640;
    m_Size[1]=480;
    redis=false;
}

Win32SceneContainer::~Win32SceneContainer(void)
{

}

void Win32SceneContainer::SetScene(AbstractScene* scene)
{
    m_Scene=scene;
}

AbstractScene* Win32SceneContainer::GetScene() const
{
    return m_Scene;
}

void Win32SceneContainer::SetSize(int width,int height)
{
    m_Size[0]=width;
    m_Size[1]=height;
}

void Win32SceneContainer::GetSize(int &width,int &height) const
{
    width=m_Size[0];
    height=m_Size[1];
}

void Win32SceneContainer::SetTitle(const WCHAR* title)
{
    wcscpy(m_Title,title);
}

const WCHAR* Win32SceneContainer::GetTitle() const
{
    return m_Title;
}

Win32SceneContainer* Win32SceneContainer::s_pMainWindow=0;

void Win32SceneContainer::Exit(int i)
{
    if (s_pMainWindow) delete s_pMainWindow;
    exit(i);
}