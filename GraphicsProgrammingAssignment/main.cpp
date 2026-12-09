#define WINDOW_TITLE L"OpenGL Window"

#include "main.hpp"
#include "textureManager.hpp"

bool isHoldingSword = true;
bool isHoldingSpear = false;
float headTilt = 0.0f;
float headTurn = 0.0f;
float leftShoulderAngle = 0.0f;
float leftElbowAngle = 0.0f;
float rightShoulderAngle = 0.0f;
float rightElbowAngle = 0.0f;

// Positive elbow rotation lowers the hand and swings it toward the torso.
static const float maxElbowAngle = 25.0f;
static const float minElbowAngle = -70.0f;

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
	break;

	case WM_LBUTTONDOWN:
		if ((isHoldingSword || isHoldingSpear) && !bowActive) {
			startSwordSwing();
		}
		return 0;

	case WM_RBUTTONDOWN:
		if ((isHoldingSword || isHoldingSpear) && !bowActive) {
			startSwordBlock();
		}
		return 0;

	case WM_KEYDOWN:
		switch (wParam) {
		case VK_ESCAPE: PostQuitMessage(0); break;
		case '7': setSkyTime(SkyTime::Day); break;
		case '8': setSkyTime(SkyTime::Dusk); break;
		case '9': setSkyTime(SkyTime::Night); break;
		case 'S':
			if (isHoldingSword) {
				isHoldingSword = false;
				isHoldingSpear = true;
			} else if (isHoldingSpear) {
				isHoldingSpear = false;
			} else {
				isHoldingSword = true;
			}
			break;
		case 'R':
			if ((lParam & (1L << 30)) == 0) adjustCameraRotation(90.0f);
			break;
		case VK_OEM_PLUS:
		case VK_ADD: adjustCameraZoom(0.1f); break;
		case VK_OEM_MINUS:
		case VK_SUBTRACT: adjustCameraZoom(-0.1f); break;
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
		case 'C':
			if ((lParam & (1L << 30)) == 0) toggleClothingSet();
			break;
		case VK_SHIFT: toggleProjectionMode(); break;
		case VK_SPACE: toggleLighting(); break;

		case VK_NUMPAD8: adjustLightPosition(0.0f, 0.5f, 0.0f); break;
		case VK_NUMPAD2: adjustLightPosition(0.0f, -0.5f, 0.0f); break;
		case VK_NUMPAD4: adjustLightPosition(-0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD6: adjustLightPosition(0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD9: adjustLightPosition(0.0f, 0.0f, 0.5f); break;
		case VK_NUMPAD3: adjustLightPosition(0.0f, 0.0f, -0.5f); break;

		case VK_LEFT: adjustCameraRotation(-5.0f); break;
		case VK_RIGHT: adjustCameraRotation(5.0f); break;

		case '1': if (headTilt > -20.0f) headTilt -= 5.0f; break;
		case '2': if (headTilt < 20.0f) headTilt += 5.0f; break;
		case '3': if (headTurn > -45.0f) headTurn -= 5.0f; break;
		case '4': if (headTurn < 45.0f) headTurn += 5.0f; break;

		// Left arm: E/Q at the shoulder, D/F at the elbow.
		case 'E':
			if (leftShoulderAngle > -55.0f) {
				leftShoulderAngle -= 5.0f;
			}
			break;
		case 'Q':
			if (leftShoulderAngle < 20.0f) {
				leftShoulderAngle += 5.0f;
			}
			break;
		case 'D':
			if (leftElbowAngle > minElbowAngle) {
				leftElbowAngle -= 5.0f;
			}
			break;
		case 'F':
			if (leftElbowAngle < maxElbowAngle) {
				leftElbowAngle += 5.0f;
			}
			break;

		// Right arm: I/O at the shoulder, K/L at the elbow.
		case 'I':
			if (rightShoulderAngle < 55.0f) {
				rightShoulderAngle += 5.0f;
			}
			break;
		case 'O':
			if (rightShoulderAngle > -20.0f) {
				rightShoulderAngle -= 5.0f;
			}
			break;
		case 'K':
			if (rightElbowAngle > minElbowAngle) {
				rightElbowAngle -= 5.0f;
			}
			break;
		case 'L':
			if (rightElbowAngle < maxElbowAngle) {
				rightElbowAngle += 5.0f;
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
	glEnable(GL_LIGHT0);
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
	const float cameraAngle = getCameraRotationAngle();
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	applyViewportProjection();
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	applyLighting();
	applyViewportCamera();
	glRotatef(getCameraPitchAngle(), 1.0f, 0.0f, 0.0f);
	glRotatef(-cameraAngle, 0.0f, 1.0f, 0.0f);
	drawScene(cameraAngle);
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
