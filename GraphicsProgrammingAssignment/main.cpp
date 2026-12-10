#include "main.hpp"
#include "textureManager.hpp"

#define WINDOW_TITLE L"OpenGL Window"

bool isHoldingSword = true;
bool isHoldingSpear = false;
float headTilt = 0.0f;
float headTurn = 0.0f;
float leftShoulderAngle = 0.0f;
float leftElbowAngle = 0.0f;
float rightShoulderAngle = 0.0f;
float rightElbowAngle = 0.0f;

static const float maxElbowAngle = 25.0f;
static const float minElbowAngle = -70.0f;

LRESULT WINAPI WindowProcedure(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_LBUTTONDOWN:
		startSwordSwing();
		return 0;

	case WM_RBUTTONDOWN:
		if (isHoldingSword || isHoldingSpear) {
			startSwordBlock();
		}
		return 0;

	case WM_SYSKEYUP:
	case WM_KEYUP:
		if (wParam == VK_MENU) return 0;
		break;

	case WM_SYSKEYDOWN:
		if (wParam != VK_MENU) break;
		[[fallthrough]];
	case WM_KEYDOWN: {
		const bool firstPress = (lParam & (1L << 30)) == 0;
		switch (wParam) {
		case VK_ESCAPE: PostQuitMessage(0); break;

		// Camera and projection
		case VK_LEFT: adjustCameraRotation(-5.0f); break;
		case VK_RIGHT: adjustCameraRotation(5.0f); break;
		case VK_UP: adjustCameraPitch(5.0f); break;
		case VK_DOWN: adjustCameraPitch(-5.0f); break;
		case VK_RETURN:
			if (firstPress) adjustCameraRotation(90.0f);
			break;
		case VK_OEM_PLUS: adjustCameraZoom(0.1f); break;
		case VK_OEM_MINUS: adjustCameraZoom(-0.1f); break;
		case VK_SHIFT: toggleProjectionMode(); break;

		// Sky and lighting
		case '4': skyTime = SkyTime::Day; break;
		case '5': skyTime = SkyTime::Dusk; break;
		case '6': skyTime = SkyTime::Night; break;
		case 'L': toggleLighting(); break;
		case VK_NUMPAD5: adjustLightPosition(0.0f, 0.5f, 0.0f); break;
		case VK_NUMPAD4: adjustLightPosition(0.0f, -0.5f, 0.0f); break;
		case VK_NUMPAD7: adjustLightPosition(-0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD8: adjustLightPosition(0.5f, 0.0f, 0.0f); break;
		case VK_NUMPAD2: adjustLightPosition(0.0f, 0.0f, 0.5f); break;
		case VK_NUMPAD1: adjustLightPosition(0.0f, 0.0f, -0.5f); break;

		// Equipment and clothing
		case '1':
			isHoldingSword = false;
			isHoldingSpear = false;
			break;
		case '2':
			isHoldingSword = true;
			isHoldingSpear = false;
			break;
		case '3':
			isHoldingSword = false;
			isHoldingSpear = true;
			break;
		case VK_MENU:
			if (firstPress) {
				if (isHoldingSpear) {
					cycleSpearTexture();
				}
				else {
					cycleSwordTexture();
				}
			}
			return 0;
		case 'C':
			if (firstPress) toggleClothingSet();
			break;

		// Character actions
		case VK_SPACE:
			if (firstPress) startJump();
			break;
		case 'B':
			if (firstPress) startBow();
			break;

		// Head
		case 'W': if (headTilt > -20.0f) headTilt -= 5.0f; break;
		case 'S': if (headTilt < 20.0f) headTilt += 5.0f; break;
		case 'A': if (headTurn > -45.0f) headTurn -= 5.0f; break;
		case 'D': if (headTurn < 45.0f) headTurn += 5.0f; break;

		// Left arm
		case 'R':
			if (leftShoulderAngle > -55.0f) {
				leftShoulderAngle -= 5.0f;
			}
			break;
		case 'T':
			if (leftShoulderAngle < 20.0f) {
				leftShoulderAngle += 5.0f;
			}
			break;
		case 'F':
			if (leftElbowAngle > minElbowAngle) {
				leftElbowAngle -= 5.0f;
			}
			break;
		case 'G':
			if (leftElbowAngle < maxElbowAngle) {
				leftElbowAngle += 5.0f;
			}
			break;

		// Right arm
		case 'U':
			if (rightShoulderAngle < 55.0f) {
				rightShoulderAngle += 5.0f;
			}
			break;
		case 'Y':
			if (rightShoulderAngle > -20.0f) {
				rightShoulderAngle -= 5.0f;
			}
			break;
		case 'J':
			if (rightElbowAngle > minElbowAngle) {
				rightElbowAngle -= 5.0f;
			}
			break;
		case 'H':
			if (rightElbowAngle < maxElbowAngle) {
				rightElbowAngle += 5.0f;
			}
			break;

		default:
			break;
		}
		break;
	}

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
	drawScene();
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
	initialize(hWnd);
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
