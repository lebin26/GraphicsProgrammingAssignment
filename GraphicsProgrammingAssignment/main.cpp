#define WINDOW_TITLE L"OpenGL Window"

#include "main.hpp"

int index = 6;
bool holdSword = false;
DWORD previousFrameTime = 0;
float rotationAngle = 0.0f;
float headUpDown = 0.0f;
float headLeftRight = 0.0f;
float leftArmTurn = 0.0f;
float leftLowerArmTurn = 0.0f;
float rightArmTurn = 0.0f;
float rightLowerArmTurn = 0.0f;

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg){
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE) PostQuitMessage(0);
		if (wParam == '1') index = 1;
		if (wParam == '2') index = 2;
		if (wParam == '3') index = 3;
		if (wParam == '4') index = 4;
		if (wParam == '5') index = 5;
		if (wParam == '6') index = 6;
		if (wParam == 'S') holdSword = !holdSword;

		if (wParam == VK_UP && headUpDown > -20.0f) headUpDown -= 5.0f;
		if (wParam == VK_DOWN && headUpDown < 20.0f) headUpDown += 5.0f;
		if (wParam == VK_LEFT && headLeftRight > -45.0f) headLeftRight -= 5.0f;
		if (wParam == VK_RIGHT && headLeftRight < 45.0f) headLeftRight += 5.0f;

		if (wParam == 'Q' && leftArmTurn < 20.0f) leftArmTurn += 5.0f;
		if (wParam == 'E' && leftArmTurn > -55.0f) leftArmTurn -= 5.0f;
		if (wParam == 'A' && leftLowerArmTurn < 70.0f) leftLowerArmTurn += 5.0f;
		if (wParam == 'D' && leftLowerArmTurn > -70.0f) leftLowerArmTurn -= 5.0f;

		if (wParam == 'U' && rightArmTurn > -20.0f) rightArmTurn -= 5.0f;
		if (wParam == 'O' && rightArmTurn < 55.0f) rightArmTurn += 5.0f;
		if (wParam == 'J' && rightLowerArmTurn > -70.0f) rightLowerArmTurn -= 5.0f;
		if (wParam == 'L' && rightLowerArmTurn < 70.0f) rightLowerArmTurn += 5.0f;
		break;

	default:
		break;
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}

bool initPixelFormat(HDC hdc)
{
	PIXELFORMATDESCRIPTOR pfd;
	ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.cAlphaBits = 8;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.cStencilBits = 0;
	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;
	pfd.iLayerType = PFD_MAIN_PLANE;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	int n = ChoosePixelFormat(hdc, &pfd);
	if (SetPixelFormat(hdc, n, &pfd))
	{
		return true;
	}
	else
	{
		return false;
	}
}


void display()
{
	glClearColor(0, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	const DWORD currentFrameTime = GetTickCount();
	float deltaSeconds = 0.0f;
	if (previousFrameTime != 0) {
		deltaSeconds = (currentFrameTime - previousFrameTime) / 1000.0f;
		updateAnimation(deltaSeconds);
	}
	previousFrameTime = currentFrameTime;
	rotationAngle += 20.0f * deltaSeconds;
	if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
	glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);

	switch (index) {
	case 1:
		glColor3f(0.78f, 0.80f, 0.84f);
		drawSword();
		break;
	case 2:
		drawHead();
		break;
	case 3:
		drawBody();
		break;
	case 4:
		drawArms();
		break;
	case 5:
		drawLegs();
		break;
	case 6:
		drawOrbitingSwords();
		drawCharacter();
		break;
		default:
			break;
	}
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow)
{
	WNDCLASSEX wc;
	ZeroMemory(&wc, sizeof(WNDCLASSEX));
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hInstance = GetModuleHandle(NULL);
	wc.lpfnWndProc = WindowProcedure;
	wc.lpszClassName = WINDOW_TITLE;
	wc.style = CS_HREDRAW | CS_VREDRAW;
	if (!RegisterClassEx(&wc)) return false;
	HWND hWnd = CreateWindow(WINDOW_TITLE, WINDOW_TITLE, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 800, 800, NULL, NULL, wc.hInstance, NULL);
	HDC hdc = GetDC(hWnd);
	initPixelFormat(hdc);
	HGLRC hglrc = wglCreateContext(hdc);
	if (!wglMakeCurrent(hdc, hglrc)) return false;
	ShowWindow(hWnd, nCmdShow);
	MSG msg;
	ZeroMemory(&msg, sizeof(msg));
	while (true)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		display();
		SwapBuffers(hdc);
	}
	UnregisterClass(WINDOW_TITLE, wc.hInstance);
	return true;
}
