#include <Windows.h>
#include "textureManager.hpp"
#include <string>

static GLuint loadedTextureIds[TEXTURE_COUNT] = {};
static bool texture2DEnabled = false;

bool loadAllTextures(const char* directory)
{
	const std::string textureFolder = directory;
	const struct {
		ManagedTextureSlot slot;
		const char* path;
	} textures[] = {
		{ TEXTURE_SWORD_1, "Sword\\SwordTexture1.bmp" },
		{ TEXTURE_SWORD_2, "Sword\\SwordTexture2.bmp" },
		{ TEXTURE_SWORD_3, "Sword\\SwordTexture3.bmp" },
		{ TEXTURE_SWORD_4, "Sword\\SwordTexture4.bmp" },
		{ TEXTURE_SPEAR_METAL, "Spear\\SpearMetal.bmp" },
		{ TEXTURE_SPEAR_WOOD, "Spear\\SpearWood.bmp" },
		{ TEXTURE_GRASS_TILE, "grass_tile.bmp" },
		{ TEXTURE_SKY_BACK, "Sky\\back.bmp" },
		{ TEXTURE_SKY_FRONT, "Sky\\front.bmp" },
		{ TEXTURE_SKY_LEFT, "Sky\\left.bmp" },
		{ TEXTURE_SKY_RIGHT, "Sky\\right.bmp" },
		{ TEXTURE_SKY_TOP, "Sky\\top.bmp" },
		{ TEXTURE_SKY_BOTTOM, "Sky\\bottom.bmp" },
		{ TEXTURE_SKY_DUSK_BACK, "Sky\\dusk_back.bmp" },
		{ TEXTURE_SKY_DUSK_FRONT, "Sky\\dusk_front.bmp" },
		{ TEXTURE_SKY_DUSK_LEFT, "Sky\\dusk_left.bmp" },
		{ TEXTURE_SKY_DUSK_RIGHT, "Sky\\dusk_right.bmp" },
		{ TEXTURE_SKY_DUSK_TOP, "Sky\\dusk_top.bmp" },
		{ TEXTURE_SKY_DUSK_BOTTOM, "Sky\\dusk_bottom.bmp" },
		{ TEXTURE_SKY_NIGHT_BACK, "Sky\\night_back.bmp" },
		{ TEXTURE_SKY_NIGHT_FRONT, "Sky\\night_front.bmp" },
		{ TEXTURE_SKY_NIGHT_LEFT, "Sky\\night_left.bmp" },
		{ TEXTURE_SKY_NIGHT_RIGHT, "Sky\\night_right.bmp" },
		{ TEXTURE_SKY_NIGHT_TOP, "Sky\\night_top.bmp" },
		{ TEXTURE_SKY_NIGHT_BOTTOM, "Sky\\night_bottom.bmp" },
		{ TEXTURE_CLOTH_BLUE_OUTFIT, "Clothes\\Blue_Outfit.bmp" },
		{ TEXTURE_CLOTH_BLUE_ARMS_LEGS, "Clothes\\Blue_ArmsLegs.bmp" },
		{ TEXTURE_CLOTH_RED_OUTFIT, "Clothes\\Red_Outfit.bmp" },
		{ TEXTURE_CLOTH_RED_ARMS_LEGS, "Clothes\\Red_ArmsLegs.bmp" }
	};

	bool allTexturesLoaded = true;
	for (int i = 0; i < sizeof(textures) / sizeof(textures[0]); ++i) {
		const std::string path = textureFolder + textures[i].path;
		if (!loadTexture(textures[i].slot, path.c_str())) {
			allTexturesLoaded = false;
		}
	}
	return allTexturesLoaded;
}

bool loadTexture(ManagedTextureSlot slot, const char* fileName)
{
	if (slot < 0 || slot >= TEXTURE_COUNT || fileName == nullptr) {
		return false;
	}

	BITMAP bitmap;

	HBITMAP hBitmap = (HBITMAP)LoadImageA(
		NULL, fileName, IMAGE_BITMAP, 0, 0,
		LR_LOADFROMFILE | LR_CREATEDIBSECTION);
	if (hBitmap == NULL) {
		return false;
	}

	if (GetObject(hBitmap, sizeof(BITMAP), &bitmap) == 0 || bitmap.bmBits == NULL ||
		bitmap.bmBitsPixel != 24 || bitmap.bmWidth <= 0 || bitmap.bmHeight <= 0) {
		DeleteObject(hBitmap);
		return false;
	}

	GLuint loadedTextureId = 0;
	glGenTextures(1, &loadedTextureId);
	if (loadedTextureId == 0) {
		DeleteObject(hBitmap);
		return false;
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glBindTexture(GL_TEXTURE_2D, loadedTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bitmap.bmWidth, bitmap.bmHeight, 0,
		GL_BGR_EXT, GL_UNSIGNED_BYTE, bitmap.bmBits);

	glBindTexture(GL_TEXTURE_2D, 0);
	DeleteObject(hBitmap);

	deleteTexture(slot);
	loadedTextureIds[slot] = loadedTextureId;
	return true;
}

bool isTexture2DEnabled()
{
	return texture2DEnabled;
}

bool bindTexture(ManagedTextureSlot slot)
{
	if (slot < 0 || slot >= TEXTURE_COUNT || loadedTextureIds[slot] == 0) {
		unbindTexture();
		return false;
	}

	glEnable(GL_TEXTURE_2D);
	texture2DEnabled = true;
	glBindTexture(GL_TEXTURE_2D, loadedTextureIds[slot]);
	return true;
}

void unbindTexture()
{
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_2D);
	texture2DEnabled = false;
}

void deleteTexture(ManagedTextureSlot slot)
{
	if (slot >= 0 && slot < TEXTURE_COUNT && loadedTextureIds[slot] != 0) {
		glDeleteTextures(1, &loadedTextureIds[slot]);
		loadedTextureIds[slot] = 0;
	}
}