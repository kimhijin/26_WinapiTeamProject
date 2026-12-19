#include "pch.h"
#include "ResourceManager.h"

bool ResourceManager::Init()
{
	m_resPath = Utils::GetOutputPath() / L"build" / L"Resource";
	if(!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	RegisterBrushes();
	RegisterPens();
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
}

void ResourceManager::Release()
{
	for (int i = 0; i < (int)PenType::END; ++i)
	{
		::DeleteObject(m_pens[i]);
	}
	for (int i = 1; i < (int)BrushType::END; ++i)
	{
		::DeleteObject(m_brushes[i]);
	}

	m_textures.clear();
}

Texture* ResourceManager::GetTexture(const wstring& key) const
{
	auto iter = m_textures.find(key);
	if (iter == m_textures.end())
		return nullptr;
	return iter->second.get();
}

void ResourceManager::RegisterTextures()
{
	LoadTexture(L"Enemy", L"Texture\\Enemy.bmp");
	LoadTexture(L"Tower", L"Texture\\Tower.bmp");
	LoadTexture(L"TankEnemy", L"Texture\\TankEnemy.bmp");
	LoadTexture(L"SniperEnemy", L"Texture\\SniperEnemy.bmp");
	LoadTexture(L"BomberEnemy", L"Texture\\BomberEnemy.bmp");
	LoadTexture(L"HitSpark", L"Texture\\HitSpark.bmp");
	LoadTexture(L"Explosion", L"Texture\\Explosion.bmp");
	LoadTexture(L"TitlePlayer", L"Texture\\circle_pattern_row.bmp");
	LoadTexture(L"Button", L"Texture\\Button.bmp");
	LoadTexture(L"Logo", L"Texture\\Logo.bmp");
	LoadTexture(L"Player", L"Texture\\Player.bmp");
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

