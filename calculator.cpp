#include <windows.h>
#include <stdio.h>
#include <stdlib.h>


#define ID_EDIT1 101
#define ID_EDIT2 102
#define ID_BTN_ADD 201
#define ID_BTN_SUB 202
#define ID_BTN_MUL 203
#define ID_BTN_DIV 204


HWND hEdit1, hEdit2;


LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
    switch(Message) {
       
        case WM_CREATE: {
           
            CreateWindow("STATIC", "Please input two numbers",
                         WS_VISIBLE | WS_CHILD,
                         20, 15, 200, 20, hwnd, NULL, NULL, NULL);

           
            hEdit1 = CreateWindow("EDIT", "",
                                  WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
                                  20, 40, 190, 20, hwnd, (HMENU)ID_EDIT1, NULL, NULL);

           
            hEdit2 = CreateWindow("EDIT", "",
                                  WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
                                  20, 70, 190, 20, hwnd, (HMENU)ID_EDIT2, NULL, NULL);

           
            CreateWindow("BUTTON", "+",
                         WS_VISIBLE | WS_CHILD | WS_BORDER,
                         20, 105, 40, 30, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);

           
            CreateWindow("BUTTON", "-",
                         WS_VISIBLE | WS_CHILD | WS_BORDER,
                         70, 105, 40, 30, hwnd, (HMENU)ID_BTN_SUB, NULL, NULL);

           
            CreateWindow("BUTTON", "*",
                         WS_VISIBLE | WS_CHILD | WS_BORDER,
                         120, 105, 40, 30, hwnd, (HMENU)ID_BTN_MUL, NULL, NULL);

           
            CreateWindow("BUTTON", "/",
                         WS_VISIBLE | WS_CHILD | WS_BORDER,
                         170, 105, 40, 30, hwnd, (HMENU)ID_BTN_DIV, NULL, NULL);

            break;
        }

       
        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            if (wmId >= ID_BTN_ADD && wmId <= ID_BTN_DIV) {
                char buf1[256], buf2[256], resBuf[256];

               
                GetWindowText(hEdit1, buf1, 256);
                GetWindowText(hEdit2, buf2, 256);

               
                double num1 = atof(buf1);
                double num2 = atof(buf2);
                double result = 0.0;

               
                switch (wmId) {
                    case ID_BTN_ADD:
                        result = num1 + num2;
                        break;
                    case ID_BTN_SUB:
                        result = num1 - num2;
                        break;
                    case ID_BTN_MUL:
                        result = num1 * num2;
                        break;
                    case ID_BTN_DIV:
                        if (num2 != 0) {
                            result = num1 / num2;
                        } else {
                            MessageBox(hwnd, "Cannot divide by zero!", "Error", MB_ICONERROR | MB_OK);
                            return 0;
                        }
                        break;
                }

               
                sprintf(resBuf, "%f", result);
                MessageBox(hwnd, resBuf, "Result", MB_OK);
            }
            break;
        }

       
        case WM_DESTROY: {
            PostQuitMessage(0);
            break;
        }

       
        default:
            return DefWindowProc(hwnd, Message, wParam, lParam);
    }
    return 0;
}


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc;
    HWND hwnd;
    MSG msg;

   
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "SimpleCalculator";

   
    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Window Class Registration Failed!", "Error", MB_ICONERROR);
        return 0;
    }

   
    hwnd = CreateWindowEx(
        0,
        wc.lpszClassName,
        "Simple Calculator",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 240, 200,
        NULL, NULL, hInstance, NULL
    );

   
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

   
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int) msg.wParam;
}
