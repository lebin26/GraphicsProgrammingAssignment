#define WINDOW_TITLE L"OpenGL Window"

#include "main.hpp"
#include "textureManager.hpp"

bool holdSword = true;
bool holdSpear = false;
float headUpDown = 0.0f;
float headLeftRight = 0.0f;
float leftArmTurn = 0.0f;
float leftLowerArmTurn = 0.0f;
float rightArmTurn = 0.0f;
float rightLowerArmTurn = 0.0f;

// Positive elbow rotation lowers the hand and swings it toward the torso.
static constexpr float maxForearmLowerAngle = 25.0f;
static constexpr float minForearmAngle = -70.0f;

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
	break;

	case WM_LBUTTONDOWN:
		if ((holdSword || holdSpear) && !isBowing()) {
			startSwordSwing();
		}
		return 0;

	case WM_RBUTTONDOWN:
		if ((holdSword || holdSpear) && !isBowing()) {
			startSwordBlock();
		}
		return 0;

	case WM_KEYUP:
		if (wParam == 'R') {
			setCameraRotationHeld(false);
		}
		return 0;

	case WM_KILLFOCUS:
		setCameraRotationHeld(false);
		return 0;

	case WM_KEYDOWN:
		switch (wParam) {
		case VK_ESCAPE: PostQuitMessage(0); break;
		case '7': setSkyTime(SkyTime::Day); break;
		case '8': setSkyTime(SkyTime::Dusk); break;
		case '9': setSkyTime(SkyTime::Night); break;
		case 'S':
			if (holdSword) {
				holdSword = false;
				holdSpear = true;
			} else if (holdSpear) {
				holdSpear = false;
			} else {
				holdSword = true;
			}
			break;
		case 'R': setCameraRotationHeld(true); break;
		case 'J':
			// 大小写共用虚拟键码，长按时忽略重复消息。
			if ((lParam & (1L << 30)) == 0) startJump();
			break;
		case 'B':
			if ((lParam & (1L << 30)) == 0) startBow();
			break;
		case 'T':
			if ((lParam & (1L << 30)) == 0) {
				cycleSwordTexture();
			}
			break;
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

		// Left arm: E/Q at the shoulder, D/F at the elbow.
		case 'E':
			if (leftArmTurn > -55.0f) {
				leftArmTurn -= 5.0f;
			}
			break;
		case 'Q':
			if (leftArmTurn < 20.0f) {
				leftArmTurn += 5.0f;
			}
			break;
		case 'D':
			if (leftLowerArmTurn > minForearmAngle) {
				leftLowerArmTurn -= 5.0f;
			}
			break;
		case 'F':
			if (leftLowerArmTurn < maxForearmLowerAngle) {
				leftLowerArmTurn += 5.0f;
			}
			break;

		// Right arm: I/O at the shoulder, K/L at the elbow.
		case 'I':
			if (rightArmTurn < 55.0f) {
				rightArmTurn += 5.0f;
			}
			break;
		case 'O':
			if (rightArmTurn > -20.0f) {
				rightArmTurn -= 5.0f;
			}
			break;
		case 'K':
			if (rightLowerArmTurn > minForearmAngle) {
				rightLowerArmTurn -= 5.0f;
			}
			break;
		case 'L':
			if (rightLowerArmTurn < maxForearmLowerAngle) {
				rightLowerArmTurn += 5.0f;
			}
			break;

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

	// choose pixel format returns the number most similar pixel format available
	int n = ChoosePixelFormat(hdc, &pfd);

	// set pixel format returns whether it sucessfully set the pixel format
	if (SetPixelFormat(hdc, n, &pfd))
	{
		return true;
	}
	else
	{
		return false;
	}
}

void initialize(HWND window)
{
	initializeLighting();
	RECT client = {};
	GetClientRect(window, &client);
	resizeViewport(client.right - client.left, client.bottom - client.top);

	loadAllTextures("Textures\\");
}

void display()
{
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	updateAnimation();
	const float cameraRotation = getCameraRotationAngle();
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	applyViewportProjection();
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	applyLighting();
	applyViewportCamera();
	glRotatef(-cameraRotation, 0.0f, 1.0f, 0.0f);
	drawScene(cameraRotation);
	drawOrbitingSwords();
	drawCharacter();
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int nCmdShow)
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
	initialize(hWnd);	// Initialization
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
