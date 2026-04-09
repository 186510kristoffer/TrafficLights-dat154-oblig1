// TrafficLights.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "TrafficLights.h"
#include <vector>
using namespace std;

#define MAX_LOADSTRING 100


// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

int vinduBredde = 0, vinduHoyde = 0;
int veiBredde = 100;
int kryssTopp = 0, kryssBunn = 0, kryssHoyre = 0, kryssVenstre = 0;
int stoppLinjeHorisontal = 0, stoppLinjeVertikal = 0;

int lys1_x, lys1_y;
int lys2_x, lys2_y;

const int LYS_BREDDE = 60;
const int LYS_HOYDE = 175;

int state = 1;

int bilLengde = 40;
int bilBredde = 20;
int bilHastighet=10;

struct Bil {
    int x;
    int y;
    int retning;
    bool inniKrysset;

    int front() {
        if (retning == 0) return x + bilLengde;
        if (retning == 1) return y + bilLengde;
        return 0;
    }
};

vector<Bil> biler;

BOOLEAN light1isRed(int state) { return state >= 30 && state < 80; }

BOOLEAN light1isGreen(int state) { return state >= 10 && state < 20; }

BOOLEAN light1isYellow(int state) { return (state >= 20 && state < 30) || state >= 80; }

BOOLEAN light2isRed(int state) { return (state < 40 || state >= 70); }

BOOLEAN light2isYellow(int state) { return ((state >= 40 && state < 50) || (state >= 60 && state < 70)); }

BOOLEAN light2isGreen(int state) { return(state >= 50 && state < 60); }


bool bilForan(int index) {
    for (int j = 0; j < biler.size(); j++) {
        if (index == j) continue;

        if (biler[index].retning == biler[j].retning) {
            if (biler[index].retning == 0) {
                int avstand = biler[j].x - biler[index].front();
                if (avstand > 0 && avstand < 20) return true;
            }
            
            else if (biler[index].retning == 1) {
                int avstand = biler[j].y - biler[index].front();
                if (avstand > 0 && avstand < 20) return true;
            }
        }
    }
    return false;
}

bool skalStoppe(Bil& b) {
    if (b.inniKrysset) return false;

    if (b.retning == 0) {
        bool vedLinje = (b.front() >= stoppLinjeHorisontal - bilHastighet) && (b.front() <= stoppLinjeHorisontal + bilHastighet);
        bool lysSierStopp = light1isRed(state);

        if (vedLinje && lysSierStopp) return true;
    }
    else if (b.retning == 1) {
        bool vedLinje = (b.front() >= stoppLinjeVertikal - bilHastighet) && (b.front() <= stoppLinjeVertikal + bilHastighet);
        bool lysSierStopp = light2isRed(state);

        if (vedLinje && lysSierStopp) return true;
    }
    return false;
}

void flyttBil() {
    for (int i = 0; i < biler.size(); i++) {

        if (bilForan(i)) {
            continue;
        }

        if (skalStoppe(biler[i])) {
            continue;
        }

        if (biler[i].retning == 0) {
            biler[i].x += bilHastighet;
            if (biler[i].x > kryssVenstre) biler[i].inniKrysset = true;
        }
        else if (biler[i].retning == 1) {
            biler[i].y += bilHastighet;
            if (biler[i].y > kryssTopp) biler[i].inniKrysset = true;
        }
    }
}

void beregnGeometri(HWND hWnd) {
    RECT rect;
    GetClientRect(hWnd, &rect);
    vinduBredde = rect.right;
    vinduHoyde = rect.bottom;

    int senterX = vinduBredde / 2;
    int senterY = vinduHoyde / 2;

    int halvVei = veiBredde / 2;

    kryssVenstre = senterX - halvVei;
    kryssHoyre = senterX + halvVei;

    kryssTopp = senterY - halvVei;
    kryssBunn = senterY + halvVei;

    stoppLinjeHorisontal = kryssVenstre - 10;
    stoppLinjeVertikal = kryssTopp - 10;

    lys1_x = kryssVenstre - LYS_BREDDE - 10;
    lys1_y = kryssTopp - LYS_HOYDE - 10;

    lys2_x = kryssHoyre + 10;
    lys2_y = kryssTopp - LYS_BREDDE - 10;
}

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_TRAFFICLIGHTS, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_TRAFFICLIGHTS));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TRAFFICLIGHTS));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_TRAFFICLIGHTS);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}


