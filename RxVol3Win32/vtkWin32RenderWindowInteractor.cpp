#include "vtkWin32RenderWindowInteractor.h"

#include "vtkWin32RenderWindow.h"
#include "vtkRenderer.h"
#include "stdlib.h"
#include "stdio.h"
#include "string.h"

vtkWin32RenderWindowInteractor::vtkWin32RenderWindowInteractor(void)
{
}


vtkWin32RenderWindowInteractor::~vtkWin32RenderWindowInteractor(void)
{
}
//
void vtkWin32RenderWindowInteractor::SetRenderWindow(vtkWin32RenderWindow*container)
{
    win32Container->SetInteractor(this);
}
//callback
LRESULT CALLBACK vtkWin32RenderWindowInteractor::GLWindowProc(HWND hwnd, UINT msg, 
                WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_LBUTTONDOWN:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            printf("push on me %d,%d\n",x,y);
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->LButtonDown(x,y,redis);
        }
        break;
    case WM_LBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->LButtonUp(x,y,redis);
        }
        break;
    case WM_RBUTTONDOWN:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->RButtonDown(x,y,redis);
        }
        break;
    case WM_RBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->RButtonUp(x,y,redis);
        }
        break;
    case WM_MBUTTONDOWN:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->MButtonDown(x,y,redis);
        }
        break;
    case WM_MBUTTONUP:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->MButtonUp(x,y,redis);
        }        
        break;
    case WM_MOUSEWHEEL:
        {
            bool redis=false;
            if (wParam>0)
            {
                if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                    vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->Wheel(+1,redis);
            }
            else
            {
                if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                    vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->Wheel(-1,redis);
            }
        }        
        break;
    case WM_MOUSEMOVE:
        {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            bool redis=false;
            if ( vtkWin32RenderWindow::GetMainWindow()->GetRenderer()) 
                vtkWin32RenderWindow::GetMainWindow()->GetRenderer()->MouseMove(x,y,redis);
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