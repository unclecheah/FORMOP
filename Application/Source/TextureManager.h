//chinykian
//last updated: 29 Oct 2024
//warning: not properly tested
#pragma once

#include <map>

class TextureManager
{
public:
	static TextureManager& GetInstance();

	void LoadPNG(int key, const char* filename);
	void Unload(int key);

	unsigned int GetTextureID(int key);

private:
	std::map<int, unsigned int> m_textures;

	//ensure an instance of this class can't be created outside of this class
	TextureManager() = default;
	~TextureManager();
	TextureManager(const TextureManager&) = delete;
	TextureManager& operator=(const TextureManager&) = delete;
};
