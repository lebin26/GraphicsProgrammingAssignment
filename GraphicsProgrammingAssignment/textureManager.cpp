#include <Windows.h>
#include "textureManager.hpp"
#include <string>

static GLuint textureIds[TEXTURE_COUNT] = {};

bool loadAllTextures(const char* directory)
{
	const std::string textureDirectory = directory;
	const struct {
		ManagedTextureSlot slot;
		const char* path;
	} textures[] = {
		{TEXTURE_SWORD_1, "SwordTexture1.bmp"},
		{TEXTURE_SWORD_2, "SwordTexture2.bmp"},
		{TEXTURE_SWORD_3, "SwordTexture3.bmp"},
		{TEXTURE_SWORD_4, "SwordTexture4.bmp"},
		{TEXTURE_SPEAR_METAL, "SpearMetal.bmp"},
		{TEXTURE_SPEAR_WOOD, "SpearWood.bmp"},
		{TEXTURE_GRASS_TILE, "grass_tile.bmp"},
		{TEXTURE_SKY_BACK, "Sky\\back.bmp"},
		{TEXTURE_SKY_FRONT, "Sky\\front.bmp"},
		{TEXTURE_SKY_LEFT, "Sky\\left.bmp"},
		{TEXTURE_SKY_RIGHT, "Sky\\right.bmp"},
		{TEXTURE_SKY_TOP, "Sky\\top.bmp"},
		{TEXTURE_SKY_BOTTOM, "Sky\\bottom.bmp"},
		{TEXTURE_SKY_DUSK_BACK, "Sky\\dusk_back.bmp"},
		{TEXTURE_SKY_DUSK_FRONT, "Sky\\dusk_front.bmp"},
		{TEXTURE_SKY_DUSK_LEFT, "Sky\\dusk_left.bmp"},
		{TEXTURE_SKY_DUSK_RIGHT, "Sky\\dusk_right.bmp"},
		{TEXTURE_SKY_DUSK_TOP, "Sky\\dusk_top.bmp"},
		{TEXTURE_SKY_DUSK_BOTTOM, "Sky\\dusk_bottom.bmp"},
		{TEXTURE_SKY_NIGHT_BACK, "Sky\\night_back.bmp"},
		{TEXTURE_SKY_NIGHT_FRONT, "Sky\\night_front.bmp"},
		{TEXTURE_SKY_NIGHT_LEFT, "Sky\\night_left.bmp"},
		{TEXTURE_SKY_NIGHT_RIGHT, "Sky\\night_right.bmp"},
		{TEXTURE_SKY_NIGHT_TOP, "Sky\\night_top.bmp"},
		{TEXTURE_SKY_NIGHT_BOTTOM, "Sky\\night_bottom.bmp"}
	};

	bool allLoaded = true;
	for (const auto& texture : textures) {
		const std::string path = textureDirectory + texture.path;
		if (!loadTexture(texture.slot, path.c_str())) {
			allLoaded = false;
		}
	}
	return allLoaded;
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

	GLuint textureId = 0;
	glGenTextures(1, &textureId);
	if (textureId == 0) {
		DeleteObject(hBitmap);
		return false;
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glBindTexture(GL_TEXTURE_2D, textureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bitmap.bmWidth, bitmap.bmHeight, 0,
		GL_BGR_EXT, GL_UNSIGNED_BYTE, bitmap.bmBits);

	glBindTexture(GL_TEXTURE_2D, 0);
	DeleteObject(hBitmap);

	deleteTexture(slot);
	textureIds[slot] = textureId;
	return true;
}

bool bindTexture(ManagedTextureSlot slot)
{
	if (slot < 0 || slot >= TEXTURE_COUNT || textureIds[slot] == 0) {
		unbindTexture();
		return false;
	}

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureIds[slot]);
	return true;
}

void unbindTexture()
{
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_2D);
}

void deleteTexture(ManagedTextureSlot slot)
{
	if (slot >= 0 && slot < TEXTURE_COUNT && textureIds[slot] != 0) {
		glDeleteTextures(1, &textureIds[slot]);
		textureIds[slot] = 0;
	}
}