//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;

    case WM_CREATE:
        SetTimer(hWnd, 1, 100, NULL);
        beregnGeometri(hWnd);
        break;


    case WM_TIMER:
        state++;
        if (state > 89)
            state = 10;

        flyttBil();

        InvalidateRect(hWnd, NULL, TRUE);
        break;
    
    case WM_SIZE:
        beregnGeometri(hWnd);
        break;

    case WM_LBUTTONDOWN:
    {
        Bil nyBil;
        nyBil.retning = 0; 
        nyBil.x = -bilLengde; 
        nyBil.y = kryssTopp + (veiBredde / 2) - (bilBredde / 2);
        nyBil.inniKrysset = false;
        biler.push_back(nyBil);
    }
    break;

    case WM_RBUTTONDOWN:
    {
        Bil nyBil;
        nyBil.retning = 1;
        nyBil.y = -bilLengde;
        nyBil.x = kryssVenstre + (veiBredde / 2) - (bilBredde / 2);
        nyBil.inniKrysset = false;
        biler.push_back(nyBil);
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        HBRUSH blue = CreateSolidBrush(RGB(0, 0, 255));
        HBRUSH black = CreateSolidBrush(RGB(10, 10, 10));
        HBRUSH veiFarge = CreateSolidBrush(RGB(140, 140, 140));
        HBRUSH grey = CreateSolidBrush(RGB(90, 90, 90));
        HBRUSH red = CreateSolidBrush(RGB(255, 0, 0));
        HBRUSH yellow = CreateSolidBrush(RGB(255, 255, 0));
        HBRUSH green = CreateSolidBrush(RGB(0, 255, 0));

        HGDIOBJ hOrg = SelectObject(hdc, veiFarge);

        Rectangle(hdc, 0, kryssTopp, vinduBredde, kryssBunn);
        Rectangle(hdc, kryssVenstre, 0, kryssHoyre, vinduHoyde);

        //lys1
        SelectObject(hdc, black);
        Rectangle(hdc, lys1_x, lys1_y, lys1_x + LYS_BREDDE, lys1_y + LYS_HOYDE);

        if (light1isRed(state)) 
            SelectObject(hdc, red);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys1_x + 5, lys1_y + 5, lys1_x + 55, lys1_y + 55);

        if (light1isYellow(state))
            SelectObject(hdc, yellow);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys1_x + 5, lys1_y + 60, lys1_x + 55, lys1_y + 110);

        if (light1isGreen(state)) 
            SelectObject(hdc, green);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys1_x + 5, lys1_y + 115, lys1_x + 55, lys1_y + 165);


        //lys2
        SelectObject(hdc, black);
        Rectangle(hdc, lys2_x, lys2_y, lys2_x + LYS_HOYDE, lys2_y + LYS_BREDDE);

        if (light2isRed(state)) 
            SelectObject(hdc, red);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys2_x + 5, lys2_y + 5, lys2_x + 55, lys2_y + 55);

        if (light2isYellow(state)) 
            SelectObject(hdc, yellow);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys2_x + 60, lys2_y + 5, lys2_x + 110, lys2_y + 55);

        if (light2isGreen(state)) 
            SelectObject(hdc, green);
        else 
            SelectObject(hdc, grey);
        Ellipse(hdc, lys2_x + 115, lys2_y + 5, lys2_x + 165, lys2_y + 55);

        SelectObject(hdc, blue);
        for (int i = 0; i < biler.size(); i++) {
            if (biler[i].retning == 0) {
                Rectangle(hdc, biler[i].x, biler[i].y, biler[i].x + bilLengde, biler[i].y + bilBredde);
            }
            else {
                Rectangle(hdc, biler[i].x, biler[i].y, biler[i].x + bilBredde, biler[i].y + bilLengde);
            }
        }

        SelectObject(hdc, hOrg);
        DeleteObject(blue);
        DeleteObject(black);
        DeleteObject(veiFarge);
        DeleteObject(grey);
        DeleteObject(red);
        DeleteObject(yellow);
        DeleteObject(green);

        EndPaint(hWnd, &ps);
    }
    break;

        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
