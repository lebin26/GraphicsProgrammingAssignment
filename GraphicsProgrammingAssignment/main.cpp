#define WINDOW_TITLE L"OpenGL Window"

#include "main.hpp"

int index = 6;
bool holdSword = false;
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
		switch (wParam) {
		case VK_ESCAPE: PostQuitMessage(0); break;
		case '1': index = 1; break;
		case '2': index = 2; break;
		case '3': index = 3; break;
		case '4': index = 4; break;
		case '5': index = 5; break;
		case '6': index = 6; break;
		case 'S': holdSword = !holdSword; break;
		case VK_SHIFT: toggleProjectionMode(); break;
		case VK_SPACE: toggleLighting(); break;

		case VK_NUMPAD8: adjustLightPosition(0.0f, 0.5f, 0.0f); break;
		case VK_NUMPAD2: adjustLightPosition(0.0f, -0.5f, 0.0f); break;
		case VK_NUMPAD4: adjustLightPosition(-0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD6: adjustLightPosition(0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD9: adjustLightPosition(0.0f, 0.0f, 0.5f); break;
		case VK_NUMPAD3: adjustLightPosition(0.0f, 0.0f, -0.5f); break;

		case VK_UP: if (headUpDown > -20.0f) headUpDown -= 5.0f; break;
		case VK_DOWN: if (headUpDown < 20.0f) headUpDown += 5.0f; break;
		case VK_LEFT: if (headLeftRight > -45.0f) headLeftRight -= 5.0f; break;
		case VK_RIGHT: if (headLeftRight < 45.0f) headLeftRight += 5.0f; break;

		case 'Q': if (leftArmTurn < 20.0f) leftArmTurn += 5.0f; break;
		case 'E': if (leftArmTurn > -55.0f) leftArmTurn -= 5.0f; break;
		case 'A': if (leftLowerArmTurn < 70.0f) leftLowerArmTurn += 5.0f; break;
		case 'D': if (leftLowerArmTurn > -70.0f) leftLowerArmTurn -= 5.0f; break;
		case 'U': if (rightArmTurn > -20.0f) rightArmTurn -= 5.0f; break;
		case 'O': if (rightArmTurn < 55.0f) rightArmTurn += 5.0f; break;
		case 'J': if (rightLowerArmTurn > -70.0f) rightLowerArmTurn -= 5.0f; break;
		case 'L': if (rightLowerArmTurn < 70.0f) rightLowerArmTurn += 5.0f; break;

		default: 
			break;
		}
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
	applyViewportCamera();
	applyLighting();
	updateAnimation();
	glRotatef(getRotationAngle(), 0.0f, 1.0f, 0.0f);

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
	resizeViewport(800, 800);
	initializeLighting();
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
